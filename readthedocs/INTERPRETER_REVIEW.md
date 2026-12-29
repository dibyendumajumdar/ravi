# Ravi interpreter review

Reviewed 2026-09-12 at commit `3370dc030955b2e2ca0c67ebb11ddba1d17ad00c`.
Scope: interpreter, parser/bytecode generation, typed arrays, runtime type checks,
GC/upvalues, defer, and feasibility of updating the standalone Lua defer patches.
JIT implementations and ravicomp are excluded. No implementation files changed.
The pre-existing untracked 5.4.4 patch was included in the patch assessment.

## Summary

Priorities are as in `COMPILER_ISSUES.md`.

| Id | Pri | Issue | Status |
|---|---|---|---|
| Bug-1 #267 | P1 | Coroutine error recovery uses a stale stack pointer after running defer | Fixed |
| Bug-2 #268 | P2 | Fixed-size arrays can grow into unused allocation capacity | Fixed |
| Bug-3 #269 | P2 | Narrowing indices and sizes before validation silently aliases values | Fixed |
| Bug-4 #270 | P2 | Typed integer-array stores silently truncate fractional values | Fixed |
| Bug-5 #310 | P1 | Typed array constructors with more than 50 elements read the wrong values | Fixed |
| Bug-6 #323 | P1 | Typed array is treated as a Lua table when reached through a metatable or the C API | Fixed |
| Bug-7 #330 | P1 | Deferred functions run with an inconsistent call stack during coroutine error recovery | Fixed |
| Bug-8 #331 | P3 | Some run-time errors report the wrong line number | Fixed |
| Bug-9 #333 | P1 | A cast to `number` or `integer` changes the variable that is cast | Fixed |
| Bug-10 #334 | P1 | Casts and typed assignments of `and` / `or` expressions check only the last operand | Fixed |
| Bug-11 #337 | P1 | An expression of known type used as a condition overwrites a local variable | Fixed |
| Bug-12 #338 | P2 | A `for` loop bound that starts with `#` must have an integer value | Fixed |

## Findings

### Bug-1 #267 P1 — Coroutine error recovery uses a stale stack pointer after running defer

Status: fixed in `44ab8fe3`, with tests in `tests/language/defer_tests.ravi`. Line numbers and the
description below refer to the code before the fix.

Location: `src/ldo.c:687–702`, particularly the call at line 694 and subsequent
`luaD_seterrorobj`.

`recover()` restores `oldtop` from `ci->extra`, calls `luaF_close()`, then uses
`oldtop` again. Closing can execute arbitrary deferred Lua code and reallocate
the stack. Unlike `luaD_pcall()` at lines 848–850, this path does not restore the
pointer after closing.

Reproduced in a fresh interpreter-only Release build: yield inside a protected
call, resume it into an error, and let its defer expand the stack using
`table.unpack` with 10,000 arguments. The second resume terminates the process
with Windows access violation `0xC0000005` (exit -1073741819).

```lua
local co = coroutine.create(function()
  local ok, err = pcall(function()
    defer
      local a = {}
      for i = 1, 10000 do a[i] = i end
      local function consume(...) return select('#', ...) end
      assert(consume(table.unpack(a)) == 10000)
    end
    coroutine.yield('ready')
    error('original')
  end)
  print(ok, err)
end)
print(coroutine.resume(co))
print(coroutine.resume(co))
```

Restore `oldtop` from a saved offset after `luaF_close`; audit this recovery
path's frame restoration against the protected-call path as well. Add this
case to defer tests: normal-return stack growth does not exercise it.

### Bug-2 #268 P2 — Fixed-size arrays can grow into unused allocation capacity

Status: fixed in `427c24bf`, with tests in `tests/language/bug2_fixed_arrays.ravi`. Line numbers and the
description below refer to the code before the fix.

Location: `src/ltable.c:867–875` and `890–898`.

The setters accept `u == t->len` and increment the length whenever capacity
remains. They check the fixed-size flag only indirectly when allocation must
grow. Fixed-array construction reserves more capacity than requested for small
arrays, so this is readily observable:

```lua
local a = table.intarray(1, 0)
a[2] = 7
print(#a, a[2]) -- 2, 7; should reject the assignment
```

This violates the documented fixed-length contract and makes acceptance depend
on spare capacity. Check fixed/slice flags before accepting an append, in both
integer and floating-point setters. Existing indices must remain writable.

### Bug-3 #269 P2 — Narrowing indices and sizes before validation silently aliases values

Status: fixed in `c7877f77`, with tests in `tests/language/bug3_array_bounds.ravi`. Line numbers and the
description below refer to the code before the fix.

Locations: `src/ltable.h:167,178,189,200`, `src/ltable.c:859,882`, and
`src/ltablib.c:428,436,442–443`.

Array access converts Lua's 64-bit integer to `unsigned int` before checking
bounds. Consequently, values separated by 2^32 address the same element:

```lua
local a: integer[] = {1}
a[4294967297] = 9
print(a[1], a[4294967297]) -- 9, 9
```

The library constructors and slice wrapper similarly narrow arguments to `int`
before the underlying API validates them. `#table.intarray(4294967297, 0)` returns
1 on this build. This should be rejected rather than constructing an unrelated
small array. Validate the full-width value first, preserving documented index
zero access, and narrow only after the representable range is established.

### Bug-4 #270 P2 — Typed integer-array stores silently truncate fractional values

Status: fixed in `bf74e522`, with tests in `tests/language/bug4_integer_array_conversion.ravi`. Line numbers and the
description below refer to the code before the fix.

Location: `src/lvm.c:2313–2319`.

`OP_RAVI_IARRAY_SET` directly casts a floating-point value to `lua_Integer`.
The generic array store instead uses checked conversion and rejects a
non-integral value. Merely annotating the array changes runtime semantics:

```lua
local a: integer[] = {1}
local x = 1.5
a[1] = x -- succeeds, stores 1

local b = table.intarray(1, 0)
b[1] = x -- errors: value cannot be converted to integer
```

Use checked integer conversion for the specialized opcode too. Test fractional,
out-of-range and non-finite floats, plus integral floats that should succeed.
The direct C cast also lacks a safe range check for non-finite/out-of-range input.

### Bug-5 P1 #310 — Typed array constructors with more than 50 elements read the wrong values

Found 2026-12-25 while investigating Bug-27 in `COMPILER_ISSUES.md`.

Status: implemented in `src/lvm.c` with tests in
`tests/language/bug5_array_constructor.ravi`. Line numbers and the
description below refer to the code before the fix.

Location: `src/lvm.c`, `OP_SETLIST` in `luaV_execute` (line 1960), and the copy of it
in `raviV_op_setlist` (line 2804), which the bytecode JIT uses.

A constructor stores its positional elements in batches of 50 (`LFIELDS_PER_FLUSH`).
Each batch starts at the register after the table. The branch for typed
arrays reads the value from `ra + i`, where `i` is the index in the whole array, not
in the batch. From the second batch on it reads registers beyond the batch.

This usually raises an error, for `integer[]` and `number[]`, whether the elements
are constants or variables:

```lua
local a: integer[] = {1, 2, 3, --[[ ... ]] 51}
-- value cannot be converted to integer
```

If those registers hold numbers left by an earlier call, the wrong values are stored
without an error:

```lua
local e = {} for i = 1, 51 do e[i] = tostring(i) end
local f = load('local function p() local ' .. ('v,'):rep(119) .. 'v=' ..
    ('99,'):rep(119) .. '99 end p() ' ..
    'local a: integer[]={' .. table.concat(e, ',') .. '} return a[50], a[51]')
print(f())    -- 50  99, expected 50  51
```

Both examples give the same results in the interpreter and the bytecode JIT. The new
compiler is correct. Constructors of ordinary tables are not affected.

#### Fix

In `src/lvm.c` only, one line in each of the two places. `n` is the number of values in
the batch and `last` the array index of its last value, so `last - n` elements
were stored by earlier batches:

```c
TValue *val = ra + (i - (last - n)); /* position in this batch */
```

This is code that Ravi added for typed arrays; the branch for tables, which comes
from Lua, is not changed. The first batch reads the same registers as before.

#### Validation

Linux x86-64, on top of the Bug-27 fix. Each element of a typed array constructor was
compared with the same constructor of an ordinary table. The constructors have up to
5,000 elements in the interpreter and 251 in the bytecode JIT, with sizes on both sides of each multiple of 50 up to 250, and are made
of constants, variables or both; some end in a call that returns 0 to 120 values. Some
were run after a call that leaves numbers in the registers. Invalid elements in
different batches must still raise an error.

| | Without the fix | With the fix, Release | With the fix, Debug/ASAN |
|---|---|---|---|
| Interpreter, wrong constructors | 522 of 724 | 0 of 724 | 0 of 724 |
| Bytecode JIT, wrong constructors | 412 of 880 | 0 of 880 | 0 of 880 |

Both were also correct with 26,000 elements, which uses a different encoding
of the batch number (`OP_EXTRAARG`).

`bug5_array_constructor.ravi` covers sizes around 50 and 100, calls at the end that
return 0, 3 or 60 values, leftover numbers in registers, and invalid elements in each
batch. It is run from `tests/run_tests.sh` in the interpreter and the bytecode JIT. It fails
in both without the fix, and passes in both with it, in Release and Debug/ASAN.

All 26 runs in `run_tests.sh` pass on Linux Release with the fix and the new test.

### Bug-6 #323 P1 — Typed array is treated as a Lua table when reached through a metatable or the C API

Found 2026-12-25 at commit `71216d59` while designing the fix for GC-3 (#316) in
`GC_ISSUES.md`.

Status: fixed in `src/lvm.h` and `src/lvm.c`. Line numbers and the
description below refer to the code before the fix.

Location: `src/lvm.h`, the macros `luaV_fastget` (line 83) and `luaV_fastgeti`
(line 94).

`luaV_fastget` checks its operand with `ttistable`, which is true for `integer[]` and
`number[]` arrays as well as for Lua tables. It then uses `hvalue` and a table lookup
function on it. `RaviArray` and `Table` have different layouts, so the lookup reads
the array's length, size and data as table fields and follows invalid pointers.

Assignments and lookups written directly on an array do not fail, because the VM
checks for arrays before it uses these macros. These routes reach the macro with an
array:

| Route | Location |
| --- | --- |
| Array as the `__index` value of a metatable | `luaV_finishget`, `src/lvm.c:237` |
| Array as the `__newindex` value of a metatable | `luaV_finishset`, `src/lvm.c:284` |
| `lua_getfield` on an array | `auxgetstr`, `src/lapi.c:640` |
| Method call on an array, with a method name longer than 40 characters | `OP_SELF`, `src/lvm.c:1505` |

An array as `__index`:

```lua
local a = table.intarray(3, 1)
local t = setmetatable({}, {__index = a})
print(t[2])
```

An array as `__newindex`:

```lua
local a = table.intarray(3, 1)
local t = setmetatable({}, {__newindex = a})
t[2] = 7
print(a[2])
```

`lua_getfield`, called here by `os.time`, which accepts the array as a table:

```lua
print(pcall(os.time, table.intarray(3, 1)))
```

A method call with a long name:

```lua
local a = table.intarray(3, 1)
print(pcall(function()
  return a:a_method_name_that_is_longer_than_forty_characters()
end))
```

Expected: Ravi arrays are a subtype of Lua tables, so an array used as the `__index` or
`__newindex` value of an ordinary table's metatable should behave as a table does there:
the lookup or assignment is repeated on the array, with the same result as `a[k]` or
`a[k] = v` written directly. The first example should print `1` and the second `7`. A
key or value that the array does not accept should raise the same error as the direct
form.

The last two should raise an error that `pcall` catches, as `a.foo` and `a:foo()` do
("attempt to incorrectly index a table value").

Ravi does not allow `__index`, `__newindex` or `__len` to override access to an array,
because its elements are of primitive type (`ravi-reference.rst`). That is not what
happens here: the metamethod belongs to an ordinary table and the array is only its
value. The rule does mean that the lookup or assignment must end at the array. If the
array has a metatable of its own, its `__index` and `__newindex` must be ignored, as
they are when the array is accessed directly.

Actual, on Linux x64: all four end the process with a segmentation fault in Release.
In Debug with `ltests` they fail the assertion in `hvalue` that the value is a Lua
table. The first three also crash with `ravi.auto(true,1)`. The fourth does not: the
JIT-compiled code raises an error.

The first two also crash with `table.numarray`. The first also crashes with a string
key, a slice, and an array of 1,000 elements.

Two other uses have not been shown to fail. `auxsetstr` (`src/lapi.c:978`), used by
`lua_setfield`, has the same unchecked `luaV_fastget`, but no way to reach it with an
array from a script was found. `lua_geti` and `lua_seti` use `luaV_fastgeti` but check for
arrays first, so they are not affected.

#### Fix

The two macros now accept only Lua tables, and arrays are handled in the two functions that
take over when the macros fail. All four routes, and `lua_setfield`, go through these
functions.

1. In `src/lvm.h`, `luaV_fastget` and `luaV_fastgeti` test `ttisLtable(t)` instead of
   `ttistable(t)`. For an array they now set `slot` to `NULL` and return 0, as they do for
   any value that is not a table.

2. In `src/lvm.c`, `luaV_finishget` handles an array before it looks for a metamethod:

```c
    if (slot == NULL) {  /* 't' is not a table? */
      lua_assert(!ttisLtable(t));
      if (ttisarray(t)) {
        finishgetarray(L, t, key, val);
        return;
      }
      tm = luaT_gettmbyobj(L, t, TM_INDEX);
```

3. `luaV_finishset` does the same with `finishsetarray` in its "not a table" branch.

The new functions reuse the code for direct access:

```c
static void finishgetarray (lua_State *L, const TValue *t, TValue *key,
                            StkId val) {
  if (ttisstring(key))
    luaG_typeerror(L, t, "incorrectly index");
  luaV_gettable(L, t, key, val);
}
```

`finishsetarray` is the same, but calls `luaV_settable`.

- The lookup or assignment ends at the array. `luaV_gettable` and `luaV_settable` never
  consult an array's own metatable, and do not call `luaV_finishget` or `luaV_finishset`
  for an array, so there is no recursion.
- Bounds checks, conversion of values and appending are the same as in `a[k]` and
  `a[k] = v`, because the code is the same.
- The check for a string key gives the error that `a.foo` gives. Without it, `lua_getfield` and
  long method names would report "attempt to index a string value".
- The macros are used only in `lvm.c` and `lapi.c`. `lua_geti` and `lua_seti` check for
  arrays first, so they do not change. No change is needed in the JIT or in `ravicomp`:
  the code they generate calls the functions in `lvm.c`.
- The macros do one tag test, as before. The array test is reached only by values that are
  not Lua tables.

The macros and the two functions are derived from Lua 5.3.

The alternative was to add array checks at each of the call sites. That needs more
changes and leaves the macros unsafe for the next use.

One difference remains. `a[k]` with a string `k` that is not a constant reports "attempt
to index a string value", but the same access through a metatable reports "attempt to
incorrectly index a table value". Both are errors that `pcall` catches.

#### Tests

`tests/language/bug6_array_metamethods.lua`, which `tests/run_tests.sh` runs with the JIT
disabled and with `ravi.auto(true,1)`. For `integer[]` and `number[]` arrays, dynamic,
fixed-size and slices, it:

- compares each lookup and assignment through one to three metatables with the direct
  form, for valid, out-of-bounds and wrongly typed keys and values (6,720 assignments);
- checks that the array's own `__index` and `__newindex` are not called;
- checks short and long string keys, method calls and `os.time`;
- appends through `__newindex`;
- checks that ordinary metatable chains still work;
- in builds with `ltests`, calls `lua_getfield` and `lua_setfield` directly on an array.

It crashes without the fix. With the fix it passes on Linux in Release, Debug with the
address sanitizer, and Debug with `ltests`, and on Windows in Release. Field and method
lookups through `__index` take the same time as before.

### Bug-7 #330 P1 — Deferred functions run with an inconsistent call stack during coroutine error recovery

Found 2026-12-26 at commit `2f109c52` while updating the Lua 5.3 defer patch for #298.

Status: fixed.

Location: `src/ldo.c`, `recover`.

When an error is raised inside `pcall` or `xpcall` in a coroutine that can yield, `recover`
completes the work of `luaD_pcall`. The example below yields first, but the bug does not
depend on that: it also crashes without the call to `coroutine.yield`. `recover` calls `luaF_close`, which
runs the deferred functions, before it sets `L->ci` to the call that is being
recovered. The deferred functions therefore run while the calls that failed are still
in the list of active calls, although their part of the stack is being reused.
`luaD_pcall` restores `L->ci`, `L->allowhook` and `L->nny` before it calls `luaF_close`.

This is the difference between the two paths that Bug-1 (#267) asked to be audited. The
fix for Bug-1 reloads `oldtop` but does not change the order. GC-5 (#318) is the same kind
of fault in `close_state`.

```lua
local co = coroutine.create(function()
  local ok, err = pcall(function()
    local function deep(n)
      local a, b, c, d, e, f, g = 1, 2, 3, 4, 5, 6, 7
      defer local z = {}; collectgarbage(); print("defer", n, #debug.traceback() > 0) end
      if n == 0 then coroutine.yield('ready'); error('original') end
      deep(n - 1)
      return a
    end
    deep(5)
  end)
  print(ok, err)
end)
print(coroutine.resume(co))
print(coroutine.resume(co))
```

Expected: `true ready`, six `defer` lines ending in `true`, then `false` with the
original error, and `true`.

Actual, on Linux x64: Release prints one `defer` line and ends with a segmentation
fault, in the interpreter, with the JIT available, and with `ravi.auto(true,1)`. Debug
fails the assertion in `lua_getinfo` (`src/ldebug.c`, line 350) that the active call is
a function.

Upstream: `171dcd7d`, "'recover' finish of 'luaD_pcall' should follow the original", first
released in Lua 5.4.2.

#### Fix

`recover` in `src/ldo.c` now restores the state of the protected call before it closes
the upvalues, in the same order as `luaD_pcall`:

```c
  oldtop = restorestack(L, ci->extra);
  L->ci = ci;
  L->allowhook = getoah(ci->callstatus);  /* restore original 'allowhook' */
  L->nny = 0;  /* should be zero to be yieldable */
#ifdef RAVI_DEFER_STATEMENT
  luaF_close(L, oldtop, status);
  oldtop = restorestack(L, ci->extra);  /* deferred calls may reallocate stack */
```

Three existing statements move up; nothing else changes. The code is derived from Lua 5.3.
The order is the same as in the upstream fix. Upstream also assigns the result of `luaF_close`
to `status`. That is not needed here: when `status` is an error, Ravi's `luaF_close` returns it
unchanged, because an error in a deferred function does not replace the original error.

- The calls above `ci` have failed and are never resumed. The deferred functions are found
  through the list of open upvalues, not through the call list.
- `ci` is the call to `pcall` or `xpcall`, which is still active, so the call list is valid
  while the deferred functions run. If the stack is reallocated, `correctstack` corrects
  the calls that can be reached from `L->ci`, and `ci` is one of them.
- Hooks are enabled again, if they were before the call, while the deferred functions run.
  `luaD_pcall` does the same.
- Deferred functions still cannot yield, because they are called with `luaD_callnoyield`.
- Without `RAVI_DEFER_STATEMENT`, `luaF_close` calls no Lua code and does not use these
  fields, so the order does not matter.

The same change is in the `defer` patch for Lua 5.3 (#298).

#### Tests

A regression test in `tests/language/defer_tests.ravi`, which `tests/run_tests.sh` runs with
the JIT disabled and enabled. The deferred functions run the collector and inspect the call
stack, with and without raising an error of their own. Without the fix the test crashes in
both modes.

### Bug-8 #331 P3 — Some run-time errors report the wrong line number

Found 2026-12-27 at commit `914eb2f0` while checking the open entries in the bug lists.

Status: fixed in `src/lvm.c` and `src/ravi_jitshared.c`. The
description below refers to the code before the fix.

Location: `src/lvm.c`, `luaV_execute`. JIT-compiled bytecode has the same fault, in
`src/ravi_jitshared.c`; see below.

Many errors raised by the VM itself are reported at line 0, or at the line of an earlier
operation. Here the error is on line 5:

```lua
local function f(a, b)
  local s = tostring(a)
  s = s .. "!"

  return a // b
end
print(pcall(f, 1, 0))
-- expected: line 5     actual: line 3, "attempt to divide by zero"
```

If nothing earlier in the function has recorded a position, the line is 0. Here the error is
on line 3:

```lua
local t = table.intarray(3, 1)
local function g(i)
  return t[i]
end
print(pcall(g, 9))
-- expected: line 3     actual: line 0, "array out of bounds"
```

`debug.traceback` shows the same wrong line. Lua 5.3 reports the right line for the first
example.

**Cause.** `luaG_runerror` finds the line from `ci->u.l.savedpc`. Lua 5.3 advances
`savedpc` as it fetches each instruction. Ravi keeps the position in the local variable `pc`,
since `0eb44641` (2017-11-05), and copies it to `savedpc` only in `savepc`, which `Protect`
calls. These operations can raise an error without doing that, so `savedpc` still has the value from
the last operation that did.

Affected, tested with `ravi.jit(false)` and `ravi.auto(true,1)`:

| Operation that fails | Interpreter | JIT |
| --- | --- | --- |
| Integer `// 0` and `% 0` | wrong | right |
| Array index out of bounds, or wrong type of value stored, with an array that has no type annotation | wrong | right |
| The same with an `integer[]` or `number[]` variable | wrong | wrong |
| Value of the wrong type in a typed local declaration or assignment, or a cast such as `@integer(x)` | wrong | wrong |
| Value of the wrong type assigned to a typed upvalue | wrong | wrong |
| Value of the wrong type in an array constructor | right | wrong |
| Limit, step or initial value of a numeric `for` that is not a number | right | wrong |
| Arithmetic, comparison, concatenation, index or call on a value that does not support it | right | right |

The typed locals tested were `integer`, `number`, `table`, `integer[]`, `string` and
`closure`. The typed upvalues were `integer`, `number` and `table`.

**JIT.** The generated code has to store `savedpc` itself, with `emit_update_savedpc`. The
checks that jump to `Lraise_error` do not do this, so the line is that of an earlier operation. For
example, this reports line 3 instead of 5, both interpreted and compiled:

```lua
local t = table.intarray(3, 1)
local function g(x)
  local s = tostring(x)

  local n: integer = x
  return n
end
print(pcall(g, 1.5))
```

The line of a function is also wrong while it runs deferred functions or a finalizer. Here the
deferred function sees line 3 of `f` instead of line 6, both interpreted and compiled:

```lua
local function f(x)
  defer print(debug.getinfo(2, 'l').currentline) end
  tostring(x)

  local y = x
  return
end
f(1)
```

With a finalizer that runs while a table is created, only JIT-compiled code is wrong.

#### Lua 5.4 and 5.5

Ravi's local `pc` was taken from Lua 5.4 while that was being developed. Lua 5.4.0 to 5.4.4 had
the same bug for `%` and `//`. It was fixed in `02bab9fc`, "Bug: Wrong line in error message
for arith. errors" (2023-02-08), first released in 5.4.5, by saving the position before these
operations. Lua 5.4 and 5.5 save the position separately in each operation that can raise an
error, including before variables are closed. The typed operations exist only in Ravi, so there is no
upstream fix for them.

`5ab6a575`, "Bug: Wrong line number for function calls" (2023-08-23), is a different bug, in
the parser. When a call is written over several lines, Lua 5.3 and Ravi report the line where
the expression starts, and Lua 5.5 the line of the opening parenthesis. It is not part of
this fix.

#### Fix

**Interpreter.** As in Lua 5.3, the position is now saved for every instruction. In
`src/lvm.c`, each of the three versions of `vmfetch` has one more line:

```c
  i = *(pc++); \
  savepc(L);  /* so that errors report the correct line */ \
```

- This covers every operation, including ones added later. It also corrects the line seen by
  deferred functions.
- The local `pc` stays, so no other code changes. The existing calls to `savepc` and `Protect`
  store the same value again, which does no harm.
- `vmfetch` is derived from Lua 5.3 and 5.4.

The alternative is to do as Lua 5.4 does and save the position only in the operations that can
raise an error. This was also tried. It gives the same results, but changes about 70 lines in
`lvm.c` and `ltable.h`, and any operation that is missed is wrong again.

**JIT.** In `src/ravi_jitshared.c`, compiled code still saves the position only when it is needed:

- A new function, `emit_raise_error(fn, errorcode, pc)`, replaces the repeated code that sets
  `error_code` and jumps to `Lraise_error`. It also sets a new variable, `error_pc`. At
  `Lraise_error`, the position is saved before the error is raised:

```c
ci->u.l.savedpc = &cl->p->code[error_pc+1];
```

- `emit_update_savedpc` is now called before the functions that can raise an error or call other
  Lua code, where this was missing: `raviH_set_int` and `raviH_set_float` (reached only when
  the index is outside the array), `raviV_op_setupval*`, `raviV_op_setlist`,
  `raviV_op_vararg`, `raviV_raise_error_with_info`, `luaF_close`, and the functions that create
  tables, arrays and closures.

Functions compiled by the new compiler have no bytecode, so they have no line numbers
(`?:-1:`). This does not change.

Interpreter speed: on Linux, no loop that was timed became slower, and some were faster. On
Windows, loops with integer arithmetic, array access, table access or typed locals took about
10% to 13% longer. Division, calls and closures changed little. JIT speed, measured on Linux:
within 5%, except that declaring typed locals became faster.

#### Tests

`tests/language/bug8_error_lines.lua`, which `tests/run_tests.sh` runs with the JIT disabled
and with `ravi.auto(true,1)`. It checks the line and the text of the message for 54 operations
that fail, covering the table above, with nothing earlier in the function, after a call, and
after a loop. It also checks the line seen by deferred functions, at the end of a function and
of a block, and by a finalizer.

Without the fix, more than 170 checks fail in each mode. With it, the test passes on Linux in
Release, Debug with the address sanitizer, and Debug with `ltests`, and on Windows in Release.

### Bug-9 #333 P1 — A cast to `number` or `integer` changes the variable that is cast

Found 2026-12-27 at commit `e86f47fd` while designing the fixes for #291 and #328.

Status: fixed. The description below refers to the code before the fix.

Location: `src/lcode.c`, `code_type_assertion`; `OP_RAVI_TOFLT` and `OP_RAVI_TOINT` in `src/lvm.c`. JIT-compiled bytecode has the same fault.

```lua
local x: integer = 5
local y = @number x
return x + 1
-- expected: 6     actual: 4617315517961601025
```

The same happens to a function parameter, and with `@integer` of a `number` variable: with `local x: number = 5.0`, after `local y = @integer x`, `x + 1.0` is
1.0 instead of 6.0.

**Cause.** The cast is generated for the register that holds the operand. If the operand is a local variable, that is the variable itself, and the
instruction converts the value in place. The compiler still treats the variable as an `integer`, and generates instructions that do not check the type, so
they read the bits of the float as an integer.

A variable without a type is changed as well: after `@number x`, an `x` of 5 is 5.0. This does not lead to a wrong number, as such code checks the type, but
`math.type(x)` and the output of `print(x)` change.

An assignment to a typed variable has the same effect on the variable that is assigned: with `x` an `integer` and `y` a variable without a type that holds 2.0,
`x = y` changes `y` to 2. The code is in `check_valid_store`.

The new compiler does not have the fault for variables of type `integer` (#291), but it also converts variables without a type in place.

**Fix.**

- `code_type_assertion`: if the operand of `@number` or `@integer` is a local variable, it generates `OP_RAVI_MOVEF` or `OP_RAVI_MOVEI` to a new register, instead of
  `OP_RAVI_TOFLT` or `OP_RAVI_TOINT`. These instructions exist already, and check and convert the value while they copy it. There are no extra instructions, and
  `local c: integer = @integer a` needs one less. A value in a temporary register is still converted in place.
- `check_valid_store`: if a local variable without a type is assigned to an `integer` or `number` variable, it does not generate `OP_RAVI_TOINT` or `OP_RAVI_TOFLT`. The
  assignment itself is already an `OP_RAVI_MOVEI` or `OP_RAVI_MOVEF`, so there is one instruction less.
- New compiler, `linearize_unary_operator` in `ravicomp/src/linearizer.c`: a cast of any variable uses `MOVfi` or `MOVif`, as #291 does for integers. This
  replaces the copy that was made for upvalues.

The error for a failed cast of a local variable in interpreted code starts with `MOVEI:` or `MOVEF:`, where it was `TOINT:` or `TOFLT:`. The rest of the text is the same.

**Results.**

- 48 snippets with casts and assignments were run in the interpreter and with the bytecode JIT. All that Ravi accepts now give the right result in both. Before, 26
  changed the source variable.
- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN), with the JIT disabled and enabled, and fails without the fix.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.
- Tests 66 and 67 in `tests/language/ravi_tests1.ravi` list the exact bytecode, which included the conversion in place. The lists were updated to
  `MOVEI` and `MOVEF` for casts of local variables. The results that these tests check did not change.
- Five expected files of `test_codegen.lua` change: a `TOINT` or `TOFLT` and a `MOV` become one `MOVfi` or `MOVif`.

**Tests.** `tests/language/bug9_casts.lua`, run by `tests/run_tests.sh` with the JIT disabled and enabled, and more cases in
`tests/comptests/inputs/114_casts.lua` for the new compiler.

### Bug-10 #334 P1 — Casts and typed assignments of `and` / `or` expressions check only the last operand

Found 2026-12-27 at commit `fa8a846d` while designing the fix for Bug-9.

Status: fixed. The description below refers to the code before the fix.

Location: `src/lcode.c`, `code_type_assertion` and `check_valid_store`; `src/lparser.c`, `ravi_typecheck`.

```lua
local function f(a, b)
  local x: integer[] = @integer[](a or b)
  return x[1]
end
f(5, nil)
-- expected: an error     actual: crash
```

With numbers the result is wrong:

```lua
local function f(a, b)
  local x: integer = 1
  x = a or b
  return x + 1
end
print(f(2.0, 3))
-- expected: 3     actual: 4611686018427387905
```

A declaration of an array with a default value is affected too:

```lua
local function f(a)
  local x: integer[] = a or {3}
  return x[1]
end
f(5)
-- expected: an error     actual: crash
```

`@integer`, `@number`, `@string` and `@table` casts are affected in the same way. A string in place of the number gives a memory address.

**Cause.** In `a or b`, the code for `a` jumps past the code for `b`, to a place that is filled in later. The type check is generated right after `b`, before that place, so
it is skipped if the value is that of `a`. The value then has the wrong type, in a register that the rest of the code treats as typed.

In the declaration, the parser changes the instruction that creates the table into one that creates an array, and generates no check, as an array does not need one.
The value of `a` is not checked at all.

The new compiler checks both operands. Other declarations, and assignments to a typed upvalue, are not affected in the interpreter, as the value is put in a
register first.

**Fix.** Put the value of the whole expression in a register, with `luaK_exp2anyreg`, before the check is generated. The jumps then lead to the check.

- `code_type_assertion`: do this first, if the operand has pending jumps. A cast to an array type then does not change the instruction of a table constructor in
  the last operand, as the value may be that of another operand. The cast fails at run time if the value is a table, as it does in the new compiler.
- `check_valid_store`: do this if the variable has a type, and the value of the last operand is in a register or has an unknown type. The existing `MOVEI`, `MOVEF`
  and similar instructions then check the value. Such an assignment can need one more instruction, also if the types of the operands are known.
- `ravi_typecheck`: after the table constructor was changed into an array constructor, put the value in a register and check that it is an array.

Expressions without `and` or `or` generate the same code as before.

**Changes in what is accepted.** `@integer(a or 10)`, used as the value of an `integer` declaration, `@number(a or 1)` and `@string(a or "x")` were rejected at
compile time, and are now accepted and checked at run time. `x = a or 10`, with `x` an `integer`, is still rejected.

**Results.**

- 45 functions with casts, assignments and declarations were run with 17 pairs of arguments each. The interpreter and the bytecode JIT now give the same results, and
  no call crashes. Where the new compiler accepts the same code the results agree, except that it rejects a table constructor as a default value for an array,
  when that value is used. This difference is not new.
- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN), with the JIT disabled and enabled, and fails without the fix.
- `ravi_tests1.ravi`, `ravi_errors.ravi` and `test_codegen.lua` pass without changes.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.

**Tests.** `tests/language/bug10_and_or_types.lua`, run by `tests/run_tests.sh` with the JIT disabled and enabled.

### Bug-11 #337 P1 — An expression of known type used as a condition overwrites a local variable

Found 2026-12-27 at commit `cdcfd6ea`. It is older than the fixes for Bug-9 and Bug-10.

Status: fixed. The description below refers to the code before the fix.

Location: `src/lcode.c`, `luaK_goiftrue` and `luaK_goiffalse`; used by `if`, `while`, `repeat ... until`, `and` and `or`. JIT-compiled bytecode has the same fault.

```lua
local x: integer = 5
if x + 1 then
  return x
end
-- expected: 5     actual: 6
```

The variable that is overwritten is the first local variable of the function, whatever its type. If it is an array, Ravi crashes:

```lua
local a: integer[], x: integer = {7}, 5
if x + 1 then
  return a[1]
end
-- expected: 7     actual: crash
```

Plain Lua code, without type annotations, is affected as well, in a second way:

```lua
local a = {} and 5
return a
-- expected: 5     actual: the table
```

```lua
if {} then
  local y = 5
  return y
end
-- expected: 5     actual: the table
```

The same happens in lists: `f({} and 5)` passes two arguments, the table and 5. Function expressions and calls with a cast, such as `@integer f()`, behave like
the table constructor.

**Cause.** A value of type `integer` or `number` is always true, so Ravi omits the test and the jump. The instruction that calculates the value was already
generated, but its target register is normally set when the test is generated. It keeps its initial value, register 0, which is the first local variable.

Lua omits the test only for constants, for which there is no instruction. The check of the type was added in Ravi. `luaK_goiffalse` has the same check, for
values that are always false: `(not (x + 1)) or 9` sets the first local variable to `false`.

In the second case the value is already in a temporary register. That register is normally released when the test is generated. As it is not, the next
value goes into the register after it, while the parser expects the value, or the new local variable, in the first one.

The new compiler does not have this fault, but does not compile such conditions, see Bug-33 in `COMPILER_ISSUES.md`.

**Fix.** When the type decides the condition, still omit the test and the jump, but finish the expression as `jumponcond` does: give the instruction a
target register, then release the register. Both functions call a new helper in place of `pc = NO_JUMP`, in the branches added by Ravi only:

```c
static int omitjump (FuncState *fs, expdesc *e) {
  discharge2anyreg(fs, e);
  freeexp(fs, e);
  return NO_JUMP;
}
```

- The value is still calculated, as this can raise an error (`if x // 0 then`) or call a function.
- `discharge2anyreg` does nothing if the value is already in a register, and `freeexp` does not release the register of a local variable.
- The branches for constants, which come from Lua, do not change. Conditions that can be both true and false generate the same code as before.
- The JIT compiles the corrected bytecode and needs no change.

The alternative is to remove the check of the type, so that the test is always generated as in Lua. That is also correct, but adds two instructions to such conditions.

**Results.**

- 20,000 random programs with three statements each, using `and`, `or`, `not`, casts, calls and table constructors in conditions, assignments, arguments and
  `return`, give the same output as Lua 5.3.6 does with the type annotations removed. The first 5,247 were also run with the JIT enabled, with the same output.
  Without the fix, 40 of the first 84 programs give a wrong result, and Ravi then crashes.
- The same programs run in the interpreter on Linux in Debug/ASAN with no ASAN reports.
- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN), with the JIT disabled and enabled, and fails without the fix.
- `ravi_tests1.ravi`, which compares generated bytecode, passes without changes.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.

**Tests.** `tests/language/bug11_conditions.lua`, run by `tests/run_tests.sh` with the JIT disabled and enabled.

### Bug-12 #338 P2 — A `for` loop bound that starts with `#` must have an integer value

Found 2026-12-28 at commit `a5c013bf`, while running [Luvi](https://github.com/luvit/luvi) with Ravi. The fault dates from commit `64a6a237` (2018, issue #146).

Status: fixed in commit `89c52090`. The description refers to the code before the fix.

Location: `src/lparser.c`, `exp1`, called by `fornum`. JIT-compiled bytecode has the same fault.

```lua
local t = {1, 2, 3}
local n = 0
for i = 1, #t / 2 do n = n + 1 end
return n
-- expected: 1     actual: error "TOINT: integer expected"
```

This is plain Lua code, without type annotations. It fails only when the value has a fractional part, so the same loop works for a table with 4 elements.
In Luvi the loop reverses a list, in `luvipath.lua`: `for idx = 1, #parts / 2 do`.

The start value, the limit and the step are all affected. With `t = {1, 2, 3}`:

| Loop | Lua 5.3 | Ravi |
| --- | --- | --- |
| `for i = 1, #t / 2` | 1 | error |
| `for i = 1, #t * 0.5` | 1 | error |
| `for i = 1, #t + 0.5` | 1, 2, 3 | error |
| `for i = 1, #t * math.huge` | 1, 2, 3, ... | error |
| `for i = 1, #t and 2.5` | 1, 2 | error |
| `for i = #t / 2, 3` | 1.5, 2.5 | error |
| `for i = 1, 4, #t / 2` | 1, 2.5, 4 | error |
| `for i = 1, (#t) / 2` | 1 | 1 |

- The operand can also be a string or an `integer[]`.
- `for i = 1, #x` fails if the `__len` metamethod of `x` returns a value such as 2.5.
- There is no error if the value is a float without a fractional part, but the type of the loop variable can be wrong: in `for i = #t * 1.0, 1, -1` it is
  an integer, and a float in Lua.

**Cause.** `exp1` parses one bound. If its first token is `#`, it assumes that the bound is an integer:

```c
  if (ls->t.token == '#')
    expect_int = 1;
  expr(ls, &e);
  ...
  if (expect_int && e.ravi_type_map != RAVI_TM_INTEGER) {
    luaK_codeABC(ls->fs, OP_RAVI_TOINT, reg, 0, 0);
    info->type_map = RAVI_TM_INTEGER;
  }
```

The intention was to optimize loops such as `for i = 1, #t`, where the type of `#t` is not known because of `__len`. But the test looks at the first token only,
while `expr` parses the whole expression, of which `#t` can be just the first operand. `OP_RAVI_TOINT` then raises an error if the value is not integral, and
converts it to an integer otherwise. In `(#t) / 2` the first token is `(`, so the loop is compiled as in Lua.

**Related.** These are separate from this bug, but the loops above reach them once it is fixed.

- (Bug-4 in `BYTECODE_JIT_ISSUES.md`, #339, since fixed) In JIT-compiled bytecode a loop with integer start and step but a float limit gives float loop variables: `for i = 1, 1.5` gives `1.0`, while the interpreter
  and Lua give `1`. `emit_op_forprep` in `src/ravi_jitshared.c` uses an integer loop only if the limit is an integer too. Lua rounds a float limit instead.
  The fix makes this visible in some loops that used to work: if the limit is `#t / 2` and has an integral value, `OP_RAVI_TOINT` used to convert it, and the
  loop variable was an integer. Now `for i = 5, #t / 2, -1` gives `5.0`, `4.0`, ... in JIT-compiled bytecode, as `for i = 5, (#t) / 2, -1` always did. This
  affects loops that use `OP_FORPREP`, that is, where the step is not a positive constant or the type of the start value is not known.
- The new compiler also raises "integer expected" for the example. It does not support float bounds in any `for` loop, see `COMPILER_ISSUES.md`.

**Fix.** The common loop is `for i = 1, #t`, and it must remain a specialised loop: as a generic loop, a JIT-compiled loop that reads a `number[]` takes about 2.5
times as long. So `#` still has a special meaning in the limit, but no longer in the start and step.

1. Limit: if the start and step are integers, the loop is an integer loop in Lua whatever the limit is, and a limit that is not an integer is rounded. So
   `exp1` still treats a limit that starts with `#` as an integer, but no longer generates `OP_RAVI_TOINT`. Instead `OP_RAVI_FORPREP_I1` and
   `OP_RAVI_FORPREP_IP` check the type of the limit, and if it is not an integer round it with `luaV_forlimit`, as `OP_FORPREP` does. This happens once, when
   the loop is entered. `OP_RAVI_FORLOOP_I1` and `OP_RAVI_FORLOOP_IP` do not change. If the step is not a positive constant these instructions are not used, so
   the limit has the type of the expression, and the type of the loop variable is not known when compiling unless that is an integer.
2. Start and step: these cannot be rounded, as a float gives a float loop. `exp1` no longer generates `OP_RAVI_TOINT`; the type is the type of the expression.
3. JIT: `emit_op_iforprep` in `src/ravi_jitshared.c` generates the same check of the limit.

In the interpreter the rounding is in a separate function that is not inlined, `forprep_limit` in `src/lvm.c`. With the same code
inside `luaV_execute`, a benchmark of a prototype was about 15%
slower with MSVC, including loops whose bytecode does not change.

Consequences:

- No new opcodes, but the bytecode of loops with `#` in a bound changes, so expected files that contain `TOINT` for such a loop may change.
- A limit that is not a number raises "'for' limit must be a number" in the interpreter, as in Lua, in place of "TOINT: integer expected".
- `for i = #t, 1, -1` is now a generic loop, unless `t` has a type for which `#t` is known to be an integer. In a loop that reads a `number[]`, using the length
  of a table without a type annotation, this took about 10% longer in the interpreter and 15% to 80% longer in JIT-compiled code. If `t` itself is read there was
  no loss. `for i = @integer #t, 1, -1` gives an integer loop.

Results on Windows (MSVC) and Linux (Debian 13, gcc 14.2), Release builds:

- `tests/run_tests.sh`: all the tests in it pass, including the Lua 5.3 tests and `test_codegen.lua`. No expected files changed.
- 2873 combinations of start, limit and step were compared with Lua 5.3, for tables with 3 and with 4 elements. The interpreter gives the same values and types
  for all of them. In JIT-compiled bytecode the remaining differences are in loops that use `OP_FORPREP`: a float limit, described under "Related" above,
  including a limit that is NaN with a negative step, and a limit that is a string, which is an error.
- Speed of `for i = 1, #t` in JIT-compiled code: the time varies by 10% or more with the position of the code in memory, and there is no difference beyond that.
- Speed of the interpreter: no significant change with MSVC. With gcc, `for i = 1, #t` takes the same time or up to 17% less, but generic loops with a negative
  step take about 20% to 40% longer, although neither their bytecode nor the code of `OP_FORLOOP` changes. The cause is the placement of the code by gcc: the
  code before the fix becomes as slow if it is compiled with `-falign-labels=32`, and with that option there is little difference between the two.

**Tests.** `tests/language/bug12_for_length.lua`, run by `tests/run_tests.sh` with the JIT disabled and enabled.

## GC and upvalue assessment

The implementation is a hybrid, not an unchanged Lua 5.4 collector:

- `UpVal` has a reference count and is not independently managed as a normal
  Lua 5.4 GC object. Closures decrement references when freed; unreferenced open
  upvalues remain owned by the thread until closed.
- `traverseLclosure`, `remarkupvals`, and `traversethread` mark captured values;
  threads additionally mark values referenced by their open-upvalue lists.
- Closed-upvalue writes use `luaC_upvalbarrier_`, which conservatively marks the
  assigned object while maintaining the invariant and promotes young targets to
  `G_OLD0`. This is essential because an upvalue does not have its own GC color
  and may be shared by multiple closures.
- Defer entries use the open-upvalue list with flags and zero closure references.
  `luaF_close` removes/frees the entry before calling it, preventing that same
  entry from being invoked again during error unwinding. Ordinary captured values
  are moved to closed storage and passed through the upvalue barrier.
- Slice parents are explicitly retained; numeric element storage is not scanned.

Focused checks passed in both incremental and generational modes: repeated
closed-upvalue replacement with newly allocated nested tables; captured values
surviving abandonment of suspended coroutines; slices surviving collection of
their original variable; and a stripped bytecode round trip with a typed upvalue.
These checks did not reveal an additional GC defect. They are not exhaustive
verification of generational invariants, allocation failure, finalizers or every
collector transition. The confirmed defer crash is stack relocation, not evidence
that reference counting itself must be replaced.

## Standalone defer patch migration

**Status: done.** Both ports are complete and tested:
`patches/defer_statement_patch_for_Lua_5_4_9.patch` and
`patches/defer_statement_patch_for_Lua_5_5_1.patch`. See `patches/README.md`. The assessment below
was made before the ports.

The current targets are Lua 5.4.9 (final 5.4 release) and Lua 5.5.1, per the
[official version history](https://www.lua.org/versions.html). Both tags exist in
the local Lua repository. Its checkout was left at v5.3.6; patch checks used
separate exported source directories.

The latest supplied patch, `patches/defer_statement_patch_for_Lua_5_4_4.patch`,
does **not** apply cleanly to either target:

| Target | `git apply --check --verbose` result | Assessment |
| --- | --- | --- |
| 5.4.9 | Rejected changes in lfunc.c, lapi.c and lfunc.h; other files accepted, some with offsets | A relatively contained manual port appears feasible. |
| 5.5.1 | Rejected changes in lexer, parser, VM, opcode tables, lfunc and lapi | Feasible in principle, but requires an explicit source port and semantic testing. |

Patch application alone would not validate either port. Even accepted hunks can
contain obsolete code. In particular, current stack fields use relocatable
representations such as `L->top.p` and `L->tbclist.p`; the patch's inserted helper
still uses raw `L->top` arithmetic.

Preserve the target's native to-be-closed list and closing machinery. There is
no need to transplant Ravi's reference-counted upvalue scheme into current Lua.
Port the defer syntax, anonymous closure creation, marker/opcode and closing
dispatch onto that infrastructure. Account for these details:

1. Keep native close-list removal before invocation, stack relocation handling,
   protected closing, return handling and coroutine closing behavior.
2. Lua 5.5's `prepcallclosemth` uses a null error pointer on ordinary closing;
   the old deferred-call helper unconditionally dereferences its error argument.
   Define whether defer retains an explicit nil argument and handle null safely.
3. The old helper deliberately uses `luaD_callnoyield` and ignores native `yy`.
   Preserve that policy explicitly or implement yielding with the target's
   continuation machinery; do not change it accidentally while rebasing.
4. The old patch registers a defer slot before creating its closure, without
   initializing the slot to nil. Ravi's current opcode does initialize it.
   Carry that initialization into the port so allocation failure cannot expose
   a stale function value to the close dispatcher.
5. Update all opcode metadata/jump tables and every native caller of
   `luaF_newtbcupval`, including C API and generic-for paths. Preserve ordinary
   `<close>` behavior alongside defer. Review parser register allocation around
   compile-time constants and newer 5.5 syntax rather than trusting hunk offsets.
6. Test mixed `<close>`/defer LIFO order, errors in multiple handlers, early
   returns, tail calls, break/goto/repeat exits, yield/resume/error recovery,
   explicit coroutine close, stack growth, allocation failure and binary chunks.

This was a feasibility assessment. The completed ports follow the points above, except that they
create the closure before registering it, so point 4 does not arise.

## Validation and artifacts

Fresh build: `build/interpreter-review/Release/ravi_s.exe`, configured with
`NO_JIT=ON`, `RAVICOMP=OFF`, `ASAN=OFF`, `COMPUTED_GOTO=OFF`, `STATIC_BUILD=ON`.
The `ravi_s` target was used throughout. CMake's `LTESTS=OFF` option does not
propagate to that static target; its version banner still reports ltests/assertions.
No sanitizer coverage is claimed.

Passed unchanged: `ravi_tests1.ravi`, `ravi_tests2.ravi`, `ravi_tests3.ravi`,
`ravi_errors.ravi`, `defer_tests.ravi`.
`basics.lua` and `bitwise_tests.lua` stop at assertions that `ravi.compile`
succeeds, which is incompatible with this no-JIT build; their remaining tests
were not executed.

Reproducers and logs are in `build/interpreter-review/`: `probes.ravi` reproduces
all four findings (and intentionally crashes last); `gc-probes.ravi` contains the
passing GC checks. Existing untracked user files were left unchanged.
