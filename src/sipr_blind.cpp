#include "sipr_blind.h"

static int16_t toi16(int32_t n) {
    n &= 0xffff;
    if (n >= 0x8000) n -= 0x10000;
    return (int16_t)n;
}

static void put_u32(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xffu);
    p[1] = (uint8_t)((v >> 8) & 0xffu);
    p[2] = (uint8_t)((v >> 16) & 0xffu);
    p[3] = (uint8_t)((v >> 24) & 0xffu);
}

static uint32_t get_u32(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}

static const uint8_t kMagic[4] = {'M', 'A', 'P', 'C'};
static const size_t kHeader = 16;
static const uint8_t kStored = 1;
static const uint8_t kRes8 = 2;

static uint32_t samples_crc(const int16_t* samples, size_t count) {
    uint32_t c = 0xffffffffu;
    for (size_t i = 0; i < count; ++i) {
        uint16_t u = (uint16_t)samples[i];
        uint8_t b[2] = {(uint8_t)(u & 0xffu), (uint8_t)((u >> 8) & 0xffu)};
        for (int j = 0; j < 2; ++j) {
            c ^= b[j];
            for (int k = 0; k < 8; ++k) {
                uint32_t mask = -(c & 1u);
                c = (c >> 1) ^ (0xedb88320u & mask);
            }
        }
    }
    return ~c;
}

static void write_header(uint8_t* dst, uint8_t flags, size_t count, uint32_t crc) {
    dst[0] = kMagic[0];
    dst[1] = kMagic[1];
    dst[2] = kMagic[2];
    dst[3] = kMagic[3];
    dst[4] = 1;
    dst[5] = flags;
    dst[6] = 0;
    dst[7] = 0;
    put_u32(dst + 8, (uint32_t)count);
    put_u32(dst + 12, crc);
}

int sipr_blind_flatten(const int16_t* samples, size_t count, int bond_known,
                       uint8_t* dst, size_t dst_cap, SiprFlattenOut* out) {
    if (!out) return 0;
    out->bytes = 0;
    out->stored = 0;
    out->booked = 0;
    out->shrank = 0;
    if (!dst || (!samples && count > 0)) return 0;
    if (count > 0xffffffffu) return 0;
    size_t raw = kHeader + count * 2;
    if (dst_cap < raw) return 0;

    uint32_t crc = samples_crc(samples, count);
    int use_res8 = 0;
    if (bond_known && count >= 2) {
        int16_t p1 = 0, p0 = 0;
        use_res8 = 1;
        for (size_t i = 0; i < count; ++i) {
            int32_t pred = (i < 2) ? 0 : (int32_t)toi16(2 * (int32_t)p0 - (int32_t)p1);
            int32_t r = (int32_t)toi16((int32_t)samples[i] - pred);
            if (i >= 2 && (r < -128 || r > 127)) {
                use_res8 = 0;
                break;
            }
            p1 = p0;
            p0 = samples[i];
        }
    }

    if (!bond_known) out->booked = 1;
    if (use_res8 && (kHeader + 4 + (count - 2)) < raw) {
        write_header(dst, kRes8, count, crc);
        dst[kHeader] = (uint8_t)((uint16_t)samples[0] & 0xffu);
        dst[kHeader + 1] = (uint8_t)(((uint16_t)samples[0] >> 8) & 0xffu);
        dst[kHeader + 2] = (uint8_t)((uint16_t)samples[1] & 0xffu);
        dst[kHeader + 3] = (uint8_t)(((uint16_t)samples[1] >> 8) & 0xffu);
        int16_t p1 = samples[0], p0 = samples[1];
        for (size_t i = 2; i < count; ++i) {
            int32_t pred = (int32_t)toi16(2 * (int32_t)p0 - (int32_t)p1);
            int16_t r = toi16((int32_t)samples[i] - pred);
            dst[kHeader + 4 + (i - 2)] = (uint8_t)(int8_t)r;
            p1 = p0;
            p0 = samples[i];
        }
        out->bytes = kHeader + 4 + (count - 2);
        out->shrank = 1;
        return 1;
    }

    write_header(dst, kStored, count, crc);
    for (size_t i = 0; i < count; ++i) {
        uint16_t u = (uint16_t)samples[i];
        dst[kHeader + i * 2] = (uint8_t)(u & 0xffu);
        dst[kHeader + i * 2 + 1] = (uint8_t)((u >> 8) & 0xffu);
    }
    out->bytes = raw;
    out->stored = 1;
    return 1;
}

size_t sipr_blind_restore(const uint8_t* src, size_t src_len, int bond_known,
                          int16_t* samples, size_t cap) {
    if (!src || src_len < kHeader) return 0;
    if (src[0] != kMagic[0] || src[1] != kMagic[1] || src[2] != kMagic[2] || src[3] != kMagic[3])
        return 0;
    if (src[4] != 1) return 0;
    uint8_t flags = src[5];
    size_t count = get_u32(src + 8);
    uint32_t expect = get_u32(src + 12);
    if (count > cap || count == 0) return 0;
    if (!samples) return 0;

    int residual = (flags & kRes8) != 0;
    int stored = (flags & kStored) != 0;
    if (residual == stored) return 0;
    if (residual && !bond_known) return 0;
    if (residual && count < 2) return 0;

    if (stored) {
        if (src_len != kHeader + count * 2) return 0;
        for (size_t i = 0; i < count; ++i) {
            uint16_t u = (uint16_t)src[kHeader + i * 2] |
                         ((uint16_t)src[kHeader + i * 2 + 1] << 8);
            samples[i] = (int16_t)u;
        }
    } else {
        if (src_len != kHeader + 4 + (count - 2)) return 0;
        samples[0] = (int16_t)((uint16_t)src[kHeader] | ((uint16_t)src[kHeader + 1] << 8));
        samples[1] = (int16_t)((uint16_t)src[kHeader + 2] | ((uint16_t)src[kHeader + 3] << 8));
        int16_t p1 = samples[0], p0 = samples[1];
        for (size_t i = 2; i < count; ++i) {
            int32_t pred = (int32_t)toi16(2 * (int32_t)p0 - (int32_t)p1);
            int8_t r = (int8_t)src[kHeader + 4 + (i - 2)];
            int16_t sample = toi16(pred + (int32_t)r);
            samples[i] = sample;
            p1 = p0;
            p0 = sample;
        }
    }
    if (samples_crc(samples, count) != expect) return 0;
    return count;
}

double sipr_blind_amplify(double cell, double g, double charge, double charge_wall) {
    if (!(g >= 0.0) || g >= 1.0) return cell;
    if (!(charge_wall > charge) || !(cell > 0.0)) return cell;
    /* Inverse posts a (1-G) share of the weak cell. It is not a gain on the compressor. */
    double add = cell * (1.0 - g);
    if (charge + add > charge_wall) return cell;
    return cell + add;
}
