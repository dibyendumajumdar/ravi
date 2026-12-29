# Design: testing the output of the Ravi compiler

Status: implemented. The IR and C are checked by `tests/comptests/test_codegen.lua`, which
`run_tests.sh` runs. The macOS (ARM64) result from CI is still to be checked; see
[Implementation steps](#implementation-steps). Unless stated otherwise, measurements
were made on 2026-12-26 with a prototype that is not in the repository.

## Problem

`tests/comptests/test.lua` tests the compiler (`ravicomp`) by compiling each test
to machine code and running it. It takes about 2 minutes on Windows.

Most of that is not spent running the tests. In a profiled run:

| Step | Share of time |
|---|---|
| MIR compiling the generated C | about 85% |
| Running the compiled code | about 15% |
| Generating the C (`ravicomp`) | under 2% |

One file, `77_luajit_andor_mult.lua`, compiles about 13,000 small chunks and takes
about 73% of the total.

`tests/comptests/expected` held an earlier attempt at checking the generated code.
It covered 47 tests, dated from 2021, no longer matched the compiler, and was not used
by any script.

## Goals

- Check the output of `ravicomp` in a few seconds, without using MIR.
- Show the effect of a compiler change as a diff that can be reviewed.
- Give the same result on every supported platform.

This does not replace the execution tests. See [Limits](#limits).

## Is the output stable enough to compare?

Yes. For 1,677 chunks, covering every active test (with test 77 sampled at 1 in 20):

- Output was byte-identical between Windows (MSVC) and Linux (gcc), both x86-64.
- On a 5,298 chunk subset, repeated runs were byte-identical.
- Generating all the output took 0.9 seconds on Windows.

Replaying the last 10 `ravicomp` commits shows how often expected output would have
changed. Counts are test files out of 121 (test 77 excluded):

| Commit | IR changed | C changed |
|---|---|---|
| #276 array bounds check | 0 | 117 |
| #327 integer constant suffixes | 0 | 102 |
| #283 #307 number formatting | 0 | 46 |
| #281 multiple assignment | 6 | 6 |
| #309 array constructor | 3 | 3 |
| #308 signed zero | 3 | 2 |
| #288 large integer literals | 2 | 2 |
| #311, #312, #313 | 1 each | 1 each |

A change to the code generator alters the C of nearly every test but not the IR. A
change to the parser or linearizer alters both, in a few tests. So the IR and the C
are stored and compared separately.

## Design

### What is compared

`compiler.compile(source, "mymain")` already returns one string containing the IR and
the generated C. The fixed function name keeps the output independent of the JIT's
chunk counter. The string is split into three parts:

1. **IR**: the text between `#if 0` and `#endif` at the start.
2. **Runtime header**: the fixed `Lua_header` text, about 23 KB, the same for every chunk.
3. **C**: everything after the header.

The header is found once, from the output for the chunk `return`: it is the text from
`#ifdef __MIRC__` up to `static int __ravifunc_1(`. Every other chunk must have the
same header, which is checked and then removed. This held for all 1,677 chunks. Tests with embedded C have their
declarations straight after the header, so these stay in the C part.

### Expected files

These replace the earlier contents of `tests/comptests/expected`:

| File | Contents | Tests | Size |
|---|---|---|---|
| `header.c` | Runtime header | one copy | 23 KB |
| `<test>.ir` | IR | all | 1.3 MB |
| `<test>.c` | Generated C | the C set, below | 0.5 MB |

The files replaced totalled 1.6 MB. Storing the C for every test would need
about 10 MB, and every code generator change would rewrite most of it.

A test may compile several chunks. They go in one file, in order, each starting with a
line such as `==== chunk 3`. The last line gives the number of chunks compiled. Test 77
stores every 20th chunk.

Files are read and written in binary mode with LF line endings. `.gitattributes` needs
`tests/comptests/expected/* -text`, so that git does not convert them on Windows.

### The C set

Tests `00` to `52` are small and use 66 of the 89 IR instructions that appeared in the
test suite. The input `codegen_ops.lua` uses the other 23, each in a small function:

`BXOR`, `BXORii`, `C__NEW`, `C__UNSAFE`, `DIVff`, `DIVii`, `EQff`, `FAPUT`, `GET`,
`IAPUT`, `LEff`, `LTff`, `MOD`, `NEWIARRAY`, `POW`, `SUBff`, `TGETsk`, `TOCLOSURE`,
`TOSTRING`, `TOTYPE`, `UNM`, `UNMf`, `UNMi`

It also uses four that no test used before: `MOVfi`, `MOVif`, `TGET` and `TPUT`. The C
set is tests `00` to `52` plus this file, and covers all 93 instructions. These tests are
marked with `code = true` in `tests.lua`. `test.lua` runs `codegen_ops.lua` too, and it
checks the results.

Three instructions in the enum remain unused, as the compiler does not produce them.
`IAGET` and `FAGET` need an array index that is not known to be an integer, which the
type checker rejects ("invalid type in index"). `NOP` is only a placeholder within the
compiler.

### Capturing the chunks

57 of the input files pass source strings to `compiler.load`, and some build those
strings as they run. So the harness has to run the test files to see every chunk, but
it does not need the compiled code.

The harness replaces `compiler.load` and `compiler.loadfile` with functions that:

1. record the output of `compiler.compile` for the source, then
2. return the same source loaded by the interpreter, using `load`.

The test then carries on without using MIR. The prototype captured 1,674 chunks from 119
files this way in 0.66 seconds, with no compile failures. Two cases need care:

- **`15_iarray_sieve`, `17_iarray_sieve`, `21_matrixmul`** run long loops, taking 16 to
  51 seconds each when interpreted. Each has a single chunk, so the harness stops the
  test once it is recorded.
- **`83_string_constants`** uses embedded C, which the interpreter cannot run. The test
  stops with an error at that point, after all its chunks have been recorded.

These four are marked in the list of tests. An error from any other test is a failure. The
harness also fails if the number of chunks differs from the expected file, so a test
that stops early cannot pass unnoticed.

### The harness

A new script, `tests/comptests/test_codegen.lua`, run from `tests/comptests`:

```
ravi test_codegen.lua                      compare all tests
ravi test_codegen.lua 31_assign            compare one test
ravi test_codegen.lua --update             rewrite all expected files
ravi test_codegen.lua --update 31_assign   rewrite one test
```

On a mismatch it prints the test, the chunk number, whether the IR or C differs, and the
first differing line with a few lines around it. It carries on to the other tests, then
exits with an error. For the full change, run `--update` and use `git diff`.

`--update` is never run by `run_tests.sh` or CI.

The list of tests is in `tests.lua`, which both scripts load, so that a new test cannot
be added to one and missed in the other. To add a test, add it to `tests.lua`.

`run_tests.sh` runs `test_codegen.lua` just before `test.lua`. The script needs only
`compiler.compile`, not the JIT.

### How it fits the bug fix process

1. Add the test input and fix the compiler, as now.
2. Run `test_codegen.lua`. The tests it reports are those whose code changed.
3. Run `test.lua`, to show that the new code behaves correctly.
4. Run `--update`, and include the expected files in the change for review.

Step 3 must come before step 4. Otherwise wrong output can be saved as expected.

## Changes needed first

- **Instruction name (done).** The IR dump printed `LIii` for the integer less-than
  instruction. It now prints `LTii`.
- **Compile errors.** When compilation fails, `compiler.compile` prints the message and
  raises whatever value is on top of the Lua stack, usually one of its own arguments. It
  should raise the message. Until then the harness can record that a chunk failed, but
  not why. No current test needs this.

## Limits

- It detects changes, not errors. A bug that is present when the expected files are
  written stays there until an execution test finds it.
- It cannot find bugs in MIR or the runtime, for example #299, where MIR aborted on
  valid generated C.
- An assertion failure or crash in the compiler ends the whole run. The harness prints
  each test's name before starting it, so that the cause is clear.
- ARM64 is untested. `hash_constant` in `linearizer.c` converts a float to `uint32_t`,
  which is undefined for negative and very large values. ARM64 and x86-64 may give
  different results, which could change the order in which string constants are written.
  The macOS CI job will show whether this happens. The fix would be to write constants
  in index order. This has since happened between x86-64 CPUs, see Bug-34 in
  `COMPILER_ISSUES.md`.

So the full execution tests stay in `run_tests.sh` and CI.

## Related: making `test.lua` faster

This is independent of the design above. Test 77 compiled each of its 12,996 expressions
as its own chunk, and MIR parsed the 23 KB header every time. It now puts 64 expressions
in each chunk, each in its own function, which gives 204 chunks. Batches of 32, 128 and
256 were slower.

All the expressions are still checked, and the IR for each one is the same as before. A
wrong result is still reported with the expression that caused it. If the compiler itself
fails, only the batch is known.

| | Before | After |
|---|---|---|
| Test 77 on its own, Windows | 86 s | 41 s |
| `test.lua`, Windows | 118 s | 81 s |
| `test.lua`, Linux (WSL) | 267 s | 135 s |

The figures earlier in this document are from before this change.

## Implementation steps

Each step can be reviewed and committed separately.

1. Fix the `LIii` name (done).
2. Add the shared test list and `test_codegen.lua`. Replace the old expected files with
   the IR files and `header.c` (done). The script takes 0.7 seconds on Windows.
3. Add `codegen_ops.lua` and the C files (done).
4. Add the script to `run_tests.sh` (done), and check the CI results, including macOS
   (to do).
5. Optional: raise the message for compile errors.
6. Optional: batch the expressions in test 77 (done).

## Decisions for review

1. Is 1.8 MB of expected output acceptable? `99_integer_constants`,
   `83_string_constants` and `53_ravi_tests` account for nearly half of the IR, and
   could be sampled like test 77.
2. Should a mismatch fail CI from the start, or only warn until the macOS results are
   known? The proposal is to fail.
