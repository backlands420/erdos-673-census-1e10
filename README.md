# Erdős #673 — consecutive-divisor-ratio census from 10^7 to 10^10

G(n) = sum_{i<tau(n)} d_i/d_{i+1} over the divisors 1=d_1<...<d_tau=n. Finite data; no claim on the asymptotics (known by Tao's bounds and Erdős–Tenenbaum, see David Balsa's submission qk8p39, 26 Dec 2026, whose census stops at 10^7).

## Sums (long double with Kahan sums per block; the integer sums of tau are exact, the sums of G are floating point, see Verification)
| X | sum_{n<=X} G(n) | sum tau(n) |
|---|---|---|
| 10^6 | 7,438,943.812749 | 13,970,034 |
| 10^7 | 89,718,975.661348 (his value) | 162,725,364 |
| 10^8 (new) | 1,053,166,203.355738 | 1,857,511,568 |
| 10^9 (new) | 12,113,727,401.137678 | 20,877,697,634 |
| 10^10 (new) | 137,148,322,353.376387 | 231,802,823,220 |

Means: 10.5317 (10^8), 12.1137 (10^9), 13.7148 (10^10). Mean of G/tau: 0.34382 (10^8), 0.34780 (10^9), 0.35122 (10^10).
Maximum up to 10^10: G(6,983,776,800) = 2281.267126 (tau = 2304).

## New record values of G (beyond his last record G(8,648,640)=432.008569), 29 in total up to 10^10
| n | G(n) |
|---|---|
| 10,810,800 | 463.782583 |
| 14,414,400 | 487.497465 |
| 17,297,280 | 495.318288 |
| 21,621,600 | 559.079834 |
| 32,432,400 | 582.685785 |
| 36,756,720 | 622.560128 |
| 43,243,200 | 654.386886 |
| 61,261,200 | 702.043556 |
| 73,513,440 | 749.857328 |
| 110,270,160 | 781.460556 |
| 122,522,400 | 845.339786 |
| 147,026,880 | 877.162072 |
| 183,783,600 | 940.934701 |
| 245,044,800 | 988.644424 |
| 294,053,760 | 1004.468152 |
| 367,567,200 | 1132.230854 |
| 551,350,800 | 1179.833950 |
| 698,377,680 | 1259.593718 |
| 735,134,400 | 1323.535210 |
| 1,102,701,600 | 1419.130534 |
| 1,396,755,360 | 1514.891528 |
| 2,095,133,040 | 1578.492649 |
| 2,205,403,200 | 1658.434492 |
| 2,327,925,600 | 1706.378307 |
| 2,793,510,720 | 1770.195655 |
| 3,491,888,400 | 1897.969826 |
| 4,655,851,200 | 1993.681736 |
| 5,587,021,440 | 2025.501446 |
| 6,983,776,800 | 2281.267126 |

data/ lists every n with G above 430 (n<=10^9) or above 1000 (n<=10^10), with G and tau.

## Method
src/g673.c: segmented sieve of prime factorisations (blocks of 10^6), divisors generated and sorted per n, G in long double; per-block sums merged in order. The 10^10 run used 4 threads for 28 minutes.
## Verification
review/chk673_exact_records.py: every record and the 64 largest values are recomputed in exact rational arithmetic (trial-division divisors) and agree. review/s673.c is a second program (full smallest-prime-factor table, different loop structure) that reproduces sum tau exactly at 10^7, 10^8 and 10^9, and the sums of G at 10^7 and 10^8 to the last digits; at 10^9 it gives 12,113,727,401.134380 against 12,113,727,401.137678 (relative difference 3e-13; review/s673.c adds in plain long double without compensation, g673.c uses Kahan per block, so the main value is the more accurate one). The sums at 10^10 come from g673.c only.

## Second check before publishing
A second Claude session wrote review/check2_673.py (Fractions, divisors from the factorisation; run as `python check2_673.py . 1000000` from the repository root). Results:
* It recomputed all 29 records exactly; they are strictly increasing.
* Taking running maxima over the candidate lists in data/ gives exactly these 29 n.
* Its own sum to 10^6 gives sum G = 7,438,943.812749 and sum tau = 13,970,034, equal to the table.
Correction made during this check: two values in the record table above had wrong last digits, while data/ was right. G(110,270,160) is 781.460556 (the table said 781.460563) and G(2,793,510,720) is 1770.195655 (it said 1770.195630); both are now fixed. The sums of G are long-double results. At 10^9 the two programs differ by 0.0033, so only about the first 13 significant digits of those sums should be relied on. The 10^10 sums come from one program.
