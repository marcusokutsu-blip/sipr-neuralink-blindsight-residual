WORKING NOTE — SIPR RESIDUAL APPLICATION TO NEURALINK BLINDSIGHT VISION RESTORATION

Locked 3 December 2026

Author. Marcus Scott Okutsu · Independent researcher · Clovis, California

Folder. artifacts/SIPR/03_next/Applications/

Parent. SIPR_Neuralink_Device_Wide_Report.md and dual-inverse / residual-matching notes

House rules. Given first. Constitutive second. Open named. No fifth face. Analogies are not Karp reductions. Clay/prize remain for peer review.

1. Purpose

Software-only residual layer on Neuralink Blindsight (or equivalent camera-to-visual-cortex stimulation path) to raise reconstructible visual fraction while remaining inside charge-density and thermal walls. Distinct from Telepathy read-mode residual matching.

2. Given host objects (Blindsight-class implant)

External camera captures scene. Wireless link delivers processed pattern to implant. Implant stimulates primary visual cortex (V1) with charge-balanced pulses to evoke phosphenes. Visual cortex is topographically organized; electrode placement maps to visual-field loci. N1-style hardware can both record and stimulate. Initial human vision is expected to be low-resolution phosphene field (Atari-like). Electrode count for Blindsight is unpublished; N1 reference is 1 024 channels. FDA Breakthrough Device Designation received September 2024. First human implant stated as “coming soon” (December 2026); no registered human trial or published human results as of this note. Hardware and surgical method remain host.

3. Constitutive residual token

Visual residual \( R_{\text{vis}} \) is the residual between the camera-derived desired phosphene pattern and the residual of the cortical response (subjective report or recorded if bidirectional channels are active).

Token form (same ResidualToken signature used elsewhere):
- map index \( m \in \{id, C, \tau, \tau C\} \)
- residual vector \( r \)
- booked / remainder split
- gradient state \( G \)

No fifth face.

4. Four-map assignment (visual residual types)

- id: direct intensity / brightness residual
- C: contrast / edge residual
- \tau: temporal / motion residual
- \tau C: spatial-frequency / composition residual

Map index travels with residual key. Composition stays inside the Klein group.

5. Dual inverse

Stimulation residual is posted against the partner cortical residual. Inverse recovers adjusted charge-balanced pulse parameters (amplitude, timing, electrode selection) under \( m^{-1} \). 

Result: closed dual between external pattern residual and cortical residual. Reconstructible visual fraction is the joint recoverable content on the pair, not raw electrode count or pixel count.

6. Bonded dual ledgers

Token \( (R_{\text{vis}}, H_{\text{charge/thermal}}, G) \). 
- \( R_{\text{vis}} \) = visual residual
- \( H \) = charge / thermal residual
- \( G \) = gradient residual (headroom)

Inverse recovers either face from the other plus \( G \). Joint reconstructible fraction is reported on the bonded pair.

7. Contained thresholds (not error rates)

Internal quantities calculated against host capacities:
- \kappa snap-cost versus charge-density floor and noise
- \( E_{\text{SIPR}} \) leftover after partner posting
- gradient residual \( G \) (thermal / power headroom; prior Neuralink ceiling ≤1 °C / ≤10 mW)
- seat-gap analogue for phosphene stability

\Theta(\kappa) gate: accept only when residual exceeds floor and safety ceiling is respected. Usual external error rates are not used.

8. Flatten-and-amplify

Weak phosphene cells (low residual height on a map) are boosted by inverse operation when headroom (low \( G \)) allows. Amplification scale \( (1-G) \). Partial credit is gradient-dependent. Reconstructible surface is flattened using unused thermodynamic headroom.

9. Safety ceiling

Hard gate below published cortical charge-density limits and the thermal/power wall already used in prior Neuralink residual notes. Software only. Hardware unchanged.

10. Open

- Explicit numerical residual-matching rule under measured phosphene thresholds and charge-density bounds once human data exist.
- Four-map visual-feature assignment refined against actual electrode-to-field map.
- Verification that dual-inverse recovery raises reconstructible visual fraction relative to open-loop phosphene mapping, using only internal thresholds.

11. Status

Constitutive working note locked for Blindsight-class vision residual layer. Blueprints remain prior to system-limit testing. Clay for peer review.

Clovis, California

3 December 2026

M. S. O.
