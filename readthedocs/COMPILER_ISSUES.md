# Ravi compiler (ravicomp) issues

Tested 2026-11-12 at commit `abe1eebf630971615afa087524c65f703fbcb13c`.
Scope: the new compiler framework in `ravicomp/` (parser, linearizer, C code
generator, embedded chibicc front end) as reached through `compiler.load`,
`compiler.loadfile` and `compiler.compile`. The interpreter and the bytecode
JIT are excluded. No implementation files changed during the original investigation.
Later fix and review notes are identified below; Bug-19 was added during the
2026-11-13 review of the Bug-1 fix.

## Method

- Built Release (as in `.github/workflows/build.yml`) and Debug with ASAN
  (`-DCMAKE_BUILD_TYPE=Debug -DLTESTS=OFF`), Linux x86-64, gcc, MIR backend.
- Ran `tests/run_tests.sh` on Release: all pass, including
  `tests/comptests/test.lua`.
- Ran `tests/comptests/test.lua` on Debug/ASAN: aborts (Bug-13).
- Differential testing: about 320 small snippets, each run in its own process
  through `load` (reference) and `compiler.load`, comparing returned values or
  whether an error was raised. Run on both Release and Debug/ASAN.
- One AOT round trip (`compiler.compile` → gcc → `package.load_ravi_lib`)
  produced the correct result. AOT was not tested further; every issue below
  was observed on the JIT path, but all except the MIR-specific diagnostics
  originate in the generated C and should affect AOT equally.

"Interpreter" below means the result from `load`; "compiled" means the result
from `compiler.load`. Locations are given where the cause was confirmed from
the generated C or the source; otherwise the issue is marked as not localised.

Priorities: P1 = silent wrong result or memory unsafety in ordinary code;
P2 = crash, hang or wrong result in edge cases, or valid code rejected;
P3 = minor divergence or diagnostic quality.

## Summary

| Id          | Pri | Issue | Status |
|-------------|---|---|--------|
| Bug-1 #274  | P1 | Multi-value `return` overwrites values it has not yet read | Fixed  |
| Bug-2 #275  | P1 | Integer `/` is compiled as C integer division; SIGFPE on zero | Fixed   |
| Bug-3 #276  | P1 | Typed array reads have no bounds check | Fixed  |
| Bug-4 #277  | P1 | String constants are emitted unescaped / corrupt the generated C | Fixed (except trigraphs, by decision) |
| Bug-5 #278  | P1 | Float assigned to an `integer` local is bit-reinterpreted | Fixed  |
| Bug-6 #279  | P2 | `integer` parameters and upvalues are not converted from float | Fixed  |
| Bug-7 #280  | P2 | `(f())` is not adjusted to one value when `f` returns nothing | Fixed  |
| Bug-8 #281  | P2 | Multiple assignment evaluates target subexpressions too late | Fixed  |
| Bug-9 #282  | P2 | Numeric `for` loop overflows at `math.maxinteger` and never ends | Open (not a compiler bug: the interpreter does the same) |
| Bug-10 #283 | P2 | Constant-folded infinity and NaN are emitted as identifiers | Fixed  |
| Bug-11 #284 | P2 | `and` / `or` with a call operand fails to compile | Fixed  |
| Bug-12 #285 | P2 | Negative constant shift count emits invalid C | Fixed |
| Bug-13 #286 | P2 | Out-of-bounds read in chibicc `C_equal` (ASAN) | Fixed  |
| Bug-14 #287 | P1 | Local `_ENV` uses the wrong register; string key on a typed array uses the wrong instruction | Fixed   |
| Bug-15 #288 | P3 | Large decimal integer literals become floats | Fixed  |
| Bug-16 #289 | P3 | `\u{XXX}` escape is rejected by the lexer | Fixed |
| Bug-17 #290 | P3 | Constant `1//0` and `1%0` are compile-time errors | Fixed |
| Bug-18 #291 | P3 | `@number` cast of an integer-typed expression fails to compile | Fixed |
| Bug-19 #295 | P1 | Local values are read too late in return lists and call arguments | Fixed  |
| Bug-20 #296 | P2 | Indexed or global left operand of a binary operator is loaded after the right operand is evaluated | Fixed  |
| Bug-21 #297 | P2 | Method call passes a local or upvalue receiver as `self` after the arguments are evaluated | Fixed  |
| Bug-22 #311  | P2 | Generic `for` with a field or chained iterator call asks for one value instead of three | Fixed  |
| Bug-23 #299  | P1 | MIR code generator aborts on a float operation with the same variable as both operands | Fixed  |
| Bug-24 #300  | P1 | `for` loop expressions see the loop's own variables | Fixed   |
| Bug-25 #307  | P1 | Float constants stored in a `number[]` lose precision | Fixed  |
| Bug-26 #308   | P2 | `0.0` and `-0.0` in the same function become the same constant | Fixed  |
| Bug-27 #309  | P2 | A typed array constructor rejects values that need conversion | Fixed  |
| Bug-28 #312  | P1 | Swapping typed locals (`a, b = b, a`) loses a value | Fixed  |
| Bug-29 #313 | P2 | Multiple assignment to a field or global with too few values fails to compile | Fixed  |
| Bug-30 #328  | P2 | `@integer f()` and `@number f()` fail to compile | Fixed |
| Bug-31 #329  | P3 | Integer overflow is undefined behaviour in AOT builds | Fixed |
| Bug-32 #335  | P1 | Right shift of a negative constant gives a wrong result | Fixed |
| Bug-33 #336  | P2 | A typed number used as a condition fails to compile | Fixed |
| Bug-34 #340  | P3 | Order of string constants in the generated C depends on the CPU of the build machine | Fixed |
| Bug-35 #341     | P2 | Assigning too few values to a typed variable does not raise an error | Fixed |
| Bug-36 #214     | P3 | The compiler treats `boolean` as a predefined type, but does not check it | Fixed |
| Bug-37 #342     | P1 | A captured `integer` or `number` that is declared without a value holds nil | Fixed |
| Lim-1 #292  | — | Recursion depth limited to about 190; no tail calls | Open   |
| Lim-2 #293  | — | Numeric `for` loops support integer bounds only | Open   |
| Lim-3 #294  | — | Table constructor ordering differs for duplicate keys | Open   |
| Lim-4       | — | Runtime errors in compiled code have no source location | Open   |
| Test-1      | — | `test.lua` reports success when lua-Harness checks fail | Fixed  |

## Invariant: some types are never nil

A variable of type `integer`, `number`, `integer[]`, `number[]` or `table` must never hold nil, at any point where it can be read. Variables of type `string`, `closure` and
user-defined types can be nil, and so can variables without a type.

The compiler depends on this and does not check for nil when it reads such a variable. For example, an `integer` in a Lua register is read with `ivalue(reg)`, without
looking at the type tag. If the variable holds nil, this returns whatever was in the register before: no error is raised, and the value is garbage.

So nil must be stopped before it is stored. This is done as follows:

| How a value reaches the variable | What enforces the rule |
|---|---|
| A nil constant: `v = nil` | Compile-time error, `typecheck_var_assignment` |
| No value in an assignment: `x, v = 1` | Compile-time error, `typecheck_missing_value` (Bug-35) |
| A value whose type is not known: `v = f()`, `v = t.x`, also a missing result of a call | Run-time check before the store: `linearize_store_var` calls `instruct_totype` |
| A parameter, also if the argument is missing | Run-time check when the function is entered, `linearize_function_args` |
| A declaration without a value: `local v: integer` | Initial value: 0, 0.0, or a new array or table (the interpreter rejects arrays and tables without a value). Set by `emit_op_init` and `linearize_assignment` |

Rules for changes to the compiler:

1. Never generate a store of nil to a variable of these types, not even one that is not reached.
2. If the type of a value is not known, check it before the store, not after.
3. Give an expression one of these types only if its value cannot be nil. Operators can call metamethods, which can return nil, so the type of an operand must be known too.
4. `is_nillable` in `linearizer.c` returns true for `table`, so `is_compatible` accepts nil for it. Only the type checker prevents such a store. Do not rely on `is_nillable`
   for this rule.

**Audit, 2026-12-29, at commit `c8d6e08e`.** 1,580 generated programs were run: declarations, assignments, missing values, calls that return too few values or nil, casts,
parameters, upvalues, loops, `goto`, and operators whose metamethods return nil, for each of the five types. For captured variables the stored value was read with
`debug.getupvalue`, which shows the type tag.

- 22 programs broke the rule. All had the same cause, Bug-37. With that fix, none do, on Windows and Linux.
- None of them was caused by the fixes described in this document. The same programs were run on Linux at commit `abe1eebf`, before those fixes: 24 broke the rule. These are the
  same 22, and two with a missing value in an assignment, which Bug-35 fixed.
- No program breaks the rule in the interpreter or the bytecode JIT.
- Not covered: values stored by embedded C, `debug.setlocal` and `debug.setupvalue`, and ahead-of-time compilation.

## Findings

### Bug-1 P1 — Multi-value `return` overwrites values it has not yet read

Location: `ravicomp/src/codegen.c`, `emit_op_ret` (line 1350).

Return values are copied one at a time to `S(0)`, `S(1)`, … where
`S(k) = ci->func + k`. Registers are `R(k) = base + k`. For the non-vararg
frames currently generated (`is_vararg = 0`), `base = ci->func + 1`, so writing
`S(k)` destroys `R(k-1)` for `k >= 1`. Any later return value that still lives in a lower
register is read after it has been overwritten.

```lua
local a, b, c = "A", "B", "C"
return c, b, a
-- interpreter: C B A      compiled: C B B

local function f(a, b, c) return 0, 0, a, b, c end
return f(1, 2, 3)
-- interpreter: 0 0 1 2 3  compiled: 0 0 0 0 0
```

Generated C for `return Tflt(2), Tflt(3), T(0)`:

```c
{ TValue *dst_reg = S(0); setfltvalue(dst_reg, raviX__f_2); }
{ TValue *dst_reg = S(1); setfltvalue(dst_reg, raviX__f_3); }   /* S(1) == R(0) */
{ const TValue *src_reg = R(0); TValue *dst_reg = S(2); ... }    /* reads clobbered R(0) */
```

The hazard is not limited to locals. The `RET` instruction accepts any pseudo
as an operand, and stack temps and a trailing multi-result range are
overwritten in the same way:

```lua
gt = {x = "X"}
return "p", "q", gt.x
-- IR: RET {'p' Ks, 'q' Ks, T(0)}; no locals, so T(0) is R(0) == S(1)
-- interpreter: p q X      compiled: p q q

local function g() return 7, 8 end
return 1, 2, 3, 4, g()
-- IR: RET {1, 2, 3, 4, T(0..)}; the range starts at R(1) == S(2)
-- interpreter: 1 2 3 4 7 8   compiled: 1 2 3 4 3 4
```

Operand `j` (0-based) held in register `r` is overwritten before it is read
when `r <= j - 2`. For a trailing range starting at register `r` the copy is
additionally an overlapping ascending copy with the destination above the
source when `r < j - 1`.

Returning two values, or values already in ascending register order
(`return a, b, c`), happens to work, which is why the existing tests pass.

#### Fix

Status: implemented in `emit_op_ret` (`ravicomp/src/codegen.c`) with tests in
`tests/comptests/inputs/79_return_overlap.lua`. The design
follows.

Implementation note: the upward range copy recomputes both pointers from the
remaining count on each iteration. A first version that pre-decremented two
pointers inside `while (nrange-- > 0)` returned `1 2 3 4 8 8` for
`return 1, 2, 3, 4, g()` under the MIR C compiler, although the C is valid.
The cause was not investigated; it may be a separate MIR/c2mir problem.

Fix in the code generator only: `emit_op_ret` in `ravicomp/src/codegen.c`.
The IR and the linearizer are unchanged; `RET` keeps accepting arbitrary
operands.

Why this fix is in the code generator: one alternative is to materialize the
whole return list, including constants and typed C temps, in consecutive
stack temps and copy that block forward. That adds moves in the common case
and gives up returning typed values straight from C variables. The selective
saves here address the overlap caused by where `emit_op_ret` places results.

This fixes overlap during result placement only. It does not address local
references whose values change while later return expressions or call
arguments are evaluated. That separate IR value-capture issue is Bug-19;
saving a value in `emit_op_ret` cannot recover its value before an earlier call.

Why not reorder the copies: no order is safe in general. `return c, b, a`
with `a, b, c` in `R(0), R(1), R(2)` fails ascending (writing `S(1)` destroys
`a`) and descending (writing `S(2)` destroys `b`). A temporary is required.

Definitions. `n` is the number of `RET` operands. The fixed operands are those
that are not a trailing `PSEUDO_RANGE`. An operand is *stack-resident* if it is
a local `PSEUDO_SYMBOL`, `PSEUDO_TEMP_ANY` or `PSEUDO_RANGE_SELECT`; its
register `r` is `compute_register_from_base()`. Upvalue symbols, constants,
`nil`/`true`/`false` and typed temps (`PSEUDO_TEMP_INT/FLT/BOOL`) are never
stack-resident in this frame and need no handling. All registers are known at
code-generation time, so every decision below is static.

1. **Fixed operands.** Fixed operand `j` (0-based) must be saved if it is
   stack-resident and `r <= j - 2`. For each such operand emit, before the
   first write to any `S(k)`, a C local holding a copy of the value:

   ```c
   TValue ret_save_2; ret_save_2.tt_ = R(0)->tt_; ret_save_2.value_.gc = R(0)->value_.gc;
   ```

   and later write `S(j)` from the saved copy instead of calling `emit_move`
   on the register. Member-wise copy is used, as elsewhere in the generated
   code, rather than struct assignment. The upward-range path can allocate
   through `luaD_growstack` after these saves, and allocation can trigger
   emergency GC. During growth, the original values remain rooted in their
   unchanged Lua stack slots; the C locals are copies, not their sole roots.
   After growth, the result copies perform no allocation or GC. `luaF_close`
   runs before the save block. Operands that do not meet the condition are emitted exactly
   as today, so the common cases generate identical code.

2. **Trailing range starting at register `rr`.**
   - `rr >= n - 2`: results move down or stay in place. The existing
     ascending copy after the fixed writes is correct; no change.
   - `rr < n - 2`: the range has to move *up* by `d = n - 2 - rr` slots.
     Emit, after the saves from step 1 and before the fixed writes:
     - a stack check for the `d` extra slots, in the same form already used
       by `emit_op_call`:
       `if (stackoverflow(L, d)) { luaD_growstack(L, d); base = ci->u.l.base; }`
       and refresh `stackbase = ci->func` inside the growth branch, alongside
       `base`, because stack reallocation can invalidate both pointers;
     - a descending copy of the `L->top - R(rr)` range values to
       `S(n - 1)` onwards, last element first.

     The fixed writes then follow and only touch `S(0) .. S(n - 2)`, which is
     below the moved range. Because the moved range's upper bound is only
     known at run time, in this case save *every* stack-resident fixed
     operand in step 1, not just those with `r <= j - 2`.

   The stack check also closes a latent overflow: today
   `return 1, 2, …, k, g()` writes up to `d` slots above `L->top` without
   checking for space.

3. Everything after the copies (`wanted` nil-fill, `L->top`, `L->ci`) is
   unchanged.

Tests: add `tests/comptests/inputs/79_return_overlap.lua` and register it in
`tests/comptests/test.lua`. Each case asserts the exact returned values:

- locals in reversed and rotated order: `return c, b, a`, `return b, c, a`;
- parameters: `function f(a, b, c) return 0, 0, a, b, c end`;
- constants followed by a stack temp with no locals: `return "p", "q", gt.x`;
- typed temps followed by a stack temp:
  `local a: number, b: number = 7.5, 2.0 return a-b, a*b, a//b`;
- trailing range moving up: `return 1, 2, 3, 4, g()` with `g` returning
  zero, one and several values;
- trailing range moving up far enough to need the stack check (a long
  constant list before the call);
- trailing range moving down or in place (`return g()`, `return a, g()`) to
  confirm the unchanged path;
- callers that want fewer and more results than are returned
  (`local x = f()`, `local a, b, c, d, e, f2 = f()`).

The long-prefix test exercises the range-growth check but does not guarantee
that reallocation occurs: preceding tests may already have enlarged the
stack. Deterministic coverage of the reallocation branch remains desirable.

The fix also needs a run of the full `tests/run_tests.sh`, since every
compiled function return goes through this code.
This bug hides other results; the remaining findings were confirmed with the
return list wrapped in `table.pack(...)` or reduced to a single value.

### Bug-2 P1 — Integer `/` is compiled as C integer division; SIGFPE on zero

Location: `ravicomp/src/codegen.c`, `emit_bin_ii` (line 1708); `op_divii`
shares the `"/"` operator string with `op_divff` (lines 1743–1746).

The linearizer correctly types the result as float (`DIVii {Tint, Tint}
{Tflt}`), but the generated C is `raviX__f_0 = raviX__i_0 / raviX__i_1;` with
no cast, so the division truncates. Triggered whenever both operands are known
integers, including untyped locals initialised from integer literals and
elements of `integer[]`.

```lua
local a, b = 7, 3
return a / b
-- interpreter: 2.3333333333333   compiled: 2.0

local a: integer, b: integer = 1, 0
return a / b
-- interpreter: inf               compiled: process killed by SIGFPE (exit 136)
```

`math.mininteger / -1` with typed operands also dies with SIGFPE.

#### Follow-up investigation (2026-12-18, Linux Release build of `39014cf`)

Every form in which both operands of `/` are known to be integers is wrong,
each run in its own process:

| Form | Interpreter | Compiled |
|---|---|---|
| `a / b`, untyped locals `7, 3` | `2.3333333333333335` | `2.0` |
| `a / b`, `integer` locals `7, 3` | `2.3333333333333335` | `2.0` |
| `a / 2`, `7 / b` (`integer` and a constant) | `3.5` | `3.0` |
| `-7 / 2`, `7 / -2` | `-3.5` | `-3.0` |
| `x[1] / x[2]` on an `integer[]` | `3.5` | `3.0` |
| `i / 2` with the numeric `for` index `i` | `0.5 1.0 1.5` | `0.0 1.0 1.0` |
| result stored in a table field, an escaping local, a `number` local, or passed to `tostring` | `3.5` | `3.0` |
| `1 / 0`, `-1 / 0`, `0 / 0` (`integer` operands) | `inf`, `-inf`, `nan` | SIGFPE, process killed (exit 136) |
| `math.mininteger / -1` (`integer` operands) | `9.2233720368547758e+18` | SIGFPE, process killed |

Already correct: results that happen to be exact (`6 / 3` gives `2.0`, a
float); the mixed and float forms `number / integer`, `integer / number`,
`number / number` and untyped `7 / 2.0`, which go through `emit_bin_fi`,
`emit_bin_if` or the `DIVff` case and convert to `lua_Number` first; `//`;
and constant expressions such as `7 / 3`, which are folded at compile time.

Cause, in `emit_bin_ii` (`ravicomp/src/codegen.c`): `DIVii` and `DIVff`
share the operator string `"/"`, and the operands are emitted as they are.
For `DIVii` they are C `lua_Integer` variables or integer constants, so the C
expression is an integer division, truncated, and undefined for a zero
divisor and for `mininteger / -1` (on x86-64 both trap). The linearizer
already types the result as a float temp, so the truncated quotient is then
converted to a float:

```text
DIVii {Tint(0), Tint(1)} {Tflt(0)}
{ raviX__f_0 = raviX__i_0 / raviX__i_1; }
```

How the interpreter does it: `OP_DIV` (`src/lvm.c`) converts both operands
with `tonumber` to `lua_Number` and computes `luai_numdiv(L, nb, nc)`, a
floating-point division, so it is never an integer division and a zero
divisor gives `inf` or `nan` by IEEE rules.

A second, latent problem in the same function: when the target is a Lua stack
slot rather than a C temp, the setter is chosen by opcode and only the `ff`
opcodes get `setfltvalue`, so a `DIVii` result written straight to a stack slot
would be stored as an integer. The linearizer always gives `DIVii` a float
temp as its target today, so this does not occur, but the fix should cover it.

#### Fix

Status: implemented in `emit_bin_ii` with tests in
`tests/comptests/inputs/86_integer_division.lua`. The design
below was implemented as written.

Review question 2026-12-18: can `DIVii` ever need an integer result? No.
`/` and `//` stay separate throughout: the parser maps `/` to `BINOPR_DIV`
and `//` to `BINOPR_IDIV`; the typechecker gives `BINOPR_DIV` with two
integer operands the type `RAVI_TNUMFLT` (`typechecker.c`, explicitly,
unlike `+`, `-` and `*`); constant folding treats `BINOPR_DIV` as a float
operation; and the linearizer maps `BINOPR_IDIV` to `op_idiv`, which has no
typed variants. So `DIVii` is only ever produced from `/` and always has a
float target, as in Lua 5.3 / 5.4, where only `//` gives an integer.

Fix in the code generator only, in `emit_bin_ii`, doing what the interpreter
does:

1. For `op_divii`, emit each operand converted to `lua_Number` before
   dividing:

   ```c
   { raviX__f_0 = ((lua_Number)(raviX__i_0)) / ((lua_Number)(raviX__i_1)); }
   ```

   This is the same form `emit_bin_fi` and `emit_bin_if` already use for
   their integer operand. It applies equally to integer constants, since
   `emit_varname_or_constant` emits them as literals inside the cast.
2. Add `op_divii` to the opcodes that use `setfltvalue` when the target is a
   stack slot, so the result is always a float.

No change to the linearizer: `DIVii` with a float target is the right IR.
Converting each operand first, rather than casting the quotient, matches
`OP_DIV` exactly, including for integers above 2^53 where the conversion
rounds, and makes the division a floating-point one, which cannot trap.

Prototype check (applied locally, then reverted): all the forms above agree
with the interpreter, including `inf`, `-inf`, `nan` and
`math.mininteger / -1` with no SIGFPE, and `tests/comptests/test.lua` passes.

Tests: add `tests/comptests/inputs/86_integer_division.lua`, registered in
`tests/comptests/test.lua`, asserting exact values and `math.type` for:

- `/` with untyped integer locals, `integer` locals, an `integer` and a
  constant on each side, negative operands, `integer[]` elements and the
  numeric `for` index;
- the result stored in a table field, an escaping local and a `number`
  local, and passed as an argument;
- `1 / 0`, `-1 / 0`, `0 / 0` and `math.mininteger / -1` with `integer`
  operands (these must not crash);
- integers above 2^53, compared with the interpreter's result;
- controls: exact quotients are floats, `//` stays an integer, and the
  float and mixed forms are unchanged.

Validation done: the new test fails at `39014cf` and passes with the change,
interpreted, JIT-compiled, with gcc AOT and under the Debug/ASAN build;
tests 79 to 85 still pass; every probe form above agrees with the interpreter;
the full `tests/run_tests.sh` passes on Release.

### Bug-3 P1 — Typed array reads have no bounds check

Status: implemented in `ravicomp/src/codegen.c` with tests in
`tests/comptests/inputs/91_array_bounds.lua`. Line numbers below
refer to the code before the fix.

Location: `ravicomp/src/codegen.c`, `emit_op_arrayget_ikey` (line 2027).

The emitted code is `iptr[ukey]` with no comparison against `arr->len`. Reads
past the end return whatever is in memory; far indices fault. Stores are
checked correctly.

```lua
local a: integer[] = {1, 2, 3}
local i: integer = 4
return a[i]
-- interpreter: error "array out of bounds"   compiled: 0 (garbage)

local a: number[] = {1.0}
local i: integer = 2
return a[i]
-- interpreter: error                         compiled: 2.4703282292062e-322

local a: integer[] = {1, 2, 3}
local i: integer = -100000000
return a[i]
-- interpreter: error                         compiled: SIGSEGV (exit 139)
```

Also reproduces through a typed parameter
(`local function g(a: integer[], i: integer) return a[i] end`).

`emit_op_arrayget_ikey` is the only place that generates these reads. The
interpreter and the bytecode JIT both check. The bytecode JIT can omit the
check, but only when `ravi.compile` is given `omitArrayGetRangeCheck`.

#### Fix

In `ravicomp/src/codegen.c` only. `emit_op_arrayget_ikey` now compares the
key with the length before the read. The comparison is unsigned, so it also
catches negative keys:

```c
if (ukey >= (lua_Unsigned)(arr->len)) goto Lbounds_error;
```

`output_basic_block` emits the target just before `Lraise_error`, so that it
falls through to the existing `raviV_raise_error` call:

```c
Lbounds_error:
 raviX__error_code = Error_array_out_of_bounds;
Lraise_error:
```

The compiled message is "array index is out of bounds", the one
`raviV_raise_error` already has. The interpreter says "array out of bounds".

Setting the error code next to each read, as the other type checks do, was also
tried. It gives the same results but is slower with MIR (see below). In a function with no
typed array read the new label is unused, which gcc reports only with
`-Wall`.

#### Validation

Linux x86-64, on top of the Bug-24 fix. 91 probes were compared with the
interpreter for both array types: constant, variable, computed and cast keys;
keys 0, -1, `len+1`, and far out of range; empty arrays, parameters, upvalues,
slices, nested reads, loops, `pcall`, and stores. The difference in message text
is ignored.

| Build | Agree with the interpreter |
|---|---|
| Release, without the fix | 35 of 91 |
| Release, with the fix | 81 of 91 |
| Debug/ASAN, with the fix | 81 of 91 |

The other 10 are not caused by the missing check: 4 use the key
`9223372036854775807` (Bug-15), 5 are Bug-25, and 1 uses `defer`, which is not
supported.

`91_array_bounds.lua` covers keys inside and outside the bounds, constant,
computed and upvalue keys, empty arrays, slices, nested reads, a loop that runs
past the end, a failed assignment, and appending. The unfixed compiler fails it.
It passes in the interpreter, the bytecode JIT, the compiler at `-O0` to `-O3`
(Release and Debug/ASAN) and AOT.

All 24 runs in `run_tests.sh` pass on Linux Release with the fix and the new test.

#### Cost

Best of 5 in each process, 3 processes per build, on one core; the table gives
the fastest. Timings varied by up to about 50% between processes, so treat them
as approximate.

| | MIR, before | MIR, inline error | MIR, fixed | gcc AOT, before | gcc AOT, fixed |
|---|---|---|---|---|---|
| Matrix multiply, 600 x 600 | 211 ms | 411 ms | 387 ms | 206 ms | 268 ms |
| Sum of an `integer[]` | 212 ms | 420 ms | 308 ms | 93 ms | 113 ms |
| Sieve | 156 ms | 164 ms | 167 ms | 131 ms | 141 ms |

Loops that do little except read arrays are up to about twice as slow with MIR,
because MIR does not move the check out of the loop. They are still faster than
the bytecode JIT with its check (627, 527 and 193 ms).

An option to omit the check, like `omitArrayGetRangeCheck`, would be an
enhancement and is not part of this fix. Embedded C (`C__unsafe`) can already
read arrays without a check.

### Bug-4 P1 — String constants are emitted unescaped / corrupt the generated C

Location: `ravicomp/src/codegen.c`, `output_string_literal` (line 3374) and the
per-instruction `//` comment that echoes the IR text.

Three separate effects:

1. `"` and `\` are not escaped in the C string literal passed to
   `luaS_newlstr`. A backslash followed by a valid C escape silently changes
   the string; otherwise the C fails to compile.
2. A newline inside a string constant is copied verbatim into the `// <IR>`
   comment preceding each instruction, ending the comment early. Any string
   containing a newline therefore fails to compile.
3. Bytes ≥ 0x80 (for example `"\200\255"`) fail to compile.

```lua
local s = "a\\b" return s
-- interpreter: a\b            compiled: "a", backspace, NUL  (silent)

local s = "a\\nb" return s
-- interpreter: a\nb (4 chars) compiled: "a", newline, "b", NUL

print("hello\n")               -- compiled: fails to compile (unterminated char)
return "q\"x"                  -- compiled: fails to compile (unterminated string)
local s = "a\\" return s       -- compiled: fails to compile
return "\200\255"              -- compiled: fails to compile
```

Generated C for the quote case: `luaS_newlstr(L, "q"x", 3)`. Because the
content is not escaped, a Lua string literal can inject arbitrary C into the
generated module.

Tab, `\r`, embedded NUL, `'` and `*/` were handled correctly.

#### Follow-up investigation (2026-11-27, Linux Release build of `88134b5`)

Every byte value was tried as a one-byte string constant and embedded between
other characters (`"\N"` and `"x\Ny"` for N = 0..255), comparing the result
with `string.char(N)`. Four bytes fail, all to compile: 10 (`\n`), 34 (`"`),
92 (`\`) and 255. Backslash also produces silent wrong values when it is
followed by a character that forms a valid C escape (`"a\\b"`, `"a\\nb"`).

Sequences of otherwise harmless characters also fail:

| Lua string | Result |
|---|---|
| `"??="`, `"??("`, `"??)"`, `"??'"`, `"??<"`, `"??>"`, `"??!"`, `"??-"` | wrong value (compiles) |
| `"??/"` | fails to compile |
| `"\r\n"` | fails to compile |

Causes, each confirmed in the source:

1. `output_string_literal` (`ravicomp/src/codegen.c`) escapes control
   characters but not `"`, `\` or `?`, and reads bytes through a plain `char`.
   On platforms where `char` is signed, bytes 0x80..0xFF become negative and
   are passed to `iscntrl`, which is undefined for negative values other than
   `EOF`; in practice they are copied through raw.
2. The MIR C front end always applies trigraph replacement
   (`remove_trigraphs` in `mir/c2mir/c2mir.c`), so `??=` becomes `#` and so on,
   and `??/` becomes a backslash. gcc, the AOT compiler used here, does not
   replace trigraphs in its default GNU mode, so this part is JIT-only.
3. The MIR C front end reads in-memory source with
   `return *cs->curr++;` through a `const char *` (`str_getc` in
   `mir/c2mir/c2mir.c`). A raw 0xFF byte is read as -1, which is `EOF`, and
   input ends there ("no end of line at file end"). Other bytes 0x80..0xFE
   survive. `mir/` is third-party code and is not changed; the generated C
   must simply never contain a raw byte >= 0x80.
4. Each instruction is preceded by a `// <IR text>` comment
   (`raviX_buffer_add_fstring(&fn->body, "// %s\n", ...)` in `codegen.c`).
   The IR printer `raviX_output_pseudo` (`ravicomp/src/linearizer.c`) prints a
   string constant as `'%s'` with no escaping, so a newline in the constant
   ends the comment and the rest of the constant becomes C source. This is
   why `"\r\n"` and any string containing a newline fail, even though
   `output_string_literal` itself escapes `\n`. The `'%s'` also truncates at
   an embedded NUL.
5. With `--dump-ir` the same IR text is placed inside an `#if 0` block. A
   constant containing `'`, `"` or a newline leaves an unterminated character
   literal there, and compilation fails: `return "it's"` compiles normally but
   fails with `--dump-ir`.

Also affected: embedded C (`C__unsafe`). The C code is itself stored as a
string constant and emitted through `output_string_literal`, so embedded C
that contains a string literal does not compile:

```lua
local n: integer = 0
C__unsafe(n) [[
    const char *s = "x";
    n = s[0];
]]
-- compiled: fails to compile
```

Note on the injection remark above: per `AGENTS.md`, loading compiled chunks
is accepted as unsafe, so the motivation for this fix is correctness. Correct
escaping does remove that side effect.

#### Fix

Status: implemented with tests in
`tests/comptests/inputs/83_string_constants.lua`.

Decision 2026-11-27: trigraphs are not handled. `?` is not escaped, so the
trigraph rows in the table above (`"??="` and the others giving wrong values,
`"??/"` failing to compile) remain as they are under the MIR JIT; gcc AOT is
unaffected. The test does not cover them. Otherwise the design below was
implemented as written, minus the `?` escape. The routine is
`raviX_buffer_add_escaped_string` in `membuf.c`.

One escaping routine, used for both the C string literal and the IR text.

1. Add to `ravicomp/src/membuf.c` / `membuf.h`:

   ```c
   /* Appends the bytes as the body of a C string or character literal:
    * the result contains only printable ASCII and is safe for any C compiler,
    * including ones that treat byte 0xFF as end of input. */
   void raviX_buffer_add_escaped_string(TextBuffer *mb, const char *s, size_t len);
   ```

   Rules, applied per byte read as `unsigned char`:

   | Byte | Output |
   |---|---|
   | `"`, `'`, `\` | `\"`, `\'`, `\\` |
   | `\n`, `\r`, `\t`, `\f` | the same two-character escapes as today |
   | other 0x20..0x7E | the byte itself |
   | everything else (0x00..0x1F, 0x7F, 0x80..0xFF) | three-digit octal, `\ooo` |

   (`?` is not escaped; see the decision above.) Octal escapes always use
   three digits, so a following digit cannot extend them (this is what makes
   `"\0" .. "1"` work today, and it is kept). `\'` is not needed inside a C
   string literal but is valid there, and it is needed for item 3. All the
   escapes used are standard C and are accepted by the MIR C front end
   (escape handling in `c2mir.c` includes `\?`, `\'`, `\"`, `\\`).

2. `ravicomp/src/codegen.c`: `output_string_literal` calls the new routine
   (or its one call site does so directly). This fixes the string constants
   registered in each `Proto`.

3. `ravicomp/src/linearizer.c`, `raviX_output_pseudo`: print a string
   constant as `'` + escaped bytes (using `constant->s->len`, not `%s`) +
   `'`. This one change fixes the `//` instruction comments and the
   `--dump-ir` block, stops the NUL truncation, and makes IR dumps and error
   messages that print pseudos unambiguous. After escaping, the IR text
   contains only printable ASCII, no `??` sequence, and no backslash that is
   not the start of a complete escape, so it can no longer end a `//` comment
   early or continue it onto the next line.

No change to the lexer, the linearizer's handling of strings, or `mir/`.

Tests: add `tests/comptests/inputs/83_string_constants.lua`, registered in
`tests/comptests/test.lua`, asserting exact values for:

- every byte value 0..255, alone and between other characters, built with
  decimal escapes in the source and compared with `string.char`;
- `"a\\b"`, `"a\\nb"`, `"a\\"`, `"q\"x"`, `"it's"`, `"a\nb"`, `"\r\n"`,
  `"\200\255"`, and a long-bracket string spanning several lines;
- an embedded NUL, checking both content and `#`;
- string constants used as table keys and field names
  (`t["k\"ey"]`, `t["a\nb"]`), in concatenation, and as call arguments;
- `compiler.load(src, '--dump-ir')` succeeding for a chunk with `'`, `"`,
  `\` and a newline in a constant;
- embedded C containing a string literal (the reproducer above).

Validation done: all 256 byte values round-trip alone, embedded and
repeated; the generated C for a chunk with only plain ASCII strings is
byte-for-byte identical before and after the change; the new test fails
without the change and passes with it, JIT-compiled and with gcc AOT. Under
the Debug/ASAN build the embedded-C part of the test stops at Bug-13 (as the
existing embedded-C tests do), and the rest of the test passes.

### Bug-5 P1 — Float assigned to an `integer` local is bit-reinterpreted

Location: `ravicomp/src/codegen.c`, `emit_op_totype`, `op_toint` case
(line 2160).

When a value of unknown type that is a float with an integral value is
assigned to an existing `integer` local, the double's bit pattern is stored as
the integer.

```lua
local x: integer = 1
local function f() return 2.0 end
x = f()
return x
-- interpreter: 2     compiled: 4611686018427387904  (0x4000000000000000)

local x: integer = 1
local t = {2.0}
x = t[1]
return x
-- interpreter: 2     compiled: 4611686018427387904
```

Non-integral floats (`2.5`) and strings correctly raise an error, and the
initialising form `local x: integer = f()` behaved correctly in the cases
tried, so the type check runs but the conversion does not.

#### Follow-up investigation (2026-12-24, Linux Release build of `b5a11ee8`)

Cause: `TOINT` checks the value but does not convert it. The IR for the second
reproducer is:

```text
GETik {local(t, 0), 1 Kint(0)} {T(0)}
TOINT {T(0)}
MOVi {T(0)} {Tint(0)}
RET {Tint(0)} {L1}
```

and the C generated for `TOINT` and `MOVi`:

```c
{
 TValue *ra = R(1);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {      /* 2.0 is accepted, i is 2 */
  raviX__error_code = 0;
  goto Lraise_error;
 }
}                                 /* i is discarded, R(1) is still 2.0 */
{
TValue *reg = R(1);
raviX__i_0 = ivalue(reg);         /* reads the bits of the double */
}
```

`tointegerns` succeeds for a float with an integral value, and
`linearize_store_var` then treats the value as an integer ("Because of the type
assertion!") and emits `MOVi`. In the interpreter `OP_RAVI_TOINT` (`src/lvm.c`)
does `if (tointegerns(ra, &j)) { setivalue(ra, j); }`. `emit_op_toflt`, the
`number` equivalent, does write the converted value back, which is why
`number` locals are not affected.

Every use of `TOINT` is affected, so the bug is wider than first described:

| Form | Interpreter | Compiled |
|---|---|---|
| `x = f()`, `x = t[1]`, `x = y` | `2` | `4611686018427387904` |
| `local x: integer = f()` / `= t[1]` / `= y` / `= G` | `2` | `4611686018427387904` |
| `x, y = f()` with two results `2.0, 3.0` | `2 3` | both are bit patterns |
| `@integer(f())`, `@integer(t[1])`, `@integer(y)` | `2` | `4611686018427387904` |
| `a[x]` on an `integer[]` after `x = t[1]` | `20` | `0` (out-of-bounds read) |
| local captured by a closure, then stored in a table | integer | float |
| `integer` parameter or upvalue (Bug-6) | integer | float, or a bit pattern |
| `for i = 1, n` with an `integer` parameter `n` given `3.0` | 3 iterations | runs for the bit pattern, effectively never ends |

The initialising form is wrong too, contrary to the original description.

Bug-6 (#279) has the same cause: parameters are checked by
`linearize_function_args` and values stored into upvalues by
`linearize_store_var`, both through `TOINT`.

#### Fix

Status: implemented in `emit_op_totype` and `linearize_unary_operator` with
tests in `tests/comptests/inputs/87_integer_conversion.lua`.

1. `emit_op_totype` in `codegen.c`: for `op_toint`, write the converted value
   back after the check, as `OP_RAVI_TOINT` and `emit_op_toflt` do:

   ```c
    setivalue(ra, i);
   ```

2. `linearize_unary_operator` in `linearizer.c`: when the operand of an
   `op_toint` or `op_toflt` cast is an upvalue, copy it to a `RAVI_TANY` temp
   first and convert the temp.

The second part is needed because `TOINT` converts its target in place, and for
a cast the target can be the variable itself. With the first part alone,
`@integer(y)` on an upvalue `y` would change `y`; the interpreter loads the
upvalue into a register and leaves `y` alone. `@number(y)` already has this
problem, and corrupts a typed upvalue:

```lua
local d: integer = 2
local function f() return @number(d) end
return f(), d
-- interpreter: 2.0  2      compiled: 2.0  4611686018427387904
```

Locals need no copy: the interpreter also converts a local in place, so after
`@integer(y)` on a local `y` holding `2.0`, `y` is the integer `2` in both. In
assignments the value is always in a temp, so its source is not changed.

One difference remains and is not a wrong value: after `x = y`, with `x` an
`integer` local and `y` an untyped local holding `2.0`, the interpreter has
also converted `y` to `2`, while compiled code leaves it as `2.0`.

Tests: `tests/comptests/inputs/87_integer_conversion.lua`, registered in
`tests/comptests/test.lua`, checks value and `math.type` for the forms in the
table, the Bug-6 forms, upvalues being unchanged by `@integer` and `@number`,
the range limits (`-0.0`, `2.0^53`, `-(2.0^63)`), and errors for `2.5`, `2.0^63`,
infinity, NaN, strings and nil.

Validation done: the new test fails at `b5a11ee8` and passes with the change,
interpreted, JIT-compiled at `-O0` to `-O3`, with gcc AOT and under the
Debug/ASAN build; the full `tests/run_tests.sh` passes on Release. Under
Debug/ASAN, tests 79 to 86 also pass except 83, which stops on Bug-13. The new
test does not pass under the bytecode JIT (`ravi.auto(true,1)`), because
`emit_op_movei` in `src/ravi_jitshared.c` rejects integral floats; that is a
separate problem, documented as Bug-1 in `BYTECODE_JIT_ISSUES.md`.

### Bug-6 P2 — `integer` parameters and upvalues are not converted from float

Location: same cause as Bug-5, see the follow-up investigation there. The
Bug-5 fix covers this bug and its tests include the forms below.

Same family as Bug-5, but the value is left as a float instead of being
converted.

```lua
local function f(a: integer) return a end
return f(3.0)
-- interpreter: 3 (integer)    compiled: 3.0 (float)

local x: integer = 1
local function set(v) x = v end
set(2.0)
return x, math.type(x)
-- interpreter: 2 integer      compiled: 2.0 float
```

Code that then relies on the declared type (integer arithmetic, array
indexing) operates on a mistyped value.

Update 2026-11-27 (Linux Release build of `88134b5`, before the fix): both
reproducers above now return the correct value. This is incidental: since the
Bug-19 fix, a symbol in a return list or call argument is copied into a temp
of its declared type (`copy_to_temp_if_necessary` uses `get_type()`), and that
typed copy converts the float. Paths that read the parameter or upvalue
directly still see the float, and one of them now yields a bit pattern rather
than a float:

```lua
local function f(a: integer) local t = {a} return math.type(t[1]) end
return f(3.0)
-- interpreter: integer      compiled: float

local function f(a: integer) return a .. "" end
return f(3.0)
-- interpreter: "3"          compiled: "4613937818241073152"

local x: integer = 1
local function set(v) x = v end
set(2.0)
local t = {x}
return math.type(t[1])
-- interpreter: integer      compiled: float
```

The concatenation case is a silent wrong value of the Bug-5 kind; the
priority of this bug may need revisiting.

### Bug-7 P2 — `(f())` is not adjusted to one value when `f` returns nothing

Location: not localised; the IR is `CALL {T(0)} {T(0), -1 Kint(0)}`, i.e. the
parenthesised call still requests multiple results.

With zero results nothing is written to the target register, which still holds
the function being called.

```lua
local function f() end
return (f())                 -- interpreter: nil     compiled: function
return tostring((f()))       -- interpreter: "nil"   compiled: "function: 0x…"
local t = {(f())} return #t  -- interpreter: 0       compiled: 1
```

`local x = (f())` and `f() == nil` are correct.

#### Follow-up investigation (2026-11-27, Linux Release build of `3e0be96`)

Location: `ravicomp/src/parser.c`, `has_function_call`.

Every failing form is a parenthesised call that returns no values; the
parenthesised expression then evaluates to the function that was called
instead of `nil`. Confirmed:

| Form | Interpreter | Compiled |
|---|---|---|
| `return (z())` | `nil` | the function `z` |
| `return ((z()))` | `nil` | the function |
| `return (o:m())` | `nil` | the function |
| `return (s"a")` | `nil` | the function |
| `tostring((z()))`, `type((z()))` | `"nil"`, `"nil"` | `"function: 0x…"`, `"function"` |
| `{(z())}` | `#t == 0` | `#t == 1`, `t[1]` is the function |
| `{1, (z())}` | `#t == 1` | `#t == 2` |

(`z` returns nothing; `o.m` and `s` are functions that return nothing.)

These already agree with the interpreter: a parenthesised call that returns
one or more values in the same positions (`return (two())`, `{(two())}`,
`f(1, (two()))`), `local a = (z())`, `local a, b = (two())`,
`a, b = (two())`, `(z()) == nil`, and `(g())[1]`.

Cause. The parser marks a parenthesised expression with
`truncate_results = 1`. When a call is the last expression of a return list,
argument list or table constructor, `set_multireturn` asks for all its results
by setting the call's `num_results` to -1. It finds the call with
`has_function_call`, which looks through a suffixed expression to its primary
expression and so also through the parentheses. The parenthesised call is
therefore compiled as a multi-result call:

```text
CALL {T(0)} {T(0), -1 Kint(0)}
RET  {T(0)} {L1}
```

The linearizer then honours `truncate_results` by treating the call's result
range as a single temp (`convert_range_to_temp` in `linearize_expression`).
That takes the first result when there is one, but when the callee returns
nothing no value is written, and the register still holds the function that
was called. With `num_results` 1 the call protocol pads a missing result
with `nil`.

#### Fix

Status: implemented in `ravicomp/src/parser.h` / `parser.c` with tests in
`tests/comptests/inputs/85_paren_call.lua`. The design
below was implemented as written.

Decision 2026-11-27: model Lua's open / closed call state in the parser.
Two earlier versions were implemented and withdrawn before commit:

- making `has_function_call` return `NULL` for a parenthesised expression,
  withdrawn because that function should report a call when there is one;
- changing the emitted `CALL` to one result at the point in the linearizer
  where the result range is truncated, withdrawn in favour of deciding the
  result count in the parser, where the other result counts are decided.

How the interpreter does it. In the Lua parser a call is emitted asking for
one result (`OP_CALL` with `C = 2`, `funcargs` in `src/lparser.c`), and the
expression kind is `VCALL`: an open call whose result count can still be
changed. Return lists, call arguments and table constructors widen it to all
results only if it is still open (`hasmultret(e.k)` before `luaK_setmultret`);
`local` and assignment statements use the same check before setting a fixed
count (`localvar_adjust_assign`). A parenthesised expression is discharged in
`primaryexp` (`luaK_dischargevars` → `luaK_setoneret` in `src/lcode.c`),
which leaves the call asking for one result and changes the expression kind
to `VNONRELOC`, so it is no longer open. The call protocol pads a missing
result with `nil`.

The compiler has no such state: `has_function_call` finds the call through
the parentheses, and `set_multireturn` widens it. The parentheses are applied
later by the linearizer (`truncate_results`), after the call has already been
set up to return all results.

Changes, all in `ravicomp/src/parser.h` and `ravicomp/src/parser.c`:

1. `FunctionCallExpression` gets a 1-bit field `open_call`: the number of
   results may still be changed by the context, like Lua's `VCALL`.
2. `parse_function_call` sets `open_call = 1`, next to the existing
   `num_results = 1`.
3. `parse_primary_expression`, for `'(' expr ')'`: after parsing `expr`,
   `has_function_call(expr)`; if that finds a call, clear its `open_call`.
   `num_results` stays 1. This is the counterpart of `luaK_setoneret`.
4. `set_multireturn` sets `num_results = -1` only if the call is open, and
   `limit_function_call_results` changes `num_results` only if the call is
   open. These are the counterparts of the `hasmultret` checks.
5. `fix_numresults` (generic `for`) also checks `open_call`, for
   consistency. A parenthesised call does not reach it today, so this does
   not change behaviour.

Unchanged: `has_function_call`; the `truncate_results` flag and its handling
in `linearize_expression`, which remain the general mechanism for conditions,
the typechecker's integer cast and, if added later, `(...)` (the other case
Lua's `luaK_setoneret` handles); the iterator call built by `ast_lower.c`
for generic `for`, which has a fixed count and is allocated with
`open_call` clear.

Forms and how they come out:

| Form | Result |
|---|---|
| `(f())`, `((f()))`, `(o:m())`, `(s"a")`, `(f()).x` | call closed, one result, `nil` if none |
| `(f)()`, `(o).m()`, `(o):m()` | nothing closed: the parentheses contain no call; the outer call stays open |
| `(f())()` | inner call closed; outer call open |
| `local a, b = (f())`, `a, b = (f())` | call closed, one result; `b` is `nil` |

IR for `return (z())` with the change:

```text
CALL {T(0)} {T(0), 1 Kint(0)}
RET  {T(0)} {L1}
```

Prototype check (applied locally, then reverted): all 22 parenthesised-call
forms agree with the interpreter apart from the unrelated error message
wording noted above; so do the 15 forms that must keep all results, 12
further mixed forms (parenthesised and unparenthesised calls in the same
list, `local` / assignment of three values from a parenthesised call,
method iterators in generic `for`), and the `and` / `or` forms from Bug-11.
`tests/comptests/inputs/85_paren_call.lua` and `tests/comptests/test.lua`
pass. The probes also turned up a separate, pre-existing generic `for`
problem, recorded as Bug-22.

Tests: add `tests/comptests/inputs/85_paren_call.lua`, registered in
`tests/comptests/test.lua`, asserting exact values and value counts
(`table.pack(...).n`) for:

- `(f())` where `f` returns none, one and several values, in a return list
  (alone and after other values), as a call argument (alone and last), and
  in a table constructor (alone and last);
- nested parentheses, method calls, and string / table call sugar;
- `local` and multiple assignment from a parenthesised call;
- the parenthesised value used in `==`, `tostring` and `type`;
- controls: an unparenthesised last call still returns all its values in
  each of those positions.

Validation done: all probe forms above agree with the interpreter on a
Release build and on the Debug/ASAN build, apart from the unrelated error
message wording and Bug-22. The new test fails at `3e0be96` and passes with
the change, interpreted, JIT-compiled, with gcc AOT and under the Debug/ASAN
build; tests 79 to 84 still pass; the full `tests/run_tests.sh` passes on
Release.

### Bug-8 P2 — Multiple assignment evaluates target subexpressions too late

Location: `ravicomp/src/linearizer.c`, `linearize_expression_statement`.

Status: implemented in `ravicomp/src/linearizer.c` and `parser.c` with tests in
`tests/comptests/inputs/96_multiple_assignment.lua`. The description below refers to the
code before the fix.

The Lua manual requires all expressions, including table and key expressions
on the left, to be evaluated before any assignment is performed.

```lua
local t = {}
local i = 1
i, t[i] = i + 1, 20
return t
-- interpreter: t[1] == 20     compiled: t[2] == 20
```

#### Follow-up investigation (2026-12-25, Linux Release build of `cb762b20`)

Cause: for a target `t[i]`, the table and key are kept as references to the variables
`t` and `i`. They are read by the store, which runs after the assignments to its left.
Only a table or key that is itself an indexed value is loaded early.

The table is affected as well as the key, with locals, parameters and upvalues, typed
or not, and with `_ENV`:

| Example | Interpreter | Compiled |
|---|---|---|
| `t, t.x = {9}, 5` | `x` set in the old table | set in the new table |
| `k, t[k] = "b", 9` with `k == "a"` | `t.a` | `t.b` |
| `i, a[i] = i + 1, 20` on an `integer[]` | `a[1]` | `a[2]` |
| `p, l, l[2] = l, l[2], p` (list reversal) | works | "attempt to index a nil value" |
| `_ENV, x = e2, 5` | `x` set in the old environment | set in `e2` |

`t[i], i = 20, i + 1` works, because assignments are performed from left to right.

A single assignment can differ too. In `t[i] = f()`, where `i` is an upvalue that `f`
changes, the interpreter uses the old `i` and the compiled code the new one.

#### Fix

1. In `linearize_expression_statement`, once a target has been evaluated, copy its table
   and key to temps if they are variables that are modified somewhere (the existing
   `modified` flag). Variables that never change are not copied. A new function
   `capture_target_operand` does this. It also handles `integer` and `number` locals,
   which live in C variables and which `copy_to_temp_if_necessary` does not copy.
2. With a single target only an upvalue key is copied, as in the interpreter.
3. When `_ENV` has been copied, the store becomes an ordinary table store.
4. In `ravicomp/src/parser.c`, `set_local_modified_flag` also sets the flag for the
   chunk's own `_ENV`, so that assigning to it is noticed.

#### Validation

Linux x86-64. 111 probes were compared with the interpreter.

| Build | Agree with the interpreter |
|---|---|
| Release, without the fix | 42 of 111 |
| Release, with the fix, `-O0` to `-O3` | 97 of 111 |
| Debug/ASAN, with the fix | 97 of 111 |

The other 14:

- 4 are Bug-28 and 1 is Bug-29.
- 2 index an `integer[]` with an untyped variable, which the compiler rejects.
- 2 assign a value of the wrong type, which the interpreter rejects at run time. The
  compiler rejects one at compile time and does not check the other, a `boolean`.
- 3 depend on the order of the stores (`t[1], t[1] = 1, 2`). The interpreter works from
  right to left and the compiler from left to right. Lua leaves this undefined.
- 2 agreed before the fix and now differ: `t[i], x = f(), 1` and `t[i], t[f()] = 1, 2`,
  where `f` changes the local `i`. The interpreter uses the new `i` and the fix uses the
  old one. Lua does not define the order of evaluation here. Copying only the variables
  assigned by the statement would keep these two, but then a `__newindex` metamethod
  run by one store could change the key of a later store.

An AOT check is correct. Cost, best of 5 at `-O2`: a loop swapping `t[i], t[j]` with
untyped variables takes about 15% longer (0.20 s to 0.23 s). Swaps on an `integer[]` with
typed indexes are unchanged, and a single store with an upvalue key takes about 5% longer.

`96_multiple_assignment.lua` covers the forms above, with stores through locals,
parameters, upvalues, typed arrays and `_ENV`, and a `__newindex` metamethod. The unfixed
compiler fails it. It passes in the interpreter, the bytecode JIT, the compiler at `-O0`
to `-O3` (Release and Debug/ASAN) and AOT.

All 26 runs in `run_tests.sh` pass on Linux Release with the fix and the new test.

### Bug-9 P2 — Numeric `for` loop overflows at `math.maxinteger` and never ends

Status: investigated 2026-12-25; the compiled code behaves like the interpreter, so this
is not a compiler bug. The interpreter results first recorded here were wrong. See the
follow-up below.

Location: linearizer `for` loop lowering (`ravicomp/src/linearizer.c`, near
line 2600). The IR pre-decrements the index, then on each iteration does
`ADDii idx, step` followed by `LTii limit, idx`.

When the limit is `math.maxinteger` the increment overflows (signed overflow,
undefined behaviour in C) and the exit test never succeeds. Lua 5.4 avoids
this by precomputing the iteration count; Lua 5.3, on which Ravi is based, does not.

```lua
local n = 0
for i = math.maxinteger - 2, math.maxinteger do n = n + 1 end
return n
-- does not terminate, interpreted or compiled
```

Variants of the same loop with a `break` or `return` in the body terminated
with the correct count, which is consistent with the overflow being undefined
behaviour rather than a deterministic wrap. The symmetric case toward
`math.mininteger` with a negative step does not terminate either (checked
2026-12-25 at `cb762b20`):

```lua
local n = 0
for i = math.mininteger + 2, math.mininteger, -1 do n = n + 1 end
return n
-- does not terminate, interpreted or compiled
```

#### Follow-up investigation (2026-12-25, Linux Release build of `1ad533ad`)

Neither loop above terminates in the interpreter or the bytecode JIT either. `OP_FORLOOP`
and `OP_RAVI_FORLOOP_I1` (`src/lvm.c`) add the step first and then compare with the limit,
as Lua 5.3 does, so the index wraps around and stays within the limit. The same happens
with a larger step that passes the limit, for example
`for i = math.maxinteger - 5, math.maxinteger, 2`. A limit of `math.maxinteger - 1`
works.

110 loops were compared: bounds at and near both limits, positive, negative and
run-time steps, and loops that cannot end, stopped by a `break` after 50 iterations.

| Build | Result |
|---|---|
| MIR JIT | the same as the interpreter, except 2 that do not compile (Bug-30, and a string bound, Lim-2) |
| gcc AOT, `-O2` | the same, except an endless loop with an empty body, which gcc removes |
| gcc AOT, `-O2 -fwrapv` | the same |

Making these loops end, as in Lua 5.4, would be an enhancement. It would have to be done in
the interpreter, the bytecode JIT and the compiler together, or they would disagree.

### Bug-10 P2 — Constant-folded infinity and NaN are emitted as identifiers

Location: float constant formatting in `ravicomp/src/codegen.c`; folding in
`ravicomp/src/ast_simplify.c`.

When constant folding yields ±inf or NaN, the generated C contains the bare
tokens `Infinity` or `NaN`, and compilation fails.

```lua
return 1/0          -- undeclared identifier Infinity
return 0/0          -- undeclared identifier NaN
return 2^1024       -- undeclared identifier Infinity
return 1e308 * 10   -- undeclared identifier Infinity
local x = -(1/0)    -- undeclared identifier Infinity
```

`math.huge` and non-constant expressions (`local a = 1.0 return a / 0.0`) work.

Fixed by the change for Bug-25, which defines the two names in the generated
header. All the examples above are now correct, and are tested in
`tests/comptests/inputs/92_float_constants.lua`.

### Bug-11 P2 — `and` / `or` with a call operand fails to compile

Location: `ravicomp/src/codegen.c`, `emit_move` (lines 1286, 1292), reached
with a range pseudo `T(n..)` as the source.

```lua
local function t() return true end
local x = t() and t()   -- emit_move: Unexpected src pseudo: T(1..)
local y = t() or t()    -- emit_move: Unexpected src pseudo: T(1..)
while lt(i, 5) and (lt(i, 3) or lt(0, 1)) do … end   -- same error
```

The existing `74_luajit_andor.lua` / `77_luajit_andor_mult.lua` tests cover
`and`/`or` over variables and constants, not calls.

#### Follow-up investigation (2026-11-27, Linux Release build of `c996c24`)

Any `and` or `or` with a function call (including a method call) as either
operand fails to compile, whatever the context. Confirmed in 27 forms:
`t() and t()`, `f() or t()`, a call with a constant on either side,
`nil or t()`, `a and b or c` and nested parentheses with calls, `o:m() and …`,
and the expression used as the last value of a return list, call arguments or
table constructor, in arithmetic, concatenation and comparisons, as an
`if` / `while` / `repeat` condition, under `not`, as a table index, as an
assigned field value, and as the initialiser of a typed `integer` local.

Other single-value uses of a call already work: `-f()`, `not f()`, `#f()`,
`(f())`, `f()[1]`, `if f() then`, and calls as binary operator operands.

Cause: `linearize_bool` (`ravicomp/src/linearizer.c`) moves each operand into
the result temp with `instruct_move`. A call operand is linearized to a
`PSEUDO_RANGE` (`T(n..)`), and the range is passed to the move as is:

```text
CALL {T(1)} {T(1..), 1 Kint(0)}
MOV  {T(1..)} {T(0)}
CBR  {T(0)} {L2, L3}
```

The call itself is already limited to one result (`1 Kint(0)`), because the
parser adjusts calls inside `and` / `or` to a single value, so only the move's
operand is wrong. `emit_move` (`ravicomp/src/codegen.c`) does not accept a
range as its source and reports "Unexpected src pseudo". The other contexts
that take a single value from a call (call arguments that are not last,
non-last return values, assignment right-hand sides) all first call
`convert_range_to_temp`, which turns the range into an ordinary temp at the
same register; `linearize_bool` does not.

#### Fix

Status: implemented in `linearize_bool` with tests in
`tests/comptests/inputs/84_andor_calls.lua`. The design
follows and was implemented as written.

Fix in the linearizer only. In `linearize_bool`, after each of
`operand1` and `operand2` is linearized, convert it if it is a range:

```c
Pseudo *operand1 = linearize_expression(proc, e1);
if (operand1->type == PSEUDO_RANGE)
	convert_range_to_temp(operand1);   /* and / or take only the first value */
instruct_move(proc, op_mov, result, operand1, node->line_number);
```

and the same for `operand2`. The IR becomes:

```text
CALL {T(1)} {T(1), 1 Kint(0)}
MOV  {T(1)} {T(0)}
CBR  {T(0)} {L2, L3}
```

This follows the existing pattern used elsewhere for single-value contexts.
No register changes: the result temp is allocated before the operand, so the
call's temp is still at the top of the stack when the call is made, and it is
released by the existing `free_temp_pseudo` after the move.

Why not in `emit_move`: allowing a range source there would also accept
ranges silently in any future caller that forgets to adjust a multi-value
result. Converting in the linearizer keeps the IR explicit.

Prototype check (applied locally, then reverted): all 27 failing forms and 6
controls agree with the interpreter on a Release build and on the
Debug/ASAN build, including short-circuit behaviour (the skipped operand's
call does not run), `nil` versus `false` results, and truncation of multiple
return values to one. `tests/comptests/test.lua` passes.

Tests: add `tests/comptests/inputs/84_andor_calls.lua`, registered in
`tests/comptests/test.lua`, asserting exact values, and side effect counts
for short circuiting, for:

- `and` / `or` with a call on the left, on the right, and on both sides;
- calls returning several values, checking only the first is used;
- results that are `nil`, `false` and non-boolean values;
- `a and b or c` chains and nested parentheses with calls;
- method calls as operands;
- the expression as the last value in a return list, call arguments and a
  table constructor (must still be one value);
- use in arithmetic, concatenation, comparison, table index, field
  assignment, and a typed `integer` local;
- `if`, `while` and `repeat … until` conditions, and under `not`.

Validation done: the new test fails to compile without the change and
passes with it, interpreted, JIT-compiled, with gcc AOT and under the
Debug/ASAN build; tests 79 to 83 still pass; all 33 probe forms agree with
the interpreter; the full `tests/run_tests.sh` passes on Release.

### Bug-12 P2 — Negative constant shift count emits invalid C

Status: fixed. The description refers to the code before the fix.

Location: `ravicomp/src/codegen.c` lines 1786–1791. `op_shrii` is emitted as
`luaV_shiftl(x, -<operand>)`; with a negative constant operand this produces
`--4`.

```lua
local a: integer = 1
return a >> -4
-- generated: raviX__i_1 = luaV_shiftl(raviX__i_0, --4);
-- "lvalue required as left operand of assignment"; fails to compile
```

`a << -4`, and shifts by ±63 / ±64 or by a variable count, are correct.

The entry is about `emit_bitop_ii`, whose lines have moved since. Other operand kinds are not affected: for a variable the text is `-x`.

**Fix.** `emit_bitop_ii`: for `op_shrii`, put the count in parentheses: `luaV_shiftl(x, -(-4LL))`. The code for `op_shlii` does not change.

**Results.** `x >> n` and `x << n` match the interpreter for five values of `x` and constant counts from `math.mininteger` to `math.maxinteger`. In
`test_codegen.lua` one line of `expected/26_bits.c` changes, from `-1LL` to `-(1LL)`.

**Tests.** `tests/comptests/inputs/115_constant_shift_count.lua` passes on Windows (Release) and Linux (Release and Debug/ASAN), and fails without the fix. The full `tests/run_tests.sh` passes on
Windows and Linux in Release, and `tests/comptests/test.lua` on Linux in Debug/ASAN with no ASAN reports.

### Bug-13 P2 — Out-of-bounds read in chibicc `C_equal` (ASAN)

Location: `ravicomp/src/chibicc/chibicc_tokenize.c:139`.

```c
bool C_equal(C_Token *tok, char *op) {
  return memcmp(tok->loc, op, tok->len) == 0 && op[tok->len] == '\0';
}
```

`memcmp` reads `tok->len` bytes from `op` even when `op` is a shorter string
literal. ASAN reports a global-buffer-overflow (read of size 7) via
`C_consume` ← `parse_typedef` (`chibicc_parse.c:3148`) ← `analyze_C_code`
(`codegen.c:2818`) ← `emit_op_C__unsafe`.

Reproduce: run `tests/comptests/test.lua` with a Debug/ASAN build; it aborts
at the first embedded-C test (`54_embed_C.lua`). As a consequence the compiler
test suite could not complete under ASAN.

Fixed. The fix is described under CC-1 in `CHIBICC_ISSUES.md`.

### Bug-14 P1 — Local `_ENV` uses the wrong register; string key on a typed array uses the wrong instruction

Originally recorded as P2, "Assertion failures in the linearizer in Debug
builds", with the note that Release builds produce the correct result. The
follow-up on 2026-12-24 at `e8cc6341` showed that this is only true of the
original examples. The assertions report two real defects, and in Release
builds these cause silent wrong results and a crash.

Status: implemented in `ravicomp/src/linearizer.c` with tests in
`tests/comptests/inputs/89_local_env.lua`. Line numbers below
refer to `e8cc6341`, before the fix.

Original examples (Debug builds abort):

```lua
local a: integer[] = {1, 2, 3}
return a.x
-- indexed_load: Assertion
-- `container_type != RAVI_TARRAYINT && container_type != RAVI_TARRAYFLT' failed

local function f() local _ENV = {y = 5} return y end
local function f(_ENV) return a + b end
-- allocate_symbol_pseudo: Assertion `sym->variable.pseudo == NULL' failed
```

#### Part A: `_ENV` as a local variable or parameter

Location: `ravicomp/src/linearizer.c`, `linearize_symbol_expression` (line 1310).

For a global access the linearizer creates a new pseudo for `_ENV` with
register 0. When `_ENV` is an upvalue this is harmless, because the code
generator uses the upvalue index held in the symbol. When `_ENV` is a local:

- the global is looked up in register 0, whatever variable that holds;
- `allocate_symbol_pseudo` also replaces the pseudo of the `_ENV` variable
  itself, so every later use of `_ENV` in the function refers to register 0.

The original examples work in Release only because `_ENV` is the first local
and so really is in register 0.

```lua
local function f() local q = {y = 99} local _ENV = {y = 5} return y end
return f()
-- interpreter: 5        compiled: 99

local function f(q, _ENV) y = 3 return q.y, _ENV.y end
return f({}, {})
-- interpreter: nil 3    compiled: 3 3   (the global is written to q)

local q = {g = 1}
local _ENV = {g = function() return 8 end}
return g()
-- interpreter: 8        compiled: error "attempt to call a number value"

local q = {y = 9}
local _ENV: integer[] = {5}
y = 1
-- interpreter: error    compiled: crash
```

`_ENV` captured as an upvalue, and assignment to the chunk's own `_ENV`, are
correct.

#### Part B: string key on `integer[]` and `number[]`

Location: `ravicomp/src/linearizer.c`, `indexed_load` (line 1386),
`instruct_indexed_load` (line 1531) and `indexed_store` (line 1458).

The load functions select the instruction by adding 2 to the base opcode for a
string key. The array opcodes have no string key variant, so the result is an
unrelated opcode:

| Expression | Opcode selected | Release result |
|---|---|---|
| `a.x`, `a:m()` on `integer[]` | `op_iaget + 2` = `op_faget` | correct error, by accident |
| `a.x`, `a:m()` on `number[]` | `op_faget + 2` = `op_storeglobal` | the compiler crashes |

The crash happens during compilation, so it occurs even if the expression would
never be executed, and `pcall` does not help.

`indexed_store` has no assertion and ignores the key type. For `a.x = 1` on
`integer[]`, or `a.x = 1.0` on `number[]`, the generated code uses the address
of the string constant as the array index. The bounds check rejects it, so the
error is "array out of bounds" where the interpreter reports "attempt to
incorrectly index a table value".

`a['x']` is not affected; the type checker rejects it with "invalid type in
index".

#### Fix

All in `ravicomp/src/linearizer.c`:

1. `linearize_symbol_expression`: if `_ENV` is a `SYM_LOCAL`, use its existing
   pseudo. Otherwise allocate the symbol pseudo with the real upvalue index
   instead of 0.

   ```c
   LuaSymbol *env = sym->variable.env;
   Pseudo *operand_env = env->symbol_type == SYM_LOCAL
                             ? env->variable.pseudo
                             : allocate_symbol_pseudo(proc, env, env->upvalue.upvalue_index);
   ```

2. `indexed_load` and `instruct_indexed_load`: for a string key on an array,
   replace the assertion by selecting the generic `op_get_skey`.
3. `indexed_store`: for a string key on an array, select the generic
   `op_put_skey`.

The generic instructions raise the interpreter's error at run time. The
alternative for part B is to reject `a.x` in the type checker, as is done for
`a['x']`; that would refuse chunks which the interpreter accepts, so it was not
chosen.

#### Validation

60 probes were compared with the interpreter on Linux x86-64, Release and
Debug/ASAN. With the fix 52 agree in both builds (ignoring the variable
name in error messages) and no assertion fails. Of the other eight, seven are
rejected at compile time with or without the fix (`a['x']`, casts, varargs).
The last, `for _, _ENV in ipairs(...)`, crashed because of Bug-24 and is correct
with that fix.

`89_local_env.lua` covers `_ENV` as a local and a parameter that is not in the
first register (load, store, call, method call, operands, function statement,
loop, nested scopes, capture as an upvalue, reassignment after use), and `.x`
load, store and method call on both array types. It crashes the unfixed compiler
and passes in the interpreter, the bytecode JIT, the compiler at `-O0` to `-O3`,
AOT and Debug/ASAN.

### Bug-15 P3 — Large decimal integer literals become floats

Status: fixed.

Location: `ravicomp/src/lexer.c`, the `cast` macro (line 36), as used by `MAXLASTD`
(line 493) in `l_str2int`.

Decimal literals from 9223372036854775800 to 9223372036854775807 were read as floats,
on Linux and Windows:

| Expression | Interpreter | Compiled, before the fix |
|---|---|---|
| `9223372036854775799` | 9223372036854775799 | 9223372036854775799 |
| `9223372036854775800` | 9223372036854775800 | 9.2233720368548e+18 |
| `9223372036854775807` | 9223372036854775807 | 9.2233720368548e+18 |
| `-9223372036854775807-1` | -9223372036854775808 | -9.2233720368548e+18 |
| `9223372036854775807 == math.maxinteger` | true | false |
| `9223372036854775806 == 9223372036854775807` | false | true |
| `9223372036854775807 // 2` | 4611686018427387903 | 4.6116860184274e+18 |
| `9223372036854775807 & 1` | 1 | error "number has no integer representation" |

Initialising an `integer` local with such a literal raised "integer expected" when the code
ran. `for i = 9223372036854775805, 9223372036854775807` was rejected as a non-integer loop.
`0x7fffffffffffffff` and `math.maxinteger` were correct.

Cause: `l_str2int` accepts a last digit up to `MAXLASTD`, which should be 7, when the digits
before it equal `LUA_MAXINTEGER / 10`. `MAXLASTD` is `cast_int(LUA_MAXINTEGER % 10)`, but
`cast` was defined without parentheses around its second argument:

```c
#define cast(t, v) ((t)v)
```

So this expanded to `((int)LLONG_MAX % 10)`. The cast applied to `LLONG_MAX` alone and gave
-1, and `-1 % 10` is -1. Every last digit was then too large, so the literal was rejected
as an integer and read as a float. The same macro in `src/llimits.h` and in
`ravicomp/src/ast_simplify.c` has the parentheses.

Fix: the macro is now `((t)(v))`. The only other argument in this file that is an expression
with an operator is in `MAXBY10`, where the result does not change.

The `for` loop above now compiles, but never ends, because its limit is `math.maxinteger`.
That is Bug-9.

Tests: `tests/comptests/inputs/100_large_integer_literals.lua`.
`99_integer_constants.lua` now also writes these values in decimal.

### Bug-16 P3 — `\u{XXX}` escape is rejected by the lexer

Status: fixed. The description refers to the code before the fix.

Location: `ravicomp/src/lexer.c:757` (`case 'u'` is commented out).

```lua
return "\u{48}"   -- input(1): invalid escape sequence near '"\u'
```

**Fix.** Enable the code for `\u` that is commented out in `lexer.c`, which comes from Lua, and add the function that it needs to encode a value as
UTF-8. That function is a copy of `luaO_utf8esc` in `src/lobject.c`, as the compiler does not link to the Ravi library. The commented out code accepts values up
to `10FFFF`. The interpreter accepts values up to `7FFFFFFF`, as Lua 5.4 does, so the limit is changed to match.

**Results.** 58 snippets with valid and invalid escapes give the same string, or are rejected, as in the interpreter.

**Tests.** `tests/comptests/inputs/116_utf8_escape.lua` passes on Windows (Release) and Linux (Release and Debug/ASAN), and fails without the fix. The full `tests/run_tests.sh` passes on
Windows and Linux in Release, and `tests/comptests/test.lua` on Linux in Debug/ASAN with no ASAN reports.

### Bug-17 P3 — Constant `1//0` and `1%0` are compile-time errors

Status: fixed. The description refers to the code before the fix.

Location: `ravicomp/src/ast_simplify.c` constant folding.

```lua
return 1 // 0   -- compiled: "attempt to divide by zero", chunk does not compile
return 1 % 0    -- compiled: "attempt to perform 'n%%0'", chunk does not compile
```

The interpreter loads the chunk and raises at run time, so the error can be
caught by `pcall` or never reached. The second message also contains a stray
`%%`.

**Fix.** `luaO_rawarith`: do not fold `//` and `%` of two integers if the second is 0. The compiler then generates the same code as for variables, which
raises the error when it is executed. The interpreter does the same, see `validop` in `src/lcode.c`. The function that raised the error at compile time, with the
stray `%%`, is then no longer reached. Division of floats by 0 is still folded, as it is not an error.

**Results.** Constant divisions by 0 in 19 snippets give the same error as the interpreter, or none if they are not executed. The message has
no source line, see Lim-4. One case still fails to compile: `while 1 // 0 do end`. This is Bug-33.

**Tests.** `tests/comptests/inputs/117_constant_division_by_zero.lua` passes on Windows (Release) and Linux (Release and Debug/ASAN), and fails without the
fix. The full `tests/run_tests.sh` passes on
Windows and Linux in Release, and `tests/comptests/test.lua` on Linux in Debug/ASAN with no ASAN reports.

### Bug-18 P3 — `@number` cast of an integer-typed expression fails to compile

Location: `ravicomp/src/codegen.c:1178`.

```lua
local x = 5
local y: number = @number x
-- "Unexpected src pseudo: Tint(0)"
```

Related: because untyped locals initialised from literals are given an
inferred static type, casts the interpreter accepts or rejects at run time are
rejected at compile time (`local x = 5.0 local y: integer = @integer x` →
"Cannot convert type to integer"). This may be intended, but it differs from
the interpreter, where the first of these succeeds.

Status: fixed. The description above refers to the code before the fix.
The fix is described together with the fix for Bug-30, under Bug-30.

A cast can also give wrong values. If the integer variable is captured by a closure, it is held in a Lua register, so the code
compiles, but `TOFLT` converts the variable itself:

```lua
local x: integer = 5
local function q() return x end
local y = @number x
return y, q(), x // 2
-- expected: 5.0  5  2     compiled: 5.0  5  4617315517961601024
```

The interpreter has a similar bug, see Bug-9 in `INTERPRETER_REVIEW.md`.

### Bug-19 P1 — Local values are read too late in return lists and call arguments

Locations: `ravicomp/src/linearizer.c`, `linearize_symbol_expression`,
`linearize_expr_list` (used by `linearize_return`) and
`linearize_function_call_expression`.

Local references can remain mutable symbol operands while later expressions
are evaluated. If a later expression calls a closure that changes the local,
the eventual `RET` or `CALL` reads its new value instead of the value captured
at the earlier expression's evaluation point.

```lua
local a = 1
local function change()
    a = 2
    return 10
end
return a, change()
-- interpreter: 1 10      compiled: 2 10
```

The return IR has this shape (result-count operands omitted):

```text
MOV  {local(change, 1)} {T(0)}
CALL {T(0)} {T(0..)}
RET  {local(a, 0), T(0..)}
```

There is no move capturing `a` before `change()` executes. The same problem
affects call arguments and can be demonstrated with a single returned value,
independently of Bug-1's multi-value return-copy overlap:

```lua
local a = 1
local function change()
    a = 2
    return 10
end
local t = table.pack(a, change())
return t[1]
-- interpreter: 1        compiled: 2
```

Here the call to `change()` precedes the outer call's read of `local(a, 0)`:

```text
CALL {T(1)} {T(1..)}
CALL {T(0), local(a, 0), T(1..)} {T(0..)}
```

Both reproducers and their IR were checked with the existing Windows Debug
executable during the 2026-11-13 investigation, before rebuilding the Bug-1
fix. Source review of commit `2a1f6af` confirms that it changes only return
placement, leaving these IR-generation paths unchanged. A rebuild attempted
during review failed with MSVC C1902 (program database manager mismatch), so
these reproducers have not yet been rerun against a binary containing that fix.

Separate from Bug-1; fixed as described below. The IR needs to preserve values at
the required evaluation points before later expressions can change their
sources. `linearize_assignment` already uses `copy_to_temp_if_necessary`
while collecting RHS expressions; the analogous `local x, y = a, change()`
correctly preserves `1` in `x`. That is a useful precedent, but the scope and
lifetime rules for a fix to return lists and call arguments still need design
and tests. No broader claim about all expression contexts is made here.

#### Follow-up investigation (2026-11-13, Linux Release, includes the Bug-1 fix)

Both reproducers above still fail on a binary built from commit `9eef90b`
(`return a, change()` gives `2 10`; `table.pack(a, change())` gives `2`), so
the Bug-1 fix does not mask or change this bug.

Which operands are affected. A symbol operand can only change while a later
operand is evaluated if other code can write to it, so the affected operands
are exactly:

- local symbols that are captured by a closure (`symbol->variable.escaped`),
  including parameters and typed `integer` / `number` locals, which are kept
  on the Lua stack once they escape;
- upvalue symbols, which `linearize_symbol_expression` returns as a symbol
  pseudo that is read only when the consuming instruction executes.

Locals that are not captured cannot be affected. Globals are not affected:
they are loaded into a temp at the point of evaluation.

How the value changes. Any later operand that can run arbitrary code will do,
not only an explicit call to a closure. Metamethods were confirmed:

```lua
local a = 1
local mt = setmetatable({}, {__index = function(t, k) a = a + 1 return 10 end})
local t = table.pack(a, mt.x)
return t[1]
-- interpreter: 1        compiled: 2     (same with __add and `o + 1`)
```

Contexts, compared with the interpreter (`a` is an escaped local or an upvalue
as stated; `change()` increments `a`):

| Context | Example | Escaped local | Upvalue |
|---|---|---|---|
| Return list | `return a, change()` | wrong | wrong |
| Call arguments | `f(a, change(), a)` | wrong | wrong |
| Concatenation | `a .. change()` | wrong | wrong |
| Arithmetic / bitwise | `a + change()` | same (see note) | wrong |
| Equality | `a == change() - 9` | same (see note) | wrong |
| Table constructor | `{a, change()}`, `{x = a, y = change()}` | same | same |
| `local x, y = a, change()` and `x, y = a, change()` | | same | same |
| Callee / method receiver | `f(change())`, `o:m(change())` | same | same |
| Index store target key | `r[a] = change()` | same (see note) | wrong |

Note on "same" for escaped locals in binary operators and store targets: the
interpreter also reads a local operand from its register after the right-hand
operand has been evaluated (`a + change()` is `12` in both), so the compiler
agrees with it. Upvalues differ because the bytecode compiler always copies an
upvalue into a register (`GETUPVAL`) at the point of evaluation, whereas the
new compiler defers the read. The Lua manual does not define operand
evaluation order for binary operators, so the upvalue rows for arithmetic and
equality are divergences from the interpreter rather than violations of the
manual. The store-target row is the upvalue form of Bug-8 and is left to
that bug.

Multiple call arguments show that every earlier operand is affected, not just
the first: `table.pack(a, change(), a, change(), a)` gives `1 2 3` in the
interpreter and `3 3 3` compiled.

#### Fix

Status: implemented in `ravicomp/src/linearizer.c` with tests in
`tests/comptests/inputs/80_operand_capture.lua`. The simplified implementation
was reviewed on 2026-11-14; local tests 79-81 and CI passed. Upvalue
operands of binary operators are included (decision taken 2026-11-13). The
design follows.

Fix in the linearizer only; the code generator is unchanged. Call
`copy_to_temp_if_necessary` as each operand is evaluated. It copies every
`PSEUDO_SYMBOL` into a temp, without checking escape flags or whether a later
expression can run code. Other pseudo types pass through unchanged.

The original selective analysis (`symbol_can_change`, `expr_may_run_code`,
`last_expr_that_may_run_code`, and `capture_value_if_necessary`) was removed
on 2026-11-14 to simplify correctness reasoning. Calls, metamethods and GC
finalizers can all change earlier symbols; closure creation can run a
finalizer even without an explicit call expression.

The helper already serves assignment RHS capture. The temp gets the symbol's
type via `get_type()`, so numeric symbols are captured into C `integer` /
`number` temps; other symbols use Lua stack temps. Assignment's existing
capture behavior is unchanged.

Apply the helper in these three list contexts, including the last operand:

1. `linearize_expr_list` (return lists).
2. The argument loop in `linearize_function_call_expression`.
3. `linearize_concat_expression`.

The copies are ordinary temps added as instruction operands, so the existing
`free_instruction_operand_pseudos` / `free_temp_pseudo` calls in those three
functions release them; no new lifetime rule is needed. Bug-1's return
placement logic remains necessary: arbitrary fixed operands and a trailing
range can still overlap the result destinations.

Upvalue operands of binary operators. To match the interpreter in the
"wrong" upvalue rows for arithmetic, bitwise and comparison operators, the
binary operator linearization captures `operand1` whenever it is an upvalue
symbol, before evaluating `e2`. Local symbols are not captured there,
since the interpreter reads them late too. This is not required by the Lua
manual; it is done for parity with the interpreter.

Not covered by this fix: store targets (`r[a] = change()`), which belong to
Bug-8; and `and` / `or` with call operands, which currently fail to compile
(Bug-11).

Cost: one extra move and a live temporary per symbol operand in these list
contexts, including non-escaping locals and lists with no calls. Binary
operators also capture a left upvalue even when the right operand is a
literal. This accepts extra moves and register pressure in exchange for
removing the selective effect analysis; no performance improvement is claimed.

Tests: add `tests/comptests/inputs/80_operand_capture.lua`, registered in
`tests/comptests/test.lua`, asserting exact values for:

- return list, call arguments and concatenation, each with an escaped local
  and with an upvalue as the earlier operand;
- several earlier operands (`f(a, change(), a, change(), a)`);
- parameters and typed `integer` / `number` escaped locals;
- mutation through `__index` and `__add` metamethods instead of a direct call;
- mutation through a pending `__gc` finalizer during closure creation:
  `return a, function() end` must preserve the earlier value of `a`. The test
  checks that the finalizer actually ran and restores the GC settings;
- upvalue operands of `+`, `-`, `&`, `==` and `<`;
- controls that must not change: non-escaping locals, and escaped locals in
  binary operators (`a + change()` stays `12`).

The earlier claim that `return c, b, a` and `print(a, b)` gain no moves applied
to the selective implementation only. The current implementation captures
their symbol operands too. `return a, change()` still captures `a` before
the call.

#### IR storage and value rules

A pseudo is an operand description, not necessarily an evaluated value or an
immutable SSA value. `PSEUDO_SYMBOL` refers to mutable local/upvalue storage;
`PSEUDO_INDEXED` describes a deferred field, array or global access that may
be consumed as a read or a store target. Computed temps hold evaluated results,
but temps with `temp_for_local` set represent local storage. Constants are
values and ranges describe call results. These distinctions are documented
beside `struct Pseudo` in `linearizer.h` and at the consumers in `linearizer.c`.

- Return lists load indexed operands and capture symbol operands before
  evaluating the next expression, preserving a trailing multi-result range.
- Call arguments and concatenation capture symbols and materialize indexed
  operands through `add_instruction_operand` during each loop iteration.
- Binary operators load a deferred left indexed operand and capture a left
  upvalue before evaluating the right operand. A left local symbol remains
  a storage reference for interpreter compatibility (`a + change()` stays `12`).
- Assignment RHS collection retains its existing symbol snapshots. Assignment
  targets remain storage descriptions; their evaluation issues are Bug-8.

`add_instruction_operand` can emit a deferred indexed read, but that fallback
does not establish the correct evaluation point by itself. Consumers must
materialize earlier when necessary. `copy_to_temp_if_necessary` captures
symbols only; it does not load indexed accesses. Neither operation is a
universal rule for every expression context. Consumers also retain ownership
of temp lifetimes, and code generation separately handles stack-copy overlap.

### Bug-20 P2 — Indexed or global left operand of a binary operator is loaded after the right operand is evaluated

Found 2026-11-14 while reviewing the Bug-19 fix (commit `e3670cd`). Not
covered by Bug-19, which captures symbol operands only. Fix implemented, see
below.

Location: `ravicomp/src/linearizer.c`, binary operator linearization. For a
left operand such as `t.x`, `t[i]` or a global, `linearize_expression` returns
a `PSEUDO_INDEXED` pseudo. The load is only emitted later, by
`add_instruction_operand` inside `create_binary_instruction`, after the right
operand has been linearized.

```lua
local t = {x = 1}
local function bump(u) u.x = u.x + 1 return 10 end
return t.x + bump(t)
-- interpreter: 11       compiled: 12
```

IR: the call precedes the field load.

```text
MOV   {local(bump, 1)} {T(1)}
CALL  {T(1), local(t, 0)} {T(1..)}
GETsk {local(t, 0), 'x' Ks(0)} {T(2)}
ADD   {T(2), T(1..)} {T(0)}
```

No closure or upvalue is needed: the callee only has to be able to reach the
table, as in the common `self.pos + self:advance()` pattern. Confirmed on a
Linux Release build of `e3670cd` for:

| Example | Interpreter | Compiled |
|---|---|---|
| `t.x + bump(t)` | `11` | `12` |
| `t.x - change()` | `-9` | `-8` |
| `t.x == change() - 9` | `true` | `false` |
| `t.x < change() - 8` | `true` | `false` |
| `t[1] + change()` | `11` | `12` |
| `g + change()` (`g` global) | `11` | `12` |
| `g == change() - 9` (`g` global) | `true` | `false` |

Not affected: the same operands in return lists, call arguments and
concatenation, where the indexed load is emitted at the point of evaluation;
`-t.x + change()` and `(t.x + 0) + change()`, where the left operand is
already a computed temp; and `u[t.x] .. change()`.

As with the upvalue rows of Bug-19, the Lua manual does not define the order
in which binary operands are evaluated, so this is a divergence from the
interpreter rather than a violation of the manual. It is listed as a bug
because the bytecode compiler always loads the left operand first and the
pattern does not require unusual code.

#### Scope (2026-11-14, Linux Release build of `e3670cd`)

Every failing case found is an instance of the binary operator path. Further
confirmed failures, all with `t.x` (or an array element, or a global) as the
left operand and a right operand that calls `change()`:

- all comparison forms, including those the linearizer implements by
  swapping operands or negating: `>`, `>=`, `~=`;
- comparisons used directly as conditions: `if t.x < change() - 8 then`,
  `while t.x == change() - 9 do`;
- shifts: `t.x << change() - 9`;
- typed array elements: `a[1] + change()` with `a: integer[]`,
  `a[1] < change() - 8.5` with `a: number[]`;
- nested and chained operators: `t.x + (t.x + change())`,
  `t.x + change() + t.x`;
- binary operators inside other constructs: `r.v = t.x * change()`,
  `for i = 1, 6, t.x + change() * 0 do`.

Contexts checked and found to agree with the interpreter, so not part of this
bug: `local a, b = t.x, change()` and `a, b = t.x, change()`; table
constructors; the container of an index expression (`t.u[change()]`,
`t.u.v[change()]`); a callee or method receiver loaded from a field
(`t.f(change())`, `t.o:m(change())`); numeric `for` start and limit
(`for i = t.x, change() - 7`); and two indexed operands with no call
(`t.x + o.y` where `o.y` triggers `__index`), because both loads are then
emitted in operand order.

`t.x and change()` / `t.x or change()` fail to compile; that is Bug-11.

#### Fix

Status: implemented in `linearize_binary_operator` with tests in
`tests/comptests/inputs/81_binary_operand_order.lua`. The
design follows.

Fix in the linearizer only, in `linearize_binary_operator`
(`ravicomp/src/linearizer.c`). Immediately after the left operand is
linearized, materialise it if it is still a deferred load:

```c
Pseudo *operand1 = linearize_expression(proc, e1);
if (operand1->type == PSEUDO_INDEXED)
	operand1 = indexed_load(proc, operand1);   /* load before e2 is evaluated */
/* existing Bug-19 capture of an upvalue symbol stays as is */
Pseudo *operand2 = linearize_expression(proc, e2);
```

This is the same step `linearize_expr_list` already performs for return
lists, and it covers globals because `indexed_load` dispatches to
`indexed_load_from_global`.

The load is unconditional rather than guarded by an effect analysis (the
earlier `expr_may_run_code` helper was removed in the Bug-19 simplification):

- When linearizing `e2` emits no instructions (a literal, a local or
  upvalue reference, or another indexed expression whose own load is still
  deferred), the left load is emitted at the same position as today, so the
  IR is unchanged.
- When linearizing `e2` does emit instructions, the left load now precedes
  them, which is the fix. No extra instruction is added in either case; only
  the order changes.

The right operand is left alone: nothing is evaluated between it and the
operator instruction, so its deferred load in `create_binary_instruction` is
already in the right place.

Lifetimes. `indexed_load` frees the container and key temps and returns a
fresh temp of the element type (a C `integer` / `number` temp for typed array
elements). `operand1` is then an ordinary temp, which the existing
`free_temp_pseudo(proc, operand1, false)` at the end of the function releases;
`create_binary_instruction` no longer has an indexed pseudo to load for the
left side, so its `tofree1` is NULL. The loaded temp is allocated before any
temps used by `e2`, the same register order as the already-working
`(t.x + 0) + change()` form.

Operand swapping. For `>` and `>=` the function swaps `operand1` and
`operand2` after both have been linearized, so evaluation order is still left
then right and the early load applies to the source-level left operand.
`~=` is `EQ` followed by `NOT` and needs nothing extra.

Not covered: `and` / `or` (Bug-11), which go through `linearize_bool`.

Tests: add `tests/comptests/inputs/81_binary_operand_order.lua`, registered in
`tests/comptests/test.lua`, asserting exact values for:

- field, integer-indexed element and global as the left operand of `+`, `-`,
  `*`, `<<`, with the right operand mutating it through a closure and
  through an argument (`t.x + bump(t)`);
- every comparison operator `==`, `~=`, `<`, `<=`, `>`, `>=`, both as a
  value and as an `if` / `while` condition;
- typed `integer[]` and `number[]` elements;
- nested and chained forms: `t.x + (t.x + change())`, `t.x + change() + t.x`;
- mutation through a metamethod on the right operand;
- controls that must not change: `t.x + t.y`, `t.x + 1`, `1 + t.x`, and a
  local left operand (`a + change()` stays `12`, see Bug-19).

Checked with `--dump-ir`: the IR for `t.x + t.y`, `t.x + 1`, `1 + t.x`,
`t.x < a`, `gq + gq`, `a[1] + a[2]` on an `integer[]`, `t.x > 0, t.x ~= 2`
and `t.x[k] * 2 - t.x.y` is byte-for-byte identical before and after the
change. The new test fails without the change and passes with it.

### Bug-21 P2 — Method call passes a local or upvalue receiver as `self` after the arguments are evaluated

Found 2026-11-15 while reviewing commit `f857097`. Fix implemented, see
below. Present before
the simplification in `a35424f` / `ec6e236`; not introduced by it.

Location: `ravicomp/src/linearizer.c`, `linearize_function_call_expression`.
For `o:m(args)` the method is looked up from the receiver immediately, but
the receiver itself is added to the `CALL` as `self_arg = callsite_pseudo`
without being captured. When the receiver is a local or upvalue symbol it is
read when the `CALL` executes, after the arguments have been evaluated.

```lua
local o1 = {n = "o1"}
local o2 = {n = "o2"}
function o1:m() return self.n end
function o2:m() return self.n end
local o = o1
local function change() o = o2 return 0 end
return (o:m(change()))
-- interpreter: o1       compiled: o2
```

IR: the method comes from the old `o`, `self` is the new `o`.

```text
GETsk {local(o, 2), 'm' Ks(3)} {T(0)}
MOV   {local(change, 3)} {T(1)}
CALL  {T(1)} {T(1..)}
CALL  {T(0), local(o, 2), T(1..)} {T(0)}
```

So the compiled code calls `o1.m` with `self == o2`, a combination the
interpreter can never produce: `OP_SELF` copies the receiver into the
argument register at the same time as it looks up the method. The same
happens when `o` is an upvalue, and with a string receiver:

```lua
local s = "abc"
local function change() s = "xyz" return 2 end
return (s:sub(change()))
-- interpreter: bc       compiled: yz
```

Not affected: receivers that are a field (`h.o:m(change())`), a global, or a
call result, because those are already loaded into a temp; and a local
receiver when no argument changes it.

This is the receiver-side counterpart of Bug-19. The arguments are now
captured by `copy_to_temp_if_necessary` in the argument loop, but `self_arg`
is added to the instruction before that loop and is not covered by it.

#### Fix

Status: implemented in `linearize_function_call_expression` with tests in
`tests/comptests/inputs/82_method_receiver.lua`.

The receiver is passed through `copy_to_temp_if_necessary` when it becomes
`self_arg`, the same helper the argument loop uses, so a local or upvalue
receiver is captured and any other pseudo passes through unchanged. The copy
is made before the method lookup rather than after it: the function being
called must be the temp at the top of the stack, and a temp allocated after
the lookup would sit above it. The lookup itself still reads the original
symbol; nothing is evaluated between the copy and the lookup, so both see the
same value. The captured temp is an ordinary `CALL` operand and is released
by the existing `free_instruction_operand_pseudos` call.

IR after the fix for the first reproducer:

```text
MOV   {local(o, 2)} {T(0)}
GETsk {local(o, 2), 'm' Ks(3)} {T(1)}
MOV   {local(change, 3)} {T(2)}
CALL  {T(2)} {T(2..)}
CALL  {T(1), T(0), T(2..)} {T(1)}
```

The test covers local, parameter, upvalue and string receivers, several
arguments, mutation through a metamethod, chained method calls, and controls
for field, global and call-result receivers. It fails on a binary built from
`f857097` and passes with the change.

### Bug-22 #311 P2 — Generic `for` with a field or chained iterator call asks for one value instead of three

Found 2026-11-27 while prototyping the Bug-7 fix; present at `3e0be96`.

Status: implemented in `ravicomp/src/parser.c` with tests in
`tests/comptests/inputs/95_genericfor_iterators.lua`. The
description below refers to the code before the fix.

Location: `ravicomp/src/parser.c`, `fix_numresults`, which makes the last
call in a generic `for` expression list return the three values the loop
needs. It looks at the *first* entry of the suffixed expression's suffix
list (`astlist_get(n->suffixed_expr.suffix_list, 0)`) and only adjusts the
call if that entry is a call. When the iterator is reached through a field or
another call, the first suffix is not the call that produces the values, so
the call keeps the default of one result.

```lua
local lib = {pairs = pairs}
local n = 0
for k, v in lib.pairs({1, 2}) do n = n + 1 end
return n
-- interpreter: 2      compiled: error "invalid key to 'next'"

local function mk() return pairs end
local n = 0
for k, v in mk()({1, 2, 3}) do n = n + 1 end
return n
-- interpreter: 3      compiled: error "invalid key to 'next'"
```

IR for the first: the iterator call asks for one result, where
`for k, v in pairs({1, 2})` asks for three.

```text
CALL {T(0), T(1)} {T(0..), 1 Kint(0)}
```

`for k, v in t.x.it()` also asks for one result but happened to give the
right answer in the probe; it should not be relied on. `for k, v in o:it()`
and `for k, v in pairs(t)` are correct.

#### Fix

In `ravicomp/src/parser.c` only. `fix_numresults` now finds the call with
`has_function_call`, which looks at the last suffix and is already used for local and
assignment statements:

```c
AstNode *expr = has_function_call(astlist_last(exprlist));
if (expr == NULL || !expr->function_call_expr.open_call) {
	// last expression is not a function call, or is limited to one result
	return exprlist;
}
```

A call in parentheses, `(lib.pairs(t))`, is still limited to one result. The
function `astlist_get` in `parser.c` was then unused and has been removed.

Calls such as `lib.it(t)`, where `it` is a Lua function that returns the three
values, already gave the right answer in many probes. That is luck: only one value was
asked for, and the other two were still in the registers.

#### Validation

Linux x86-64, on top of the fix for #310. 65 probes were compared with the
interpreter: iterators reached through fields, indexes, methods, chained calls and
parentheses; one to three expressions; one to five loop variables; nested loops,
`break`, closures, shadowed names; and values that are not valid iterators.

| Build | Agree with the interpreter |
|---|---|
| Release, without the fix | 44 of 65 |
| Release, with the fix, `-O0` to `-O3` | 65 of 65 |
| Debug/ASAN, with the fix | 65 of 65 |

`95_genericfor_iterators.lua` covers the kinds of iterator listed above. The unfixed
compiler fails it. It passes in the interpreter, the bytecode JIT, the compiler at
`-O0` to `-O3` (Release and Debug/ASAN) and AOT.

All 26 runs in `run_tests.sh` pass on Linux Release with the fix and the new test.

### Bug-23 P1 — MIR code generator aborts on a float operation with the same variable as both operands

Status: fixed by updating the vendored MIR to version 1.1.1 (upstream commit
`ed184d2b`).

Location: `mir/mir-gen.c`, `try_spilled_reg_mem`, inlined into `rewrite_insn`.

Found 2026-12-24 on the Linux Release build of `b5a11ee8`, while investigating
Bug-5, to which it is unrelated. The process is killed while compiling the
chunk, so `pcall` does not help:

```lua
local z = 3.0
local t = {}
t[1] = z * z
return 1
-- interpreter: 1    compiled: "*** stack smashing detected ***", exit 134
```

| Form | Compiled |
|---|---|
| `t[1] = z * z`, `t[1] = z / z`, `t.a = z / z`, `local t = {z / z}` | aborts |
| `return z * z`, `return z / z`, `return z - z` | correct |
| `local t = {z / w}` with two variables, `local t = {1.0 / z}` | correct |

It depends on the optimisation level: `t[1] = z * z` aborts at `-O2` and `-O3`
and compiles correctly at `-O0` and `-O1`. The backtrace is `__stack_chk_fail`,
`rewrite_insn`, `generate_func_code`, `MIR_link`, `mir_compile_C_module`.

**Cause.** An instruction such as `z = z * z` can refer to the same spilled
register in three operands: the output and both inputs. `try_spilled_reg_mem`
records the index of each one in `op_nums`, which had room for two. The only
bound was a `gen_assert`, which is compiled out in Release builds, so the third
index was written past the end of the array.

**Fix.** Upstream commit `63162948`, "Fix out of bounds write in
try_spilled_reg_mem" (2026-08-18), enlarges the array to three and checks the
bound at run time. It is included in the MIR update. No Ravi code was changed.

**Validation** (Linux x86-64, Release). The forms above, and the same with `+`
and `-`, were run at `-O0` to `-O3`. With the previous MIR the stored forms abort
at `-O2` and `-O3`; with the updated MIR all of them agree with the interpreter,
and also in the Debug/ASAN build. Applying only `63162948` to the previous MIR
also stops the aborts, which confirms the cause. Regression test:
`tests/comptests/inputs/88_same_operand_float_ops.lua`.

### Bug-24 P1 — `for` loop expressions see the loop's own variables

Found 2026-12-24 at `e8cc6341` while prototyping the Bug-14 fix; also present
without it.

Status: implemented in `ravicomp/src/parser.c` with tests in
`tests/comptests/inputs/90_for_scope.lua`. Line numbers below
refer to the code before the fix.

Location: `ravicomp/src/parser.c`, `parse_fornum_statement` (line 1407) and
`parse_for_list` (line 1429).

Both functions add the loop variables to the current scope before parsing the
loop's expressions. A name used in those expressions that matches a loop
variable therefore refers to the new loop variable, which has no value yet,
instead of the outer variable. In Lua the loop variables are visible only in
the loop body.

```lua
local i = 3
local r = 0
for i = i, 5 do r = r + i end
return r
-- interpreter: 12     compiled: 0

local n = 3
local r = 0
for n = 1, n do r = r + n end
return r
-- interpreter: 6      compiled: 21

local x = {5, 6}
local r = 0
for _, x in ipairs(x) do r = r + x end
return r
-- interpreter: 11     compiled: the compiler crashes
```

In Debug builds the last example fails the assertion `result` in
`linearize_expression`. A loop variable named `_ENV` has the same problem: in
`for _, _ENV in ipairs(t)` the global `ipairs` is looked up in the loop
variable.

`local y = y + 1` is correct.

The wrong results above come from the loop variable's register being read before
it is set, so they can vary. Closures in the loop expressions are affected in
the same way.

#### Fix

In `ravicomp/src/parser.c` only. Both functions still create the loop
variables and add them to `for_stmt.symbols` before the expressions, but now call
`add_local_symbol_to_current_scope` after the expressions have been parsed, just
before `parse_forbody`:

```c
/* parse_fornum_statement */
add_local_symbol_to_current_scope(parser, local);
parse_forbody(parser, stmt, line, 1, 1);

/* parse_for_list */
FOR_EACH_PTR(stmt->for_stmt.symbols, LuaSymbol, local) { add_local_symbol_to_current_scope(parser, local); }
END_FOR_EACH_PTR(local)
```

Name lookup only sees variables already added to the scope, so names in the
loop expressions then resolve to the outer variable, an upvalue or a global.
The variables still belong to the loop's scope and are added in the same order,
so the linearizer assigns registers as before and needs no change.

#### Validation

Linux x86-64, on top of the Bug-14 fix. 39 probes were compared with
the interpreter: numeric and generic loops, shadowed locals, parameters,
upvalues and globals, nested loops, closures in the expressions and in the body,
`break`, `goto`, typed arrays, and `_ENV` as a loop variable.

| Build | Agree with the interpreter |
|---|---|
| Release, without the fix | 9 of 39 |
| Release, with the fix | 38 of 39 |
| Debug/ASAN, with the fix | 38 of 39 |

The remaining probe uses a float loop bound, which is Lim-2. The
`for _, _ENV in ipairs(...)` probe left over from Bug-14 is also correct.

`90_for_scope.lua` covers the examples above, step expressions, shadowed
parameters, upvalues and globals, nested loops over the same name, closures in
the loop expressions and body, and `_ENV` as a loop variable. It crashes the
unfixed compiler and passes in the interpreter, the bytecode JIT, the compiler
at `-O0` to `-O3`, AOT and Debug/ASAN.

### Bug-25 P1 — Float constants stored in a `number[]` lose precision

Found 2026-12-25 at `eb4e4fb1` while investigating Bug-3.

Status: implemented in `ravicomp/src/codegen.c` with tests in
`tests/comptests/inputs/92_float_constants.lua`. Also fixes Bug-10.
Line numbers below refer to the code before the fix.

Location: `ravicomp/src/codegen.c`, `emit_op_arrayput_val` (lines 2116 and
2134).

A float constant assigned to an element of a `number[]`, or used in its
constructor, is written to the generated C with `%g`, which keeps only 6
significant digits. No error is raised.

```lua
local a: number[] = {0.0}
a[1] = 123456789.0
return a[1]
-- interpreter: 123456789.0         compiled: 123457000.0

local a: number[] = {0.1234567890123}
return a[1]
-- interpreter: 0.1234567890123     compiled: 0.123457

local a: number[] = {0.0}
a[2] = 3.14159265358979
return a[2]
-- interpreter: 3.1415926535898     compiled: 3.14159
```

An integer constant stored in a `number[]` is correct.

`%g` also writes `-0.0` as `-0`, an integer constant in C, so the sign is lost.
Subnormal and very large constants are rounded in the same way.

#### Fix

In `ravicomp/src/codegen.c` only:

1. In both places, the `%g` format is replaced with `raviX_buffer_add_double`, which
   uses Ryu to write the shortest text that reads back as the same value. The
   other places in `codegen.c` that write float constants already use it.
2. Next to the existing `nan` and `inf` macros in the generated header, these are added:

```c
#define NaN (0./0.)
#define Infinity (1./0.)
```

The second change is needed because `%g` writes `inf` and `nan`, which the header
defines, while Ryu writes `Infinity` and `NaN`, which it does not. With
the first change alone, storing `1e999` or `0/0` in a `number[]`, which works today,
stops compiling. These undefined names are also the cause of Bug-10, so this
change fixes Bug-10 as well.

#### Validation

Linux x86-64, on top of the Bug-3 fix. 150 probes were compared with the
interpreter: 37 constants stored, appended and used in a constructor of a
`number[]`; 10 for an `integer[]`; and variable keys, parameters, upvalues, loops
and multiple assignment. Floats are compared exactly.

| Build | Agree with the interpreter |
|---|---|
| Release, without the fix | 82 of 150 |
| Release, change 1 only | 123 of 150 |
| Release, both changes | 132 of 150 |
| Debug/ASAN, both changes | 132 of 150 |

The other 18 have other causes: 12 are Bug-27, 2 are Bug-26, and in 4 both
raise an error but the text differs.

Random constants, including very large and very small ones, were also stored
and compared bit for bit. Without the fix all 2,400 are wrong; with it, none of
3,600 are, in either build. An AOT check of ordinary and infinite values is
correct.

`92_float_constants.lua` covers stored, appended and constructor constants,
extreme values, constant expressions, variable keys, parameters, upvalues, integer
constants, `-0.0` in a constructor, infinity and NaN, and the examples from
Bug-10. The unfixed compiler fails it. It passes in the interpreter, the bytecode
JIT, the compiler at `-O0` to `-O3` (Release and Debug/ASAN) and AOT.

All 24 runs in `run_tests.sh` pass on Linux Release with the fix and the new test.

### Bug-26 #308 P2 — `0.0` and `-0.0` in the same function become the same constant

Found 2026-12-25 while investigating Bug-25.

Status: implemented in `ravicomp/src/linearizer.c` with tests in
`tests/comptests/inputs/93_signed_zero.lua`.

Location: `ravicomp/src/linearizer.c`, `compare_constants` (line 290).

Float constants are compared with `==`, for which `0.0` and `-0.0` are equal.
Whichever is used first in the function is used for both.

```lua
local x = 0.0
local y = -0.0
return 1/x, 1/y
-- interpreter: inf  -inf     compiled: inf  inf

local y = -0.0
local x = 0.0
return 1/x, 1/y
-- interpreter: inf  -inf     compiled: -inf  -inf
```

The constants need not be written as zeros: `0.0 * -1.0` and `-1e-400` are folded
to `-0.0`. Constants in different functions do not affect each other.

#### Fix

`compare_constants` now compares the bits of the two floats:

```c
return memcmp(&c1->n, &c2->n, sizeof c1->n) == 0;
```

`hash_constant` needs no change: it gives both zeros the same hash, so they
share a slot in the table and are told apart by the comparison. Equal
NaNs now also share one constant, where before each got its own.

#### Validation

Linux x86-64, on top of the Bug-25 fix. 53 probes were compared with the
interpreter: both zeros in either order as locals, return values, arguments,
operands, table and array elements, upvalues and globals; folded expressions;
and zeros next to infinity, NaN and integer zero.

| Build | Agree with the interpreter |
|---|---|
| Release, without the fix | 10 of 53 |
| Release, with the fix, `-O0` to `-O3` | 53 of 53 |
| Debug/ASAN, with the fix | 53 of 53 |

The two probes from Bug-25 that failed because of this now agree, and an AOT check
is correct.

`93_signed_zero.lua` covers both zeros in the uses above, constant expressions that
give zero, equality and table keys, and NaN and infinity. The unfixed compiler
fails it. It passes in the interpreter, the bytecode JIT, the compiler at `-O0`
to `-O3` (Release and Debug/ASAN) and AOT.

All 24 runs in `run_tests.sh` pass on Linux Release with the fix and the new test.

### Bug-27 P2 — A typed array constructor rejects values that need conversion

Found 2026-12-25 while investigating Bug-25.

Status: implemented, with tests in
`tests/comptests/inputs/94_array_constructor.lua`. Line numbers below
refer to the code before the fix.

Location: `ravicomp/src/typechecker.c`; the error is raised in the check of
assignments to typed locals (lines 304-344), and the element type is inferred
at line 525.

A constructor assigned to a `number[]` must contain only values known to be floats, and one
assigned to an `integer[]` only integers. The interpreter converts the values,
or checks them at runtime.

```lua
local a: number[] = {123456789}
return a[1]
-- interpreter: 123456789.0     compiled: does not compile

local a: integer[] = {3.0}
return a[1]
-- interpreter: 3               compiled: does not compile

local x = 3
local a: number[] = {x}
return a[1]
-- interpreter: 3.0             compiled: does not compile
```

The message is "Assignment to local symbol a is not type compatible". Assigning
the same values to elements afterwards works.

`infer_table_type` gives a constructor an array type only if every element is
positional and already has exactly the element type. So these are rejected too:

- mixed elements, `{1, 2.5}`
- elements whose type is not known: `{f()}`, `{t[1]}`, `{#s}`
- elements with a key, `{[1] = 5}`

The casts `@number[] {1}` and `@integer[] {1.0}` fail in the same way, with
"Cannot convert type to number[]".

#### Fix

The generic array store already converts or checks a value at runtime, so the
type checker does not need to know the element types.

1. `ravicomp/src/typechecker.c`: a constructor that initialises a typed array
   local, or is the operand of an array cast, now always gets the array type.
2. `ravicomp/src/linearizer.c`, `instruct_indexed_store`: `op_iaput_ival` and
   `op_faput_fval` are used only if the key is known to be an integer. These read the key as
   an integer without checking, so `{[x] = 1}` could otherwise write to a wrong
   index. (Bug-14 fixed a similar problem.)
3. `ravicomp/src/codegen.c`, `emit_op_store_table`: a last element with
   several values, such as `{1, f()}`, is handled for arrays as it is for tables.
4. `src/lvm.c`, `raviV_op_settable_totop`: its array branch read
   `first_val + i - 1`, where `i` is the array index, so it skipped values unless
   the call was the first element. It now reads `first_val + (i - start)`. This function is
   used only by compiled code, and the array branch was not reachable
   until now.

Assigning a constructor to an existing variable (`a = {1.5}`) is left as it is.
The interpreter rejects that for every constructor; the compiler accepts it when the
types match exactly.

#### Validation

Linux x86-64, on top of the Bug-26 fix. 176 probes were compared with the
interpreter, for both array types: constants, variables, calls, multiple values,
expressions, keys of all kinds, invalid elements, casts, parameters, upvalues and
loops. An error at compile time and one at runtime count as the same.

| Build | Agree with the interpreter |
|---|---|
| Release, without the fix | 94 of 176 |
| Release, with the fix, `-O0` to `-O3` | 168 of 176 |
| Debug/ASAN, with the fix | 168 of 176 |

Of the other 8, 2 are Bug-18 and 2 are an interpreter bug (Bug-5 in
`INTERPRETER_REVIEW.md`, #310), where the compiled result is correct. Those 2
agree since that bug was fixed. The remaining 4
are a constructor in parentheses, `@number[]({1, 2})`. That is rejected today even if
the types match, and is not covered by this fix.

36 further constructors were compared element by element: 30 agree, and the other 6 mix
positional and keyed elements, which is Lim-3. An AOT check is correct.

`94_array_constructor.lua` covers constants, variables, expressions, calls that
return none, one or several values, keys, casts, parameters, upvalues, plain tables, and
errors for invalid elements and keys. The unfixed compiler rejects it. It passes in the
interpreter, the bytecode JIT, the compiler at `-O0` to `-O3` (Release and
Debug/ASAN) and AOT.

All 24 runs in `run_tests.sh` pass on Linux Release with the fix and the new test.

### Bug-28 #312 P1 — Swapping typed locals (`a, b = b, a`) loses a value

Found 2026-12-25 while investigating Bug-8; present at `cb762b20`.

Location: `ravicomp/src/linearizer.c`, `linearize_assignment`.

Status: implemented in `ravicomp/src/linearizer.c` with tests in
`tests/comptests/inputs/97_typed_swap.lua`. The description below refers to the code
before the fix.

```lua
local a: integer, b: integer = 1, 2
a, b = b, a
return a, b
-- interpreter: 2 1     compiled: 2 2
```

The same happens with `number` locals, with `a, b = 5, a` (gives `5 5`), with
`a, t[1] = 5, a`, and with parentheses, `a, b = (b), (a)`. No error is raised.

Not affected: untyped locals, parameters, locals captured by a closure, and values that
are computed, such as `a, b = b + 0, a + 0`.

Cause: the values on the right are copied to temps by `copy_to_temp_if_necessary`, which
only recognises variables held in Lua registers. An `integer` or `number` local that is
not captured by a closure is held in a C variable, so it is not copied and is read after
it has been assigned.

Rotations (`a, b, c = b, c, a`), `a, b = a + b, a` and swaps inside loops are affected too.

#### Fix

In `ravicomp/src/linearizer.c` only. When a statement has more than one target,
`linearize_assignment` now also copies a value that is an `integer` or `number` local held in
a C variable, if that local is modified somewhere:

```c
valinfo[i].pseudo = copy_to_temp_if_necessary(proc, val_pseudo, expr->line_number);
// Locals of type integer or number may live in temps, and need to be copied too
if (nv > 1)
	valinfo[i].pseudo = capture_if_modified(proc, valinfo[i].pseudo, expr->line_number);
```

`capture_if_modified` is the copying part of `capture_target_operand`, which was added for
Bug-8. It is now a function of its own so that both can use it.

#### Validation

Linux x86-64, on top of the fix for Bug-8. 115 probes were compared with the interpreter:
swaps, rotations, expressions, loops, table and array elements, calls, parameters,
captured locals and mixed types.

| Build | Agree with the interpreter |
|---|---|
| Release, without the fix | 53 of 115 |
| Release, with the fix, `-O0` to `-O3` | 106 of 115 |
| Debug/ASAN, with the fix | 106 of 115 |

The other 9 are not this bug:

- 4 leave a typed local without a value, such as `a, b = b` with `integer` locals. The
  interpreter raises "integer expected" and the compiled code sets the local to 0.
- 2 depend on the order of the stores (`a, a = b, c`), which Lua leaves undefined.
- 3 mix types in a way that the interpreter rejects and the compiler accepts.

The Bug-8 probes improve from 97 to 100 of 111. An AOT check is correct. Loops built on
`a, b = b, a + b`, `a, b = b, a % b` and the `number` equivalent run at the same speed
as before (within 2%).

`97_typed_swap.lua` covers the forms above for `integer` and `number` locals. The unfixed
compiler fails it. It passes in the interpreter, the bytecode JIT, the compiler at `-O0`
to `-O3` (Release and Debug/ASAN) and AOT.

All 26 runs in `run_tests.sh` pass on Linux Release with the fix and the new test.

### Bug-29 #313 P2 — Multiple assignment to a field or global with too few values fails to compile

Found 2026-12-25 while investigating Bug-8; present at `cb762b20`.

Location: `ravicomp/src/linearizer.c`, `linearize_assignment`, which calls
`linearize_init` for a target that has no value.

Status: implemented in `ravicomp/src/linearizer.c` with tests in
`tests/comptests/inputs/98_missing_values.lua`. The description below refers to the code
before the fix.

```lua
local x, t = 0, {5}
x, t[1] = 1
return x, t[1]
-- interpreter: 1 nil     compiled: "Unexpected pseudo", fails to compile
```

It happens when the target without a value is a field, an element or a global, and the
last expression is not a call. Debug builds stop at an assertion in
`add_instruction_target`. An explicit `nil` works, and so does a last expression that is
a call returning too few values.

Cause: `linearize_init` emits `op_init`, which gives a declared local its initial value.
It only works for a variable and not for an indexed target. This also stops
common forms such as `self.a, self.b = nil` and `t[1], t[2] = nil`.

#### Fix

In `linearize_assignment` only. A target that is a field, element or global and has no
value is now assigned `nil`, as if `nil` had been written out:

```c
} else if (varinfo[i].pseudo->type == PSEUDO_INDEXED) {
	// A field, element or global is not being declared here, so it is set to nil
	indexed_store(proc, varinfo[i].pseudo, allocate_nil_pseudo(proc), RAVI_TNIL);
} else {
```

For an element of an `integer[]` or `number[]` this raises "integer expected" or "number
expected" at run time, as in the interpreter.

#### Validation

Linux x86-64, on top of the fix for Bug-28. 79 probes were compared with the interpreter:
fields, elements and globals in every position, different kinds of last expression,
loops, metamethods, typed tables and arrays, upvalues, `_ENV`, and targets that raise an
error.

| Build | Agree with the interpreter |
|---|---|
| Release, without the fix | 13 of 79 |
| Release, with the fix, `-O0` to `-O3` | 75 of 79 |
| Debug/ASAN, with the fix | 75 of 79 |

The other 4 are not this bug. In 3 the compiler reports at compile time an error that the
interpreter raises at run time. The last leaves a `table` upvalue without a value, where
the interpreter raises an error and the compiled code does not (see the note about typed
locals in Bug-28).

The Bug-8 probes improve from 100 to 101 of 111, and the Bug-28 probes are unchanged. An
AOT check is correct.

`98_missing_values.lua` covers the forms above. The unfixed compiler cannot compile it.
It passes in the interpreter, the bytecode JIT, the compiler at `-O0` to `-O3` (Release
and Debug/ASAN) and AOT.

All 26 runs in `run_tests.sh` pass on Linux Release with the fix and the new test.

### Bug-30 #328 P2 — `@integer f()` and `@number f()` fail to compile

Found 2026-12-25 while investigating Bug-9; present at `1ad533ad`.

Location: not localised (`ravicomp/src/linearizer.c`, unary operators). The call's result
is a range pseudo, which the move into an `integer` or `number` temp does not accept.

```lua
local function f() return 3 end
local x = @integer f()
return x
-- interpreter: 3     compiled: "emit_move_inttemp: Unexpected pseudo: T(0..)", fails to compile
```

It also fails in arithmetic, as an array index, as a `for` loop bound and in a multiple
assignment. Writing `@integer(f())` works, and so do `@integer t[1]` and
`local x: integer = f()`.

Status: fixed. The description above refers to the code before the fix.

The other unary operators have the same cause, but give wrong values instead of an error. They keep the range, so more than one
value is used where the operator must give one:

```lua
local function s() return 'a', 'b' end
local a, b = @string s()
return a, b
-- interpreter: a  nil     compiled: a  b
```

`@table`, `@closure`, `@integer[]`, `@number[]` and `@type` casts are affected in the same way.

**Cause.** `linearize_unary_operator` (`ravicomp/src/linearizer.c`) uses the result of a call as it is. The result is a range of registers, as
a call can return several values. Other users of a single value, such as `and` and `or`, first call `convert_range_to_temp`.

For Bug-18, the operand of `@number` is always cast with `TOFLT`, which converts a Lua value in place. A variable or expression of type `integer` is
usually held in a C variable (`Tint`), which cannot be converted in place. If it is a Lua register, `TOFLT` stores a float in a variable that the rest of the
code treats as an integer.

**Fix**, in `linearize_unary_operator`:

1. If the operand is a range, it calls `convert_range_to_temp`. This applies to all unary operators.
2. For `@number` with an operand of type `integer`, it uses `MOVif` to move the value to the result, which converts it. `MOVif` is already used for
   `local y: number = x`. The operand is not changed.

**Not changed.** `@integer` of an expression of type `number` is still rejected at compile time (see Bug-18). The interpreter accepts it.

**Results.**

- 104 snippets with casts were run in the interpreter and compiled. Before, 75 gave different results, and now 19 do. Ten of these are Bug-9 in
  `INTERPRETER_REVIEW.md`, where the compiled result is the correct one. The other nine are not caused by these bugs: code that both reject with different
  messages, or that only one accepts, such as casts of constants, `@integer` of a `number`, and a `for` loop with float bounds.
- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN), and fails without the fixes.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.
- Six expected files of `test_codegen.lua` change. In five, only the notation differs: the result of a call used by a unary operator is `T(4)`, not
  `T(4..)`. In `87_integer_conversion.ir`, a `MOV` and `TOFLT` of an integer upvalue also become one `MOVif`.

**Tests.** `tests/comptests/inputs/114_casts.lua`.

### Bug-31 #329 P3 — Integer overflow is undefined behaviour in AOT builds

Found 2026-12-25 while investigating Bug-9; present at `1ad533ad`.

Status: fixed. The description refers to the code before the fix.

Location: `ravicomp/src/codegen.c`, `emit_bin_ii`, `emit_op_unmi_unmf` and `emit_bitop_ii`.

Lua integers wrap around on overflow. The generated C adds signed integers directly, and
signed overflow is undefined in C, so an optimising C compiler may assume that it does not
happen.

```lua
local a: integer = math.maxinteger
return a + 1 < a
-- interpreter: true     MIR JIT: true     gcc -O2 AOT: false
```

The interpreter converts to unsigned first (`intop`). Compiling the generated C with
`-fwrapv` avoids the problem.

Three operations of type `integer` are affected:

- `+`, `-` and `*`, also in the index of a numeric `for` loop.
- `-x`, when `x` is the smallest integer. After `if a < 0 then a = -a end`, gcc assumes that `a >= 0`.
- `x >> y`, when `y` is the smallest integer, as the count is negated. No wrong result was seen.

**Fix.** Generate `intop`, which the generated C already defines, for these operations:

| Operation | Before | After |
| --------- | ------ | ----- |
| `a + b`   | `a + b` | `intop(+, a, b)` |
| `-a`      | `-a`    | `intop(-, 0, a)` |
| `a >> b`  | `luaV_shiftl(a, -(b))` | `luaV_shiftl(a, intop(-, 0, b))` |

`-a` and `a * b` with operands of type `number` do not use `intop`. The other bitwise operators cannot overflow, and `//` and `%` call functions of the interpreter.

`emit_op_unmi_unmf` has a branch for a result on the Lua stack, which leaves out the minus sign. The linearizer never generates this case. The branch is
corrected together with the fix, as the same lines change.

The alternative is to tell users to compile with `-fwrapv`. That needs no change to the code, but the result would still depend on an option that is easy to
forget, and that MSVC does not have.

Two similar places are left alone. The compiler itself adds constants as signed integers in `intarith` (`ast_simplify.c`), and the bytecode JIT generates signed
operations. In both cases the results are correct: the values are not known when `intarith` is compiled, and MIR wraps around.

**Results.**

- A program with 1,304 results, most of them calculated from extreme values, was compiled ahead of time on Linux. Without the fix, gcc gives 2 wrong results with `-O1` and 3
  with `-O2` and `-O3`, and clang 2 with `-O2`. With the fix all results are correct, with gcc from `-O0` to `-O3` and with clang `-O2`.
- `-fsanitize=undefined` reports 13 places in that program without the fix, and none with it.
- The speed of JIT compiled code does not change. With gcc `-O2`, four of five loops run at about the same speed. The fifth takes 0.32 s in place of 0.12 s, as gcc uses a
  conditional jump, which is often mispredicted, in place of an instruction without a jump. gcc compiles plain C code in the same way.
- The expected output of 15 existing tests changes, in 78 lines, all of them one of the three operations above.
- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN).
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.

**Tests.** `tests/comptests/inputs/120_integer_overflow.lua`. The JIT gives the correct results without the fix as well, so the comparison of the generated C is what
detects the fault. The same file fails without the fix, and passes with it, when it is compiled ahead of time with gcc or clang.

### Bug-32 #335 P1 — Right shift of a negative constant gives a wrong result

Found 2026-12-27 at commit `cdcfd6ea` while designing the fix for Bug-12.

Status: fixed. The description refers to the code before the fix.

Location: `ravicomp/src/ast_simplify.c`, `luaV_shiftl`.

```lua
return -1 >> 1
-- interpreter: 9223372036854775807     compiled: -1
```

A left shift by a negative count, such as `-8 << -1`, has the same fault. Only expressions of constants are affected. With a variable, as in `x >> 1`, the result is
correct.

**Cause.** In Lua a right shift fills the free bits with zeros. The function that calculates constant expressions shifts a signed integer, which copies the sign bit.
The interpreter converts to unsigned first.

**Fix.** Convert the operand to unsigned before the shift, and the result back, in both directions:

```c
return l_castU2S(l_castS2U(x) >> (-y));
...
return l_castU2S(l_castS2U(x) << y);
```

The left shift gives the same results as before, but a left shift of a negative signed integer is undefined behaviour in C.

**Results.**

- 720 random shifts of constants give the same results as the interpreter. The operands include the smallest and largest integers and floats, and the counts
  include 0, 63, 64, negative counts and the smallest integer.
- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN), and fails without the fix.
- `test_codegen.lua` passes; the expected output of the existing tests does not change.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.

**Tests.** `tests/comptests/inputs/118_constant_shift_unsigned.lua`.

### Bug-33 #336 P2 — A typed number used as a condition fails to compile

Found 2026-12-27 at commit `cdcfd6ea` while designing the fix for Bug-17.

Status: fixed. The description refers to the code before the fix.

Location: `ravicomp/src/codegen.c`, `emit_op_cbr` and `emit_op_not`.

```lua
local x: integer = 4
if x then return 1 end
-- interpreter: 1     compiled: "emit_op_cbr: Unexpected pseudo: Tint(0)", chunk does not compile
```

The same happens with `x + 1`, `-x`, `#t`, an element of an `integer[]`, expressions of type `number`, and in `while`.
`x + 1 and 5` and `x + 1 or 5` are correct.

`not (x + 1)` stops Ravi with a failed assertion in `emit_op_not` in a Debug build. In a Release build it gives the correct result.

**Cause.** `emit_op_cbr` has no case for a value that is held in a C variable of type integer or float. Such a value is always true.
`emit_op_not` asserts that it is not given such a value.

**Fix.**

- `emit_op_cbr`: for a value of type integer or float, generate a jump to the "true" block, as is already done for constants.
- `emit_op_not`: for such a value, set the result to false, in place of the assertion.

The value is calculated by an earlier instruction, which does not change. Errors, as in `if x // 0 then`, and calls, as in `if @integer(f()) then`, still happen.

**Results.**

- 61 snippets with conditions and shifts were compared with the interpreter. Two differ, as before: the text of the error for an array index that is out of bounds,
  and `@integer(n)` where `n` is known to be a string, which the new compiler rejects at compile time.
- 1,200 random programs with conditions, `and`, `or`, `not` and casts compile and give the same results as in the interpreter. Without the fix, 257 do not compile.
- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN), and fails without the fix.
- `test_codegen.lua` passes; the expected output of the existing tests does not change.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.

**Tests.** `tests/comptests/inputs/119_number_condition.lua`.

### Bug-34 #340 P3 — The order of string constants in the generated C depends on the CPU of the build machine

Found 2026-12-29 at commit `35b24381`, when the Linux CI build failed in `test_codegen.lua`.

Status: fixed. The description refers to the code before the fix.

Location: `ravicomp/src/linearizer.c`, `hash_constant` (line 316), and `ravicomp/src/codegen.c`, the loop over `proc->constants` (line 3452).

`test_codegen.lua` fails on some machines and passes on others, with the same source code:

```
FAILED expected/codegen_ops.c
  first difference is in chunk 1, expected/codegen_ops.c:4773
  -   TValue *o = &f->k[6];
  -   setsvalue2n(L, o, luaS_newlstr(L, "x", 1));
  +   TValue *o = &f->k[10];
  +   setsvalue2n(L, o, luaS_newlstr(L, "CodegenOpsType", 14));
```

The generated code is correct in both cases. Each string is stored in the same element of `f->k`, and only the order of the assignments changes. The effects are that
the test fails, and that the output of the compiler for the same source can differ between machines.

**Cause.** The string constants of a function are written in the order in which they are found in the hash table `proc->constants`. The table also contains the integer
and float constants, so the hash of a float can change the position of a string. The hash of a float is:

```c
return (uint32_t)c1->n; // FIXME maybe use Lua's hash gen
```

In C this conversion is undefined if the value, without its fractional part, does not fit in `uint32_t`, for example if it is -2.5, which is a constant in
`codegen_ops.lua`. `CMakeLists.txt` compiles with `-march=native` if the C compiler supports it, so the instruction that gcc generates depends on the CPU:

| CPU | Instruction | Hash of -2.5 |
| --- | --- | --- |
| x86-64 without AVX-512 | `cvttsd2siq` | 4294967294 |
| x86-64 with AVX-512 | `vcvttsd2usi` | 4294967295 |

**Reproducer.** On a CPU with AVX-512, run `test_codegen.lua` in a gcc Release build. On any other CPU, change `hash_constant` to return `0xffffffff` for
floats of -1 or less. With that change the test fails with the difference above, which is the one seen in CI, and the other tests pass.

What was checked:

- The instructions are from the output of gcc 14.2 with `-march=x86-64`, `x86-64-v3` and `x86-64-v4`. The test itself was not run on a CPU with AVX-512.
- Without the change the test passes on a CPU without AVX-512 (Debian 13), with gcc and clang, and in an ASAN/UBSAN build.
- It is not caused by the fix for #338. Linux CI also failed at the commit before it, `a5c013bf`, but the log of that run was not checked.

`COMPILER_CODEGEN_TESTS.md` mentions this conversion as a possible problem on ARM64. The macOS CI job, which runs on ARM64, passed at `a5c013bf`.

#### Fix

1. **Write the string constants in index order.** `generate_lua_proc` in `codegen.c` first collects the string constants from the hash table into an array, using
   `constant->index`, and then writes them from `f->k[0]` upwards. The array is allocated from the compiler's arena. The index is given to each constant when it is first
   used in the function, so the order depends only on the source code.
2. **Remove the undefined conversion.** `hash_constant` in `linearizer.c` hashes the bits of a float:

   ```c
   return fnv1_hash_data(&c1->n, sizeof c1->n);
   ```

The first change is the one that fixes the bug. With it the hash function has no effect on the output, as this loop is the only code that goes through the table. The second
is still needed, as the conversion is undefined behaviour. It is not enough alone: the output would still depend on the order of a hash table.

- **What does not change.** The index of each constant, the IR, and the code generated for functions. Only the order of the assignments to `f->k` changes.
- **Expected files.** 18 of the `.c` files in `tests/comptests/expected` were written again with `test_codegen.lua --update`. No `.ir` file changes. A script confirmed
  that only the order of the assignments differs, and that the new order is by index.

**Results.**

- `test_codegen.lua` gives the same output with six different hash functions: the new one, the same hash for every constant, two that change every hash, and two that give every
  float the value from the table above for one kind of CPU. With only the second change, 2 to 20 of the 202 files differ.
- Every test in `tests/run_tests.sh` passes on Windows and Linux, in Release builds. `test_codegen.lua` passes on Linux in Debug/ASAN with no ASAN reports.
- It was not run on a CPU with AVX-512, or on ARM64. CI will show the result on those machines.

**Tests.** No new test is needed: `test_codegen.lua` is the test that failed. The note about ARM64 in `COMPILER_CODEGEN_TESTS.md` is updated.

### Bug-35 #341 P2 — Assigning too few values to a typed variable does not raise an error

Found 2026-12-25 while testing the fix for Bug-28, and noted there and under Bug-29. Documented 2026-12-29 at commit `72decd16` (Windows x64, MSVC Release build, MIR backend).

Status: fixed. The description refers to the code before the fix.

Location: `ravicomp/src/linearizer.c`, `linearize_assignment` (line 1939), and `ravicomp/src/codegen.c`, `emit_op_init` (line 2684).

If an assignment has more variables than values, the missing values are nil. A variable whose type does not allow nil can never be assigned such a value, so the
interpreter and the bytecode JIT raise an error. Compiled code continues with a wrong value:

```lua
local a: integer, b: integer = 1, 2
a, b = b
return a, b
-- interpreter: error "integer expected"     compiled: 2 0
```

The value depends on where the variable is stored. If it is a parameter, an upvalue, or a local that is captured by a closure, it keeps its old value:

```lua
local function f(a: integer, b: integer) a, b = b return a, b end
return f(1, 2)
-- interpreter: error "integer expected"     compiled: 2 2

local t: integer = 5
local function f() local x x, t = 1 end
f()
return t
-- interpreter: error "upvalue of integer type, cannot be set to non integer value"     compiled: 5
```

A `table` or array variable is set to a new, empty table or array, so the original contents are no longer reachable through it:

```lua
local a: integer[], b: integer[] = {1}, {2}
a, b = b
return #b
-- interpreter: error "integer[] expected"     compiled: 0
```

Results by type, where the last variable has no value:

| Type | Interpreter | Compiled, local | Compiled, upvalue |
|---|---|---|---|
| `integer` | error | 0 | old value |
| `number` | error | 0.0 | old value |
| `table`, `integer[]`, `number[]` | error | new, empty | new, empty |
| `string`, `closure` | nil | nil | nil |
| `boolean` | error | nil | nil |

`boolean` is not a predefined type, but the new compiler treated it as one, without checks. This is a separate problem, see Bug-36.

These are correct:

- Variables without a type, which are set to nil.
- Assignments where the last expression is a call that returns too few values, such as `a, b = g()`, and assignments of a variable that is nil. These raise an error.
- Declarations, such as `local a: integer, b: integer = 1`. Here `b` is 0 in the interpreter too. This was wrong if `b` is captured by a closure, see Bug-37.
- Fields, elements and globals, since the fix for Bug-29.

**Cause.** `linearize_assignment` handles both declarations and assignments. A variable that has no value is given the initial value of a declaration in both cases:

- For a `table` or array it generates a table constructor.
- For other types it generates `op_init`. If the variable is held in a C variable, `emit_op_init` sets it to 0. If it is held in a Lua register or an upvalue,
  `emit_op_init` calls `setnilvalue`, which changes only the type tag. Code that reads an `integer` or `number` variable does not check the tag, so it still finds the old value.

#### Fix

A variable whose type is `integer`, `number`, `table`, `integer[]` or `number[]` can never be nil. The compiler already rejects `b = nil` for these types. An
assignment that has no value for such a variable is the same error, so it is now also rejected at compile time:

```
1: No value for variable b in assignment, integer expected
```

The check is in the type checker, so no code is generated for the assignment. The linearizer and the code generator do not change.

1. `typecheck_expr_statement` in `ravicomp/src/typechecker.c` already compares each variable with its value. The variables that are left over are now checked by a
   new function, `typecheck_missing_value`.
2. If the last expression is a call, as in `a, b = g()`, the number of values is only known at run time. These assignments are not checked by the new function. They
   already raise the error at run time if the call returns too few values.
3. A new function in `ravicomp/src/parser.c`, `raviX_has_multiple_results`, tells whether an expression is such a call. It uses the existing `has_function_call` and
   `open_call`, so `(g())`, `g().y` and `g() or 1` count as one value.

- **Difference from the interpreter.** The interpreter raises the error when the assignment is run. The compiler rejects the whole chunk, also if the assignment
  would never be run, as in `if x then x, b = 1 end`. This is by decision: such an assignment can never succeed.
- **What does not change.** Declarations, variables without a type, and types that allow nil. For fields, elements and globals see Bug-29: `x, a[1] = 1`, where `a` is
  an `integer[]`, still raises the error at run time.
- **`boolean` is not covered.** It is not a predefined type. The compiler treated it as one, which is a separate problem, see Bug-36.

An earlier version of this design raised the error at run time. It was dropped because it generated a store that could never be reached, and because an error at
compile time is found sooner.

**Results.**

- 576 generated programs were compared with the interpreter: 18 forms of assignment, for 7 types and for variables without a type, where the variable is a local, a
  captured local, an upvalue or a parameter. `boolean` is not included. The interpreter raises an error for 260. Of these, 220 are now rejected at compile time, and
  the other 40, where the last expression is a call, raise the error at run time as before. Another 20 are rejected although the interpreter accepts them, as the
  assignment is not run. The other 296 give the same results as the interpreter. The numbers are the same on Windows and Linux.
- The expected files of the existing tests do not change in `test_codegen.lua`.
- Every test in `tests/run_tests.sh` passes on Windows and Linux, in Release builds. On Linux in Debug/ASAN, `test_codegen.lua`, the new test and four existing
  tests of assignments pass with no ASAN reports.

**Tests.** `tests/comptests/inputs/121_missing_typed_values.lua`, with the expected IR in `expected/121_missing_typed_values.ir`: eleven assignments that must be rejected for
each type, as a local and as an upvalue; parameters; calls that return too few values, which must raise an error at run time; and types that allow nil, fields, globals and
declarations, which must be accepted. It fails without the fix.

### Bug-36 P3 — The compiler treats `boolean` as a predefined type, but does not check it

Found 2026-12-29 while designing the fix for Bug-35. Tested at commit `7eeb6a01` (Windows x64, MSVC Release build, MIR backend).

Status: fixed. The description refers to the code before the fix.

Location: `ravicomp/src/parser.c`, `parse_local_variable_declaration` (line 723).

`boolean` is not a predefined type in Ravi. A type name that is not predefined is the name of a user-defined type, and a value must have the metatable that is registered
under that name. The interpreter treats `boolean` in this way, but the new compiler recognised it as a type of its own, and generated no check for it at run time:

```lua
local function g() return 1 end
local b: boolean = g()
return b
-- interpreter: error "type mismatch: expected boolean"     compiled: 1
```

This applied to declarations, assignments, parameters and upvalues. The cast `@boolean(x)` was already treated as a cast to a user-defined type.

**Cause.** A `boolean` type was planned but not completed, see [#214](https://github.com/dibyendumajumdar/ravi/issues/214). Commit `8fd3a1bb` for that issue stopped the
parser of the interpreter from recognising the name. The new compiler was not changed.

#### Fix

In `parse_local_variable_declaration`, the lines that recognise the name are removed:

```c
else if (strcmp(str, "boolean") == 0)
	tt = RAVI_TBOOLEAN;
```

`boolean` is then a user-defined type name like any other. As no such type is normally registered, the lookup fails and an error is raised at run time:

| Code | Interpreter | Compiled |
|---|---|---|
| `local b: boolean = g()`, where `g` returns `true` or 1 | "type mismatch: expected boolean" | "type mismatch: wrong userdata type" |
| `function f(b: boolean)`, called with `true` or 1 | "type mismatch: expected boolean" | "type mismatch: wrong userdata type" |
| `local b: boolean = true` | "type mismatch: expected boolean" | error at compile time |
| `local b: boolean`, or a value that is nil | accepted | accepted |

- The compile-time error for a constant is not new: the compiler reports it for all user-defined types.
- The interpreter and the bytecode JIT do not change. `RAVI_TBOOLEAN` stays, as the compiler uses it for the type of `true`, `false` and comparisons.
- Code for the new compiler that declares `boolean` variables worked, without checks, and now raises an error.
- **Rejecting the name as a syntax error** was considered. It was not done, as it would break the rule that an unknown type name is a user-defined type.

**Results.**

- Every test in `tests/run_tests.sh` passes on Windows and Linux, in Release builds. No expected files change in `test_codegen.lua`.
- On Linux in Debug/ASAN, the new test and `test_codegen.lua` pass with no ASAN reports.

**Tests.** `tests/language/bug36_boolean_type.lua`, run from `tests/run_tests.sh` with `ravi.jit(false)` and `ravi.auto(true,1)`. It checks that `boolean` behaves like another unknown
type name, in the interpreter and in the new compiler: declarations, assignments, parameters, upvalues and casts, and a type that is registered under the name. It fails
without the fix.

### Bug-37 #342 P1 — A captured `integer` or `number` that is declared without a value holds nil

Found 2026-12-29 at commit `c8d6e08e` (Windows x64, MSVC Release build, MIR backend), while checking the invariant that these types are never nil. The code is from
2021 (commit `cee605d6`).

Status: fixed. The description refers to the code before the fix.

Location: `ravicomp/src/codegen.c`, `emit_op_init` (line 2684).

```lua
local v: integer
return function() return v end
-- calling the function: interpreter: 0     compiled: a different number each time, such as 2276087434672
```

The initial value should be 0. The variable holds nil instead, and reading it returns whatever was in the register before, which can be a memory address. No error is raised.
Calculations with the variable are also wrong:

```lua
local v: integer
local function add(n: integer) v = v + n end
add(1) add(1)
return v
-- interpreter: 2     compiled: garbage
```

- It happens only if the variable is captured by a closure. A variable that is not captured is held in a C variable, and is set to 0.
- It also happens in loops, after `goto`, and for the variables without a value in `local a, v: integer = 1`.
- `integer[]`, `number[]` and `table` variables are correct: they are set to a new array or table. The interpreter does not accept such a declaration without a value.

**Cause.** `emit_op_init` sets the variable to 0 only if it is held in a C variable (`PSEUDO_TEMP_INT` or `PSEUDO_TEMP_FLT`). A captured variable is held in a Lua register
(`PSEUDO_SYMBOL`), and is set to nil whatever its type is. `setnilvalue` changes only the type tag, so the old value stays in the register.

#### Fix

In `emit_op_init`, the initial value of a local in a Lua register depends on the declared type of the local:

```c
Constant zero = {.type = RAVI_TNIL};
if (dst->type == PSEUDO_SYMBOL && dst->symbol->symbol_type == SYM_LOCAL) {
	ravitype_t type = dst->symbol->variable.value_type.type_code;
	if (type == RAVI_TNUMINT) {
		zero.type = RAVI_TNUMINT;
		zero.i = 0;
	} else if (type == RAVI_TNUMFLT) {
		zero.type = RAVI_TNUMFLT;
		zero.n = 0.0;
	}
	if (zero.type != RAVI_TNIL) {
		src.type = PSEUDO_CONSTANT;
		src.constant = &zero;
	}
}
emit_move(fn, &src, dst);
```

`emit_move` then generates `setivalue(dst_reg, 0)` or `setfltvalue(dst_reg, 0.0)` in place of `setnilvalue(dst_reg)`. There is no store of nil to these variables, and no check
is added at run time.

- **What does not change.** Variables without a type, and of type `string`, `closure` or a user-defined type, are still nil. The IR is the same, as the `INIT` instruction
  stays, so no expected files change. The type checker, the linearizer, the interpreter and the bytecode JIT are not touched.
- **Arrays and tables** never reach this code. The linearizer creates them in `linearize_assignment`. The `FIXME` comment about them is replaced by one that says so.

**Results.**

- The audit of the invariant finds 0 programs that break the rule, where it found 22 before, on Windows and Linux.
- Every test in `tests/run_tests.sh` passes on Windows and Linux, in Release builds.
- On Linux in Debug/ASAN, the new test and `test_codegen.lua` pass with no ASAN reports.

**Tests.** `tests/comptests/inputs/122_captured_typed_init.lua`, with `compile = true`, and its `.ir` file. It covers declarations, loops, `goto`, calculations through a function two
levels down, and the types that must still be nil. It reads the variables with `debug.getupvalue` as well, to check the type tag. It fails without the fix.

## Limitations not listed in `ravi-compiler.rst`

### Lim-1 — Recursion depth limited to about 190; no tail calls

Each compiled-to-compiled call is a C call and counts against the C call
limit. Tail calls are compiled as ordinary calls.

```lua
local function d(n) if n == 0 then return 0 end return 1 + d(n - 1) end
return d(190)     -- interpreter: 190   compiled: error "stack overflow"

local function loop(n, acc) if n == 0 then return acc end return loop(n - 1, acc + n) end
return loop(150, 0)   -- interpreter: 11325   compiled: error "stack overflow"
```

`fib(20)`-style recursion (shallow, wide) works.

### Lim-2 — Numeric `for` loops support integer bounds only

Float literal bounds or step are rejected at compile time ("Only for loops
with integer expressions currently supported"). With untyped bounds the chunk
compiles, and a float or string bound raises "integer expected" at run time,
including cases the interpreter accepts with an integer loop variable
(`for i = 1, 3.5`). A string literal bound produces an internal message
(`emit_move_inttemp: Unexpected pseudo: '1' Ks(0)`).

### Lim-3 — Table constructor ordering differs for duplicate keys

```lua
local t = {1, 2, [1] = 'ov'}
return t[1]   -- interpreter: 1   compiled: "ov"
```

Lua leaves the order of assignments in a constructor unspecified, so this is a
divergence rather than a bug.

### Lim-4 — Runtime errors in compiled code have no source location

Compiled functions carry no line information, so an error message has either
`?:-1:` or nothing in place of the file and line. Variable names are missing too.

```lua
local function f(a, b) return a + b end
f(1, nil)      -- interpreter: file:1: attempt to perform arithmetic on a nil value (local 'b')
               -- compiled:    ?:-1: attempt to perform arithmetic on a nil value
f('10', true)  -- interpreter: file:1: attempt to add a 'string' with a 'boolean'
               -- compiled:    attempt to add a 'string' with a 'boolean'
```

The second form is raised by the string metamethods through `luaL_error`, which
adds no prefix when the line is unknown.

## Test suite issues

### Test-1 — `test.lua` reports success when lua-Harness checks fail

Found 2026-12-26, on Windows. The `lua-Harness-*.t` files use
`tests/comptests/test_assertion.lua`, which prints `not ok` for a failed check but
does not raise an error or keep a count. `test.lua` therefore prints `SUCCESS` and
exits with 0, and `run_tests.sh` and CI do not notice.

Reproduce: from `tests/comptests`, run `ravi test.lua` and search the output for
lines starting with `not ok`. There are 34, and 540 checks pass.

None of the 34 is a wrong result from the compiler:

| Failures | File | Cause |
|---|---|---|
| 19 | `lua-Harness-105-string.t` | Wrong setting in `profile.lua` |
| 14 | `lua-Harness-105-string.t` | Error message has no source location (Lim-4) |
| 1 | `lua-Harness-201-assign.t` | Global variable left by an earlier test |

- **Setting.** `profile.lua` has `nocvts2n = true`, so the tests expect arithmetic on
  numeric strings, such as `'10' + 2`, to fail. Ravi allows it, through the string
  metamethods back-ported from Lua 5.4. Changing the setting is not enough. It is
  also used for bitwise operations such as `'4' | 1`, which Ravi does reject, both
  interpreted and compiled. With only the setting changed, `lexico53/string.t`
  stops with an error.
- **Source location.** The checks expect `^.*: attempt to`, which needs a prefix that
  compiled code does not produce. The rest of the message is correct.
- **Global variable.** The test expects the global `b` to be nil, but it is 6 when
  the test runs, left over from earlier tests. The test passes when run on its own.

Fix, in the tests only:

1. In `profile.lua`, set `nocvts2n = false` and add `nocvts2n_bitwise = true`.
2. In `lexico53/string.t` and `lexico53/number.t`, use `nocvts2n_bitwise` for the
   bitwise checks. These are the conditions that also test for Lua 5.4.
3. In `lua-Harness-105-string.t`, change the pattern `^.*: attempt to` to `attempt to`.
4. In `test.lua`, set `b = nil` before `lua-Harness-201-assign.t`.
5. In `test_assertion.lua`, count failed checks. At the end of `test.lua`, raise an
   error if there are any.

All 574 checks pass in a full run of `test.lua`, on Windows and on Linux x86-64. With
step 4 left out, `test.lua` exits with an error that reports the one failure.

Three harness files are disabled in `test.lua`, and stay disabled:
`lua-Harness-104-number.t` fails to compile because it indexes a number constant to
check for an error ("invalid type in index"),
`lua-Harness-212-function.t` uses var args, which are not supported, and
`lua-Harness-202-expr.t` has 3 failures because a nil `for` loop bound or step gives
the message "integer expected" instead of naming the bad value (Lim-2). With the
changes above, all three pass in the interpreter.

## Areas that matched the interpreter

No differences were found in: integer and float `+ - * // %` including
negative operands and `mininteger // -1`; bitwise operators and variable
shifts; comparisons including NaN at run time and integer/float edge cases;
string coercion in arithmetic; concatenation and `__concat`; all arithmetic,
comparison, index, newindex, call and len metamethods; generic `for` including
`__pairs`; `while`, `repeat`, `goto`, `break`; closures and upvalue sharing
across loops and scopes; `pcall` / `error` / `xpcall` with non-string error
values; typed array stores, growth, slices, parameters and type checks;
GC stress with tables, closures and strings.

## Not covered

Var args, coroutines and `defer` (documented as unsupported); embedded C
beyond the existing tests; AOT beyond one round trip; macOS, Windows and
non-MIR builds; the standalone AST/IR dump options.
