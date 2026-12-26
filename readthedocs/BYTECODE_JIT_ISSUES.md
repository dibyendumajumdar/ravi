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
| Bug-1 | P2 | Integral floats are rejected when stored in an `integer` local or `integer[]` element | Open   |
| Bug-2 | P2 | `ravi.jit(false)` does not disable the JIT compiler | Open   |

## Findings

### Bug-1 P2 — Bytecode JIT rejects integral floats that the interpreter converts to integer

Status: open; fix proposed below, not implemented.

Added 2026-12-24, found at commit `b5a11ee8` (Linux Release build, MIR backend)
while testing the fix for Bug-5 (#278) in `COMPILER_ISSUES.md`. The interpreter
is correct; the JIT-compiled bytecode differs from it.

Location: `src/ravi_jitshared.c`, `emit_op_movei` (line 1489) and
`emit_IARRAY_SET` (line 812).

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

Proposed fix: use `tointegerns` in both emitters, as `emit_op_toint` in the same
file already does. In `emit_op_movei`:

```c
if (tointegerns(rb, &i)) { setivalue(ra, i); }
```

and in `emit_IARRAY_SET`, replace the `ttisinteger(rc)` test with
`!tointegerns(rc, &i)` and remove the following `i = ivalue(rc);`. Both stores
already use `i`.

Tests: run the forms above with `ravi.jit(false)` and `ravi.auto(true,1)`,
checking value and `math.type`, plus errors for fractional, out-of-range and
non-finite floats, strings and nil.
`tests/language/bug4_integer_array_conversion.ravi` is run only with
`ravi.jit(false)` in `tests/run_tests.sh`; it should be run with the JIT too.

### Bug-2 P2 — `ravi.jit(false)` does not disable the JIT compiler

Status: open.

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

`ravi.jit(false)` changes only the value that `ravi.jit()` returns. Functions are still
compiled, both explicitly and automatically:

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
`tests/run_tests.sh` therefore uses the JIT. On Windows this used to end the script after
test 61, because errors could not be raised through JIT-compiled code. That has been fixed
by generating unwind information in MIR (`patches/mir-win64-unwind.md`), and the script now
passes there, but it still uses the JIT.

To be decided in the fix: whether functions that are already compiled should be
interpreted while the JIT is off. At present `luaD_precall` (`src/ldo.c`) runs the
compiled code of any function that has it, without checking the setting.
