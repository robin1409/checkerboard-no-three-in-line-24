# Reproducing the M24 computation

The claim is that 36 is the maximum on either colour of the 24 × 24 grid. Coordinates run from 0 to 23. All Euclidean slopes count. Read pages 1–3 of [M24.pdf](M24.pdf) for the proof, page 4 for an optional analysis of the shift family. No outside case exclusions are assumed.

## Automated verification

Run `python3 -IB verify.py` from the repository root. This checks file integrity and invokes the Python checker. It builds both C programs, compares all inputs, recomputes seven selected trees in each implementation and runs the extra audits for IDs 1 and 2. Use `CC=clang` or `CC=gcc` to select a compiler. It uses a temporary directory, leaves the source files untouched and returns nonzero on any failure.

| Command | Additional work beyond the quick test |
|---|---|
| `python3 -IB verify.py --full` | All 1,858 trees with search.c |
| `python3 -IB verify.py --both` | All 1,858 trees with both C programs |
| `python3 -IB verify.py --shifts` | All shifts in the finite part of the appendix |

The full runs are computationally expensive. To split the primary run, use consecutive half-open ID ranges covering [0,1858), concatenate in ID order, then compare every byte with results.txt. The five input fields for the second program come from `./search liste`. The two programs agree on the full output with SHA-256 digest `2d2ecd27b4b8ee8de90ce577c48addc68e2f16c557da5a5491652b0e412ac2d5`.

## Manual quick check

Work in this directory with Python 3.9 or later and a C17 compiler on a 64-bit platform with 8-bit bytes, 32-bit int and 64-bit unsigned long long. Keep assertions enabled. The Python scripts use only the standard library. The C programs use the standard C library. The examples below use a POSIX shell and common command-line utilities.

~~~sh
set -eu
sha256sum -c SHA256SUMS
python3 -IB check.py
cc -std=c17 -O3 search.c -o search
cc -std=c17 -O3 replay.c -o replay
./search liste > inputs.txt
cut -d' ' -f1-5 results.txt > expected.txt
cmp inputs.txt expected.txt
./search 1090 1091 > small.txt
sed -n '1091p' results.txt > expected-small.txt
cmp small.txt expected-small.txt
sed -n '1091p' inputs.txt | ./replay > replay-small.txt
cmp small.txt replay-small.txt
~~~

The Python checker verifies Cohen’s witness and generates the two word lists by joining halves. It checks every input profile and minimum budget against the recorded output. The smallest search above visits 26 nodes. These checks do not certify every exclusion. The digest file only detects changes to the supplied files.

## Reproduce the upper bound

The following full run is the computational part of the proof. It starts with the board and generates its own inputs. Allow for 90,200,662,906 recursive calls. A clean exit and an exact file match are required.

~~~sh
set -eu
./search > computed.txt
cmp computed.txt results.txt
~~~

For a second implementation using ordered cell lists and reduced directions, run the following after generating inputs.txt above. It recomputes the budgets and all search trees. Both implementations have already completed these full runs and agreed byte for byte. They share the mathematical search rule. The logged counts are useful for comparison and cannot replace the runs.

~~~sh
set -eu
./replay < inputs.txt > rebuilt.txt
cmp rebuilt.txt results.txt
~~~

One output row gives the zero-based ID, four side counts (left, right, bottom, top), the U and V words, minimum budget, hit bit and number of nodes. Words use increasing indices, retaining leading zeros. A hit would append its coordinates and stop a target-37 run with exit status 3. The result rows use ASCII and LF line endings. Command-line ranges are half-open. R10 profiles 201 and 274, allowing any singleton height, correspond to IDs 1605 and 1763. ID 476 has no left-edge point.

Line order is U, V, sides, interior columns, interior rows, each family in increasing index order. The first implementation pads its arrays with unused zero entries. Ties in branch count prefer larger demand, then earlier line. On choosing a point, a line of initial quota one closes immediately. On a line of quota two, the pair of selected points excludes every remaining point on that line. Both programs check their geometric representation against determinants on all board triples at startup.

## More checks

Compile with the optional audit flag to check maintained counts and branching in search.c, and every child against direct determinants in replay.c. The example visits 401,882 nodes in each implementation.

~~~sh
set -eu
cc -std=c17 -O3 -DNACHZAEHLEN search.c -o audit
cc -std=c17 -O3 -DNACHZAEHLEN replay.c -o audit2
./audit 1 3 > sample.txt
sed -n '2,3p' results.txt > expected-sample.txt
cmp sample.txt expected-sample.txt
sed -n '2,3p' inputs.txt | ./audit2 > sample2.txt
cmp sample2.txt expected-sample.txt
~~~

The optional command below checks the appendix independently of results.txt. It examines all 6,167 profiles and all shifts through radius 70, so it takes longer than the ordinary Python check. The analytic tail estimate is on page 4.

~~~sh
python3 -IB shifts.py
~~~

For a positive control, run the following command. This separate 36-point search visits 338,108,235 nodes. The spelling of the command-line options is retained from the original programs.

~~~sh
./search zeuge
~~~

Cover.lean is optional. The verified combination was Lean 4.34.0-rc2 and [Mathlib at commit 85e3a25](https://github.com/leanprover-community/mathlib4/tree/85e3a25e006c35636f0e53b0e9296caca2685bc0). In that Mathlib checkout with its dependencies built, run `lake env lean /absolute/path/to/Cover.lean` using the path of the supplied file. The identity, cover and equality example require no external enumeration. This file covers the weight lemma only. Full exhaustion of the search trees is outside the Lean kernel.

## Typesetting

[M24.typ](M24.typ) is the self-contained source of the four-page paper. The PDF was built with Typst 0.15.1, Libertinus Serif and DejaVu Sans and Sans Mono. To typeset your own copy without changing the archived file, use `typst compile M24.typ local.pdf`.

See the [project overview](README.md) for attribution and scope.
