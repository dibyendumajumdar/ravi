# Ravi bytecode JIT issues

Scope: the JIT compiler for Lua/Ravi bytecode (`src/ravi_jitshared.c`,
`src/ravi_mirjit.c`), as reached through `ravi.auto`, `ravi.jit` and
`ravi.compile`. Issues in the interpreter are in `INTERPRETER_REVIEW.md` and
issues in the new compiler (ravicomp) are in `COMPILER_ISSUES.md`.

"Interpreter" below means the result with `ravi.jit(false)`; "JIT" means the
result with `ravi.auto(true,1)`. Priorities are as in `COMPILER_ISSUES.md`.

## Summary

| Id    | Pri | Issue | Status |
|-------|---|---|--------|
| Bug-1 #325 | P2 | Integral floats are rejected when stored in an `integer` local or `integer[]` element | Fixed  |
| Bug-2 #326 | P2 | `ravi.jit(false)` does not disable the JIT compiler | Fixed  |
| Bug-3 #327 | P1 | Some negative integer constants are wrong in JIT code | Fixed  |
| Bug-4 #339 | P1 | A `for` loop with a float limit gives float loop variables | Open   |

## Findings

### Bug-1 P2 — Bytecode JIT rejects integral floats that the interpreter converts to integer

Status: fixed in `src/ravi_jitshared.c`. The description and line
numbers below refer to the code before the fix.

Added 2026-12-24, found at commit `b5a11ee8` (Linux Release build, MIR backend)
while testing the fix for Bug-5 (#278) in `COMPILER_ISSUES.md`. The interpreter
is correct; the JIT-compiled bytecode differs from it.

Location: `src/ravi_jitshared.c`, `emit_op_movei` (line 1516) and
`emit_IARRAY_SET` (line 825).

A float with an integral value is a valid value for an `integer` local or an
`integer[]` element and is converted. JIT-compiled code raises an error instead:

```lua
local function f() return 2.0 end
local x: integer = 1
x = f()
print(x)
-- ravi.jit(false): 2     ravi.auto(true,1): error "integer expected"

local t = {2.0}
local a: integer[] = {1}
a[1] = t[1]
print(a[1])
-- ravi.jit(false): 2     ravi.auto(true,1): error "integer expected"
```

With automatic compilation, whether a program fails can therefore depend on
whether a function has been compiled yet.

Cause: both emitters generate a test for `ttisinteger` and raise the error
otherwise. The interpreter's `OP_RAVI_MOVEI` and `OP_RAVI_IARRAY_SET`
(`src/lvm.c`) use `tointegerns`, which also accepts integral floats.

| Form | Interpreter | JIT |
|---|---|---|
| `x = f()`, `x, y = f()`, `x, p = p, q` (`MOVEI`) | converted | error |
| `a[1] = f()`, `a[1] = t[1]`, `a[1] = d` with `d` a `number` local (`IARRAY_SET`) | converted | error |
| `x = t[1]`, `x = y`, `local x: integer = f()`, `integer` parameter or upvalue | converted | converted |
| integer to `number` local, upvalue or `number[]` element | converted | converted |
| `2.5` to an `integer` local | error | error |

Fix: both emitters now use `tointegerns`, as `emit_op_toint` in the same
file already does. In `emit_op_movei`:

```c
membuff_add_string(&fn->body, "i = 0;\n");
membuff_add_string(&fn->body, "if (tointegerns(rb, &i)) { setivalue(ra, i); }\n");
```

and in `emit_IARRAY_SET`, where the line `i = ivalue(rc);` after the test has been removed:

```c
membuff_add_string(&fn->body, "i = 0;\n");
membuff_add_string(&fn->body, "if (!tointegerns(rc, &i)) {\n");
```

- `tointegerns` is already defined in the generated code, with the same meaning as in the
  interpreter: integers and integral floats that fit in an integer are accepted, and
  strings are not. An integer is still handled without a function call.
- The error for other values does not change. It is raised before the array is changed and
  before the index is checked, as in the interpreter.
- These are the only two emitters that differ. The other typed moves, conversions and array
  stores in `ravi_jitshared.c` were compared with `luaV_execute` and accept the same values.
  Upvalue assignments and array constructors were not affected.
- The new compiler already uses `tointegerns` for these operations.

Speed, in loops of 20 million iterations on Linux: storing an untyped integer in an
`integer[]` took about 0.1 seconds instead of 0.085, and two loops with other integer
arithmetic took 4% to 6% longer. A store in a loop with other arithmetic, and assignments to
`integer` locals, did not become slower. Using a separate variable instead of `i`, whose
address is now taken, was also tried. It was not faster, and array stores were slower.

Tests: `tests/language/jit1_integral_floats.lua`, run with `ravi.jit(false)` and with
`ravi.auto(true,1)`. It checks the value and `math.type` for each form in the table above that
stores an integer, errors for fractional, out-of-range and non-finite floats, strings, `nil` and other
types, and that a rejected value leaves the array unchanged.
`tests/language/bug4_integer_array_conversion.ravi` was run only with `ravi.jit(false)`. It is
now run with `ravi.auto(true,1)` too. Both fail with `ravi.auto(true,1)` without the fix.

### Bug-2 P2 — `ravi.jit(false)` does not disable the JIT compiler

Status: fixed.

Added 2026-12-25, found at commit `a1ace741` (MIR backend, Windows and Linux Release
builds) while running the interpreter tests on Windows.

Location: `src/ravi_mirjit.c`, `raviV_compile` (line 416).

The three functions are meant to work together as follows:

- `ravi.jit()` turns the JIT on or off as a feature. When it is off, nothing should be
  compiled.
- `ravi.auto()` applies only when the JIT is on. It helps to decide which functions are
  considered for compilation.
- `ravi.compile()` compiles the given function, or table of functions, and takes
  precedence over `ravi.auto()`. It does not take precedence over `ravi.jit()`.

Before the fix, `ravi.jit(false)` changed only the value that `ravi.jit()` returns. Functions
were still compiled, both explicitly and automatically:

```lua
ravi.jit(false)
local function f() return 42 end
print(ravi.compile(f), ravi.iscompiled(f))

ravi.auto(true, 1, 1)
local function g() return 42 end
for i = 1, 5 do g() end
print(ravi.iscompiled(g))
```

Expected: `false false`, then `false`. Actual: `true true`, then `true`.

| JIT | Auto | Function that meets the auto thresholds | `ravi.compile(f)` |
|---|---|---|---|
| on | off | not compiled | compiled |
| on | on | compiled | compiled |
| off | off | not compiled | compiled; should not be |
| off | on | compiled; should not be | compiled; should not be |

Cause: `raviV_setjitenabled` stores the setting in `enabled_`, but only
`raviV_getjitenabled` reads it. `raviV_compile`, which handles both explicit and
automatic compilation, does not check it. The LLVM backend did, at the start of its
own `raviV_compile`. The MIR backend has not had the check since it was added in
`4e445f46`, and LLVM support was removed in `66511033`.

Effect on tests: automatic compilation is off by default, so a script run with
`ravi.jit(false)` is interpreted unless it calls `ravi.auto` or `ravi.compile` itself.
`tests/language/ravi_tests1.ravi` calls both. Its `ravi.jit(false)` entry in
`tests/run_tests.sh` therefore used the JIT. On Windows this used to end the script after
test 61, because errors could not be raised through JIT-compiled code. That has been fixed
by generating unwind information in MIR (`patches/mir-win64-unwind.md`), but the
script still used the JIT until this fix.

Fix: `raviV_compile` now checks the setting, after the existing check that `G->ravi_state`
is not `NULL`:

```c
if (!G->ravi_state->enabled_) /* JIT is turned off */
  return false;
```

Explicit and automatic compilation both go through this function, so no other check is
needed. The check comes before the execution count is updated and does not change
`jit_status`, so a function that was not compiled while the JIT was off can still be
compiled after `ravi.jit(true)`.

Functions that are already compiled continue to run their compiled code while the JIT is
off, and `luaD_precall` (`src/ldo.c`) is not changed:

- Functions created by the new compiler have a `jit_function` but no bytecode, so they
  cannot be interpreted. `luaD_precall` would have to tell them apart from functions
  compiled from bytecode.
- The LLVM backend behaved in the same way.

For such a function `ravi.compile()` and `ravi.iscompiled()` still return `true` while the
JIT is off, as `raviV_compile` checks for a compiled function first. To run a script
without the JIT, `ravi.jit(false)` must therefore be called before anything is compiled, as
`tests/run_tests.sh` does.

The new compiler is not affected by the setting. `compiler.load` generates machine code
through MIR without calling `raviV_compile`, and has no interpreted form to use instead.

The description of `ravi.jit` in `ravi-reference.rst` now says this.

Tests: `tests/language/jit2_disable.lua`, run with `ravi.jit(false)` and with
`ravi.auto(true,1)`. It sets the JIT and auto options itself, and checks:

- each row of the table above, with `ravi.compile` and `ravi.iscompiled`;
- `ravi.compile` with a table of functions while the JIT is off;
- that the same functions can be compiled after `ravi.jit(true)`, and that a function
  called while the JIT was off can then be compiled automatically;
- that a function compiled before `ravi.jit(false)` still runs and gives the right result.

The test fails without the fix. With it, all entries in `tests/run_tests.sh` pass in
Release builds on Windows and Linux.

### Bug-3 P1 — Some negative integer constants are wrong in JIT code

Status: fixed, without a change to MIR. The c2mir bug behind the Windows case is reported
upstream as
[vnmakarov/mir#516](https://github.com/vnmakarov/mir/issues/516).

Added 2026-12-26, found at commit `fa77b4e1` (Windows x64, MSVC Release build, MIR
backend). On Linux only the smallest integer is affected, see below.

Location: `mir/c2mir/c2mir.c`, `get_int_node_from_repr` (line 1917), reached from the
constants emitted by `src/ravi_jitshared.c`.

On Windows, integer constants from -4294967295 to -2147483648 get the wrong value, without
an error:

```lua
local function id(...) return ... end
local a, b, c = -2147483648, -2147483649, -4294967295
print(a, b, c)
print(id(-2147483647 - 1) == -2147483648)
```

| | Interpreter | JIT on Windows |
|---|---|---|
| `a` | -2147483648 | 2147483648 |
| `b` | -2147483649 | 2147483647 |
| `c` | -4294967295 | 1 |
| comparison | true | false |

Assignments, comparisons and typed arithmetic with such a constant are wrong. For example,
`i - -2147483648` with `i` an `integer` local holding 5 gives -2147483643 instead of
2147483653. Positive constants, and negative ones outside this range, gave the right
results, except for the smallest integer.

Comparisons with the smallest integer are wrong on both Linux and Windows:

```lua
local i: integer = 5
print(i < -9223372036854775807-1, i > -9223372036854775807-1)
-- interpreter: false true     JIT: true false
```

Cause: the JIT writes the constant into the generated C code as plain decimal, for example
`setivalue(ra, -2147483648);`. C reads this as the constant `2147483648` with a minus sign
applied to it. A decimal constant without a `U` suffix must have a signed type, so here it
should be `long long`. c2mir also tries `unsigned long`, before `long long`. On Windows
`long` has 32 bits, so the constant becomes a 32-bit unsigned value and negating it wraps
around. On Linux `long` has 64 bits, so these constants fit in `long`.

The Windows case is a bug in c2mir, also present in upstream MIR 1.1.1 (`ed184d2b`) and reported there
as [vnmakarov/mir#516](https://github.com/vnmakarov/mir/issues/516). It can be seen without
Ravi:

```c
extern int printf (const char *, ...);
int main (void) {
  long long a = -2147483648;
  printf ("%lld %d\n", a, (int) sizeof (2147483648));
  return 0;
}
```

This should print `-2147483648 8`. With `c2m` on Windows it prints `2147483648 4`. Line
1905 has the same problem for constants with an `L` suffix.

The smallest integer is written as `-9223372036854775808`. The constant without its sign
does not fit in `long long`, so it becomes unsigned, and so does the comparison. This is not
a c2mir bug: C has no signed decimal constant of that size. The fix for mir#516 will not
change it.

Effect on tests: with the JIT on, `strings.lua`, `tpack.lua`, `math.lua` and `sort.lua` in
`tests/lua53` failed on Windows. All four had this cause, and pass with the fix.

The new compiler emitted constants in the same way (`ravicomp/src/codegen.c`) and had the
same problem:

```lua
local compiler = require('compiler')
compiler.load("print(-2147483648)")()  -- prints 2147483648 on Windows
```

Fix: every integer constant is now emitted with an `LL` suffix, and the smallest integer as
`(-9223372036854775807LL - 1)`. The constants then have the type of `lua_Integer` on every
platform, and no change to MIR is needed. The upstream fix would also correct the Windows
case, but not comparisons with the smallest integer.

`src/ravi_jitshared.c` and `ravicomp/src/codegen.c` each have a function
`emit_integer_constant` for this. All code that writes an integer constant uses it.

Tests: `tests/language/jit3_integer_constants.lua`, run with `ravi.jit(false)` and with
`ravi.auto(true,1)`, and `tests/comptests/inputs/99_integer_constants.lua` for the new
compiler. They use constants at and around -2147483648, -4294967295 and the smallest integer
in assignments, comparisons, arithmetic, bitwise operations, tables and arrays.

### Bug-4 #339 P1 — A `for` loop with a float limit gives float loop variables in JIT code

Status: open, fix designed. See "Proposed fix" below.

Added 2026-12-29, found at commit `89c52090` (Windows x64, MSVC Release build, MIR backend) while
testing the fix for Bug-12 (#338) in `INTERPRETER_REVIEW.md`. It is not caused by that fix: the
code before it fails in the same way.

Location: `src/ravi_jitshared.c`, `emit_op_forprep` (line 1742).

If the start and step of a loop are integers, the loop variable is an integer in Lua, whatever
the type of the limit. In JIT code it is a float if the limit is a float:

```lua
local n = 4
for i = 1, n / 2 do print(i) end
-- ravi.jit(false): 1 2     ravi.auto(true,1): 1.0 2.0
```

This makes valid code fail, as a float cannot be used as the index of a typed array:

```lua
local a: number[] = {1, 2, 3, 4}
local n = 4
for i = 1, n / 2 do local x = a[i] end
-- ravi.jit(false): no error
-- ravi.auto(true,1): error "attempt to index a number value (local 'i')"
```

Reading an `integer[]` and assigning to an element of a `number[]` fail in the same way.

| Loop | Interpreter | JIT |
|---|---|---|
| `for i = 1, 1.5` | 1 | 1.0 |
| `for i = 1, 3.0` | 1, 2, 3 | 1.0, 2.0, 3.0 |
| `for i = 3, 1.5, -1` | 3, 2 | 3.0, 2.0 |
| `for i = 1, math.huge` | 1, 2, 3, ... | 1.0, 2.0, 3.0, ... |
| `for i = 9007199254740993, 9007199254740995.0` | 4 iterations | does not end |
| `for i = 1, 0/0, -1` | 1, 0, -1, ... | no iterations |
| `for i = 1, '3'` | 1, 2, 3 | error "for llimit must be a number" |

In the fifth loop the values are above 2^53, where adding 1 to a float can leave it unchanged.

Only loops that use `OP_FORPREP` are affected. A loop such as `for i = 1, #t / 2`, where the limit
starts with `#` and the step is a positive constant, uses `OP_RAVI_FORPREP_I1` or
`OP_RAVI_FORPREP_IP` and is correct since the fix for #338. `for i = 1, (#t) / 2` and
`for i = 5, #t / 2, -1` are affected.

Cause: the generated code uses an integer loop only if all three values are integers:

```c
if (ttisinteger(ra) && ttisinteger(rc) && ttisinteger(rb)) {
```

Otherwise it converts all of them to floats. The interpreter's `OP_FORPREP` (`src/lvm.c`) tests
only the start and step, and rounds the limit to an integer with `luaV_forlimit`.

Related: the generated code also rejects strings, because it tests the values with `ttisnumber`,
while the interpreter converts them. This applies to the start value and step as well as the
limit: `for i = '1', 2` gives the error "for initial value must be a number".

#### Proposed fix

Designed 2026-12-29 and tested in a copy of the sources (commit `60f36b82`). Not yet implemented here.

Only `emit_op_forprep` in `src/ravi_jitshared.c` changes. The generated code follows `OP_FORPREP` in the interpreter:

1. If the start and step are integers, the loop is an integer loop. A limit that is not an integer is rounded with `luaV_forlimit`, as `emit_op_iforprep`
   does since the fix for #338. If `luaV_forlimit` reports that the loop must not run, the start value is set to 0, as in the interpreter.
2. Otherwise the loop is a float loop. The three values are converted with `tonumber`, which accepts strings, in place of `ttisnumber` and `tonumberns`.
   They are checked in the same order as now: limit, step, start.

The generated code, for a loop that uses register 3:

```c
if (ttisinteger(ra) && ttisinteger(rc)) {
 i_3 = ivalue(ra);
 step_3 = ivalue(rc);
 if (ttisinteger(rb)) limit_3 = ivalue(rb);
 else {
  lua_Integer ilimit = 0;
  int stopnow = 0;
  if (!luaV_forlimit(rb, &ilimit, step_3, &stopnow)) { /* error: limit must be a number */ }
  limit_3 = ilimit;
  if (stopnow) i_3 = 0;
 }
 i_3 -= step_3;
 intloop_3 = 1;
}
else {
 lua_Number nval = 0.0;
 if (!tonumber(rb, &nval)) { /* error: limit must be a number */ }
 nlimit_3 = nval;
 /* the same for the step and the start value */
 ninit_3 -= nstep_3;
 intloop_3 = 0;
}
```

- `ilimit`, `stopnow` and `nval` are separate variables so that the address of the loop's own variables is not taken, which could make the loop slower.
- `OP_FORLOOP` does not change. A loop with three integers does the same work as before, and calls no function.
- `luaV_forlimit` and `luaV_tonumber_` are already available to JIT code. The interpreter, the parser and MIR do not change.
- The text of the errors does not change. It differs slightly from the interpreter's: "for llimit must be a number" in place of "'for' limit must be a number".

**Results with the prototype.**

- 8,750 combinations of start, limit and step were compared with the interpreter: integers, floats, infinity, NaN, values near the limits of integers and
  above 2^53, strings, and values that are not numbers. On Windows 2,390 differ without the fix. With the fix none differ, on Windows (MSVC) and Linux (Debian, gcc),
  apart from the text of the errors.
- Every test in `tests/run_tests.sh` passes on Windows and Linux, in Release builds.
- Speed, measured on Windows: no significant change for integer loops and for short loops. The time of a float loop varies between 0.130 s and 0.156 s with the
  position of the code in memory, both with and without the fix.

**Tests.** `tests/language/jit4_for_limit.lua`, to be run from `tests/run_tests.sh` with `ravi.jit(false)` and `ravi.auto(true,1)`: rounding in both directions, limits outside
the range of integers, NaN, strings, errors, indexes of typed arrays, and nested loops. It passes with the prototype, and fails without the fix when the JIT is on.
