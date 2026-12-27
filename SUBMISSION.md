Erdős #1135 ($500 prize problem, Collatz) — verified partial result,
not a complete solution and not prize-eligible.

Exact OEIS A076227 surviving-residue counts a(n) for n=0..10000,
extending the OEIS b-file (ends n=3508, checked 2026-12-27) by terms
3509..10000. a(n) counts binary words length n with
3^(ones in every prefix) > 2^(prefix length); Terras F(k)=a(k-1)/2^(k-1).
C DP with exact big integers, independent Python DP to n=4000,
brute force n<=16, OEIS a(0..39)/a(100) agreement, negative controls.
Repository: https://github.com/davidbp87-droid/erdos-1135-surviving-residues
(intended; published != sent until parent confirms).

Signed David Balsa <davidbp87@gmail.com>, consent yes.
AI disclosure: Muse (Meta) Spark 1.3. David did not personally check
the mathematics. No peer review.
