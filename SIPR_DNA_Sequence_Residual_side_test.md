# SIPR / Quadratic Relativity — DNA Sequence Residual Side Test
## Explicit arithmetic: pairing recovery, mismatch booking, dual-inverse correction
Marcus Scott Okutsu  
7 December 2026

Constitutive side test only. Four maps \(\mathcal{K}=\{id,C,\tau,\tau C\}\). No fifth face.  
Host DNA chemistry remains given. Arithmetic is residual posting and recovery under the locked cable.  
Deferred Neuralink sequence link remains deferred.

---

## 0. Constitutive base-to-map assignment (one possible seating)

Literature V4 action is given. For explicit residual steps we seat:

- \(id \mapsto A\)
- \(C \mapsto T\) (complement of \(A\))
- \(\tau \mapsto G\)
- \(\tau C \mapsto C\) (complement of \(G\))

Complementarity involution \(\sigma_{\mathrm{comp}}\) swaps \(A\leftrightarrow T\) and \(G\leftrightarrow C\), realized as right-multiplication by the appropriate group element (\(C\) or \(\tau C\)). All non-identity maps are involutions, so \(m^{-1}=m\).

Unit residual amplitude \(R=1\) on a properly paired base. Mismatch residual amplitude \(R_{\mathrm{mis}}=0.2\) (illustrative; any value below floor works).  
Mismatch floor \(\kappa_{\mathrm{mismatch}}=0.5\).

## 1. Pairing recovery (accepted residual)

Sequence fragment: \(5'\)-A T G C-\(3'\).

Step for base A (map \(id\)):

1. Select map \(m=C\) (pairing partner).
2. Post residual: \(R_m = C\cdot R = 1\).
3. Recover under dual inverse: \(R_{\mathrm{recovered}} = C^{-1}\cdot R_m = 1\).
4. Compare to floor: \(|R_{\mathrm{recovered}}|=1 > 0.5 = \kappa_{\mathrm{mismatch}}\) \(\Rightarrow\) \(\Theta=1\). Accept. Complementary base recovered as T.

Identical arithmetic for T (posted under \(C\)), G (posted under \(\tau C\)), C (posted under \(\tau C\)).  
Each recovers its partner with magnitude 1, accepted.

Complementary residual stream is the dual-inverse image of the input stream. No fifth map.

## 2. Mismatch booking

Suppose position 1 is mismatched (A posted against G instead of T).

1. Select incorrect map \(m=\tau\).
2. Post: \(R_m = \tau\cdot R_{\mathrm{mis}} = 0.2\).
3. Recover: \(R_{\mathrm{recovered}} = \tau^{-1}\cdot R_m = 0.2\).
4. \(|R_{\mathrm{recovered}}|=0.2 < 0.5\) \(\Rightarrow\) \(\Theta=0\). Book leftover \(0.2\) into \(E_{\mathrm{SIPR}}\). Do not emit as accepted base.

Same for any non-complementary posting.

## 3. Dual-inverse correction (ResZ-style residual-of-residual)

Booked mismatch residual \(E=0.2\) is re-posted under the correct pairing map \(C\):

1. Post booked leftover under \(C\): \(R_m' = C\cdot 0.2 = 0.2\).
2. Recover under \(C^{-1}\): magnitude still 0.2.
3. If a second-stage size gate is applied (ResZ): only keep if packed residual size decreases; otherwise leave booked.
4. In the accepted case (proper pair) the first-stage recovery already succeeds and no residual-of-residual is required.

When a later context or partner residual raises the effective recovered magnitude above \(\kappa\) (e.g., by path-sum or flatten-and-amplify under low \(G\)), the booked residual can be recovered; otherwise it remains in \(E_{\mathrm{SIPR}}\).

## 4. Scale identity (same step)

Codon ATG (maps \(id,C,\tau\)):

Same residual_step applied to the three tokens.  
\(\Phi_{\mathrm{scale}}\) reseats \(\kappa_{\mathrm{mismatch}}\) to the codon-scale floor (illustrative reseating \(\kappa_{\mathrm{codon}}=0.4\)).  
Acceptance decision is unchanged in form: recover under dual inverse, compare to reseated floor, book or accept.  
No new operation.

## 5. Cross-modal fusion sketch (language)

Linguistic residual of map \(id\) (subject/base residual) posted against sequence residual of map \(id\) (base A):

1. Post LangToken residual \(R_{\mathrm{ling}}\) against SeqToken residual \(R_{\mathrm{base}}\) under same \(m=id\).
2. Dual inverse recovers the fused residual.
3. Accept if \(|\mathrm{recovered}| > \max(\kappa_{\mathrm{ling}},\kappa_{\mathrm{mismatch}})\).
4. Actualization only if additionally \(\Phi_{\mathrm{int}} > \Phi_{\mathrm{floor}}\) (keystone).

Shared residual space; no separate fusion module.

---

## Status

Side-test arithmetic confirms:
- Proper pairing recovers complementary base with \(\Theta=1\).
- Mismatch books into \(E_{\mathrm{SIPR}}\) with \(\Theta=0\).
- Dual-inverse and residual-of-residual supply the correction path.
- Same residual call at every scale.
- Language fusion is the same matching step.

Constitutive only. No host derivation of molecular biology.  
Cable and domain template remain unchanged. Neuralink sequence residual link still deferred until K-Dropz runtime is running.
