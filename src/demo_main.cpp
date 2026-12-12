#include "sipr_blind.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static int fail(const char* msg) {
    fprintf(stderr, "FAIL %s\n", msg);
    return 1;
}

int main(void) {
    enum { N = 256 };
    int16_t tone[N], noise[N], back[N];
    uint8_t buf[16 + N * 2];
    int rc = 0;
    uint32_t x = 1;
    for (int i = 0; i < N; ++i) {
        double s = sin(2.0 * 3.141592653589793 * 440.0 * i / 44100.0);
        tone[i] = (int16_t)(s * 12000.0);
        x = x * 1664525u + 1013904223u;
        noise[i] = (int16_t)(x >> 16);
    }

    SiprFlattenOut flat;
    if (!sipr_blind_flatten(tone, N, 1, buf, sizeof(buf), &flat)) return fail("tone flatten");
    size_t tone_bytes = flat.bytes;
    size_t got = sipr_blind_restore(buf, flat.bytes, 1, back, N);
    if (!(flat.shrank == 1 && got == N && memcmp(tone, back, sizeof(tone)) == 0))
        rc = fail("tone did not flatten and restore");
    if (sipr_blind_restore(buf, flat.bytes, 0, back, N) != 0) rc = fail("restore without the bond");

    if (!sipr_blind_flatten(noise, N, 1, buf, sizeof(buf), &flat)) return fail("noise flatten");
    got = sipr_blind_restore(buf, flat.bytes, 1, back, N);
    if (!(flat.shrank == 0 && flat.stored == 1 && got == N && memcmp(noise, back, sizeof(noise)) == 0))
        rc = fail("noise residual was kept");

    if (!sipr_blind_flatten(tone, N, 0, buf, sizeof(buf), &flat)) return fail("closed flatten");
    got = sipr_blind_restore(buf, flat.bytes, 0, back, N);
    if (!(flat.booked == 1 && flat.stored == 1 && got == N)) rc = fail("closed bond invented a residual");

    double under = sipr_blind_amplify(0.20, 0.10, 0.40, 1.0);
    double held = sipr_blind_amplify(0.80, 0.10, 0.90, 1.0);
    if (!(fabs(under - 0.38) < 1e-9)) rc = fail("weak cell was not posted at (1-G)");
    if (!(held == 0.80)) rc = fail("amplify crossed the charge wall");

    printf("blindsight flatten   tone %zu / %zu bytes   noise stored   amplify stays inside the wall\n",
           tone_bytes, (size_t)(16 + N * 2));
    if (rc == 0) printf("locks held\n");
    return rc;
}
