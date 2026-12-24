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
