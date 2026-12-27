# The monochromatic no-three-in-line number of the 24 × 24 grid

**Robin Löbbecke** · Version 1.0.0 · 27 December 2026

[Read the paper](M24.pdf) · [Verification guide](VERIFY.md) · [All 1,858 results](results.txt) · [Citation](CITATION.cff) · [DOI 10.5281/zenodo.25693897](https://doi.org/10.5281/zenodo.25693897)

<img src="witness.svg" align="right" width="228" alt="Max Cohen’s 36-point construction on one colour of a 24 by 24 board">

**On either colour of a 24 × 24 checkerboard, exactly 36 points can be chosen with no three on any Euclidean line.** The coordinates run from 0 to 23. A reflection exchanges the colours, so the search works with the 288 points for which the coordinate sum is even.

The diagram shows [Max Cohen’s construction](https://github.com/cohenmax95/checkerboard-no-three-in-line-n24/blob/v1.1.0/construction_p0_36.json), with the origin at the lower left. [The checker](check.py) verifies the coordinates and all 7,140 triple determinants.

The upper bound is computer-assisted. A set of more than 36 points would contain an admissible subset of size 37. The search excludes all such subsets.

<br clear="right">

## How the exclusion works

1. **Fix the diagonal counts.** This makes it possible to extend Cohen’s line weights to signed values. Each translation gives an exact budget for selected cells and unused row and column slots.
2. **Cover every boundary type.** The unshifted budget leaves six types and 6,167 representative profiles. Testing the 49 shifts in the square of radius three leaves 1,858 profiles. The first three pages of the paper justify the reduction and branching rule. Page four studies which shifts are necessary.
3. **Search all remaining cases.** The programs remove every point collinear with any selected pair, covering all slopes. They use the same branching rule and order. The first uses line masks and the second uses lists of cells and reduced directions.

| Points on left, right, bottom, top | Profiles searched | Nodes visited per program | Sets of size 37 |
|:---|---:|---:|---:|
| 0, 2, 2, 2 | 1 | 3,487,420 | 0 |
| 1, 2, 2, 2 | 169 | 4,196,024,905 | 0 |
| 2, 2, 2, 2 | 1,688 | 86,001,150,581 | 0 |
| **Total** | **1,858** | **90,200,662,906** | **0** |

The three remaining types, each with two singly occupied sides, fail the shift tests before the search. Both complete runs produced byte-identical result rows including node counts.

## Reproduce the result

Use Python 3.9 or later and a C17 compiler on a 64-bit Unix-like system. The checks use the standard libraries. From the repository directory, run the quick test first.

~~~sh
python3 -IB verify.py
~~~

This verifies the files, the witness, all input profiles and budgets, and seven selected trees in each program. The full exclusion requires the exhaustive computation. Choose a command according to the intended scope.

| Command | Scope |
|---|---|
| `python3 -IB verify.py --full` | Rebuild and compare all search trees with [search.c](search.c) |
| `python3 -IB verify.py --both` | Also repeat every tree with [replay.c](replay.c) |
| `python3 -IB verify.py --shifts` | Check the optional appendix with [shifts.py](shifts.py) |

The [verification guide](VERIFY.md) gives individual build commands, a positive control, the file format and instructions for splitting the full run. The [Typst source](M24.typ) is included. [Cover.lean](Cover.lean) proves the weight identity and the sharp cover lemma over the integers. The exhaustive C computations run outside Lean.

## Prior work and checks

- Thomas Prellberg, [No-three-in-line sets on the checkerboard grid](https://arxiv.org/pdf/2605.09215v2), for the checkerboard problem and four-direction relaxation.
- Max Cohen, [Certified bounds and boundary reduction for the 24 by 24 checkerboard no-three-in-line problem](https://github.com/cohenmax95/checkerboard-no-three-in-line-n24/tree/v1.1.0), version 1.1.0, 22 July 2026. His construction gives the lower bound. His [dual weights](https://github.com/cohenmax95/checkerboard-no-three-in-line-n24/blob/v1.1.0/dual_certificates.json) are the starting point for the signed extension.
- Grisha Pochuev, [24 × 24 research journal](https://github.com/Grisha-Pochuev/monochromatic-no-three-in-line-solver/blob/cc7f769c6d1fc59bc642db5e4d6326f4db3d9901/24x24/runs/JOURNAL.md) and [R10 data](https://github.com/Grisha-Pochuev/monochromatic-no-three-in-line-solver/blob/cc7f769c6d1fc59bc642db5e4d6326f4db3d9901/24x24/runs/2026-12-19-astra-team-r10-singleton-y4-min-cover/RANKING.json). Profiles 201 and 274 occur at zero-based IDs 1605 and 1763 here, with no restriction on the height of the single left-edge point. The proof does not assume any prior exclusions.

## Review and attribution

This version has not undergone independent peer review. Independent checks of the symmetry reduction and the vacancy bound are particularly welcome. If reporting a computational discrepancy, please include the program, profile ID, compiler version, command and observed result.

OpenAI Codex contributed substantially to the mathematical derivation, implementation, verification and writing. Please cite this version using [CITATION.cff](CITATION.cff).

## Licences

The author's code is available under the [MIT licence](LICENSE). The author's paper, illustration, explanatory text and results are available under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). See [licences by file](LICENSE.md) for the scope of each licence and third-party credits.
