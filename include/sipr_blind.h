#ifndef SIPR_BLIND_H
#define SIPR_BLIND_H

/*
 * Blindsight residual flatten and restore.
 *
 * Same skeleton as the Telepathy locked steps (Zenodo, 1 November 2026):
 * Klein map C is residual-after-prediction. The order-2 bond is shared and
 * is not sent. Restore is the dual inverse. A residual pack is kept only
 * when it is strictly smaller. A missing bond sends the samples whole.
 * Flatten-and-amplify (step 3.6) is a separate call and cannot cross the
 * charge ceiling. Software only. Not a clinical device. No fifth face.
 */

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>

typedef struct SiprFlattenOut {
    size_t bytes;
    int stored;
    int booked;
    int shrank;
} SiprFlattenOut;

int sipr_blind_flatten(const int16_t* samples, size_t count, int bond_known,
                       uint8_t* dst, size_t dst_cap, SiprFlattenOut* out);

size_t sipr_blind_restore(const uint8_t* src, size_t src_len, int bond_known,
                          int16_t* samples, size_t cap);

/* Weak-cell boost, scale (1-G), only while charge stays under the wall.
 * If the boost would cross, the cell is returned unchanged. Not a compressor. */
double sipr_blind_amplify(double cell, double g, double charge, double charge_wall);

#ifdef __cplusplus
}
#endif

#endif
