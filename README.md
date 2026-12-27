# Erdős #1135 ($500, Collatz) — exact surviving-residue counts to n=10000

Partial result only. This does not solve the Collatz conjecture and does
not claim the $500 prize, which is for a full solution.

## Result

Exact values a(n) for 0 <= n <= 10000 in `a076227_ext.txt`
(SHA-256 in `SHA256SUMS`), where a(n) is OEIS A076227: the number of
surviving Collatz residues mod 2^n, equivalently (OEIS A076227 comment,
Hikawa, Jul 2026) the number of binary words v(1)..v(n) such that
3^(v(1)+...+v(m)) > 2^m for every prefix length m <= n, with a(0)=1.
By Terras (1976), via the OEIS A076227 comment (Cochin, Sep 2026), the
stopping-time distribution function satisfies F(k) = a(k-1)/2^(k-1)
for k >= 2, so the table gives exact F(k) for k <= 10001.

The OEIS b-file for A076227 ends at n=3508 (checked 2026-12-27, OEIS
page and b-file, including Links). Terms n=3509..10000 are therefore
new relative to that b-file. Novelty searches 2026-12-27: EPAD
Dec-2026 #1135 submission (a different counting theorem, VERIFIED
2026-12-24), Zenodo/DataCite Dec-2026 Collatz items located — none
giving A076227 terms beyond 3508. This is a negative search, not a
priority proof. Prior work declared: Terras 1976; OEIS A076227 and its
b-file to 3508 (Hikawa-Nakanishi); Barina verification to 2^71 (2025)
is unrelated finite verification, not used here.

## Method

DP over (length m, ones j): a word counted at (m,j) iff j >= jmin[m]
(least j with 3^j > 2^m, decided by exact integer comparison) and its
prefix is counted. `dp1135.c` implements this with its own base-10^9
big integers (addition only), checkpointing output every 500 rows.
`verify.py` is an independent Python DP agreeing for n=0..4000, plus
brute-force word enumeration for n<=16, OEIS terms a(0..39) and a(100),
structural checks a(n-1) <= a(n) <= 2a(n-1) on the full table, and
negative controls (perturbed value and shifted threshold both
rejected). Adversarial self-audit: the only cited inputs are the word
characterisation and Terras F(k) identity above; the computation itself
depends on neither. No floats decide any threshold.

## Reproduce

    ./run.sh

regenerates the table (nice -n 10) and runs all checks.

## Disclosure

Signed David Balsa <davidbp87@gmail.com>, consent yes. Produced with
AI assistance: Muse (Meta) Spark 1.3. David did not personally check
the mathematics. No peer review.
