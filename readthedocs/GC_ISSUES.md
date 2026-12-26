# Ravi garbage collector issues

Tested 2026-12-25 at commit `46c15df4fe8dad96589380cff094308f7e300946`.
Scope: Ravi's collector (`src/lgc.c`) and the code that must cooperate with it
(write barriers, object anchoring, finalizers, state closing), compared with the
Lua 5.5 development sources at commit `febad3d2`. No implementation files were
changed during the original investigation. Fixes are designed separately for each
issue and are recorded under the issue concerned.

## Method

- Compared `lgc.c` function by function, then checked Ravi against the GC-related
  fixes in the Lua git history. Commit ids under "Upstream" are from that repository.
- Built `ravi_s` on Windows x64 with MSVC and `NO_JIT=ON`, `RAVICOMP=OFF`, in two
  configurations: Debug with ASAN and the `ltests` assertions, and Release with
  `NO_LUA_DEBUG`. JIT builds were not tested.
- Ran the reproducers on both builds and, where the script is compatible, on Lua 5.5.

Ravi's default mode is incremental. Issues marked "generational" need
`collectgarbage("generational")`.

Priorities: P1 = memory unsafety; P2 = crash or wrong behaviour in edge cases;
P3 = minor. Ids use the prefix `GC-` to keep them distinct from the numbering in
the other issue documents.

## Summary

| Id   | Pri | Issue | Mode | Status |
|------|-----|---|---|--------|
| GC-1 #314 | P1 | Value captured from an abandoned coroutine is freed while still in use | Generational | Fixed |
| GC-2 #315 | P1 | New metatable of an all-weak table is freed while still in use | Incremental | Fixed |
| GC-3 #316 | P1 | `__newindex` assignment applies the write barrier to the wrong table | Both | Fixed |
| GC-4 #317 | P1 | Loading a binary chunk through a reader function uses freed strings | Both | Fixed |
| GC-5 #318 | P2 | `os.exit(true, true)` crashes with active `defer` blocks and a pending finalizer | Both | Fixed |
| GC-6 #319 | P2 | A finalizer can close a file while it is being read | Both | Fixed |
| GC-7 #320 | P2 | A finalizer that runs near the C stack limit is lost | Both | Fixed |
| GC-8 #321 | P2 | Loading binary chunks never runs the collector | Both | Fixed |
| GC-9 #322 | P3 | The upvalue barrier ages objects in incremental mode | Incremental | Open |

## Findings

### GC-1 P1 — Value captured from an abandoned coroutine is freed while still in use

Location: `src/lgc.c`, `remarkupvals` (line 453); the upvalue is later closed by
`luaE_freethread` through `luaF_close`.

A closure that outlives a suspended coroutine can return a freed object:

```lua
local function mk()
  local cell
  return function(f) cell = f end, function() return cell end
end
local set, get = mk()
collectgarbage()
collectgarbage("generational")
local function step() collectgarbage("step", 0) end
local function clean() local a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p end  -- clear stale stack slots
local H = {}
local function start()
  H.co = coroutine.create(function()
    local x
    set(function() return x end)
    coroutine.yield()
    x = {"alive"}
    coroutine.yield()
  end)
  coroutine.resume(H.co)
end
local function abandon() coroutine.resume(H.co); H.co = nil end
start(); clean(); step()
abandon(); clean(); step(); step()
local junk = {}
for i = 1, 200 do junk[i] = {i} end
local v = get()()
assert(type(v) == "table" and v[1] == "alive")
```

Expected: the assertion holds, as it does in Lua 5.5. Actual: Release fails the
assertion because `v` is now an unrelated object; Debug reports a
heap-use-after-free.

Cause:

1. Storing the closure in a closed upvalue promotes it to `G_OLD0`, so it ages one
   cycle ahead of the coroutine that created it.
2. In the cycle in which the coroutine dies, the closure becomes `G_OLD`. The new
   value of `x` is marked, but only advances to `G_SURVIVAL`.
3. The coroutine is freed during the sweep, which closes the upvalue. Barriers do
   nothing during a sweep, so the value is not promoted.
4. The next minor collection does not visit the old closure. Nothing else refers
   to the value, so it is freed.

`debug.upvaluejoin` reaches the same state more directly, by joining an old closure
to an open upvalue of a coroutine that is then abandoned:

```lua
local function mkf() local u; return function() return u end end
local f1 = mkf()
collectgarbage()
collectgarbage("generational")
local function step() collectgarbage("step", 0) end
local function clean() local a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p end
local function go()
  local co = coroutine.create(function()
    local x = {"alive"}
    debug.upvaluejoin(f1, 1, function() return x end, 1)
    coroutine.yield()
  end)
  coroutine.resume(co)
end
go(); clean(); step(); step(); step()
local junk = {}
for i = 1, 200 do junk[i] = {i} end
local v = f1()
assert(type(v) == "table" and v[1] == "alive")
```

The second script crashes with an access violation in Release, reports a
heap-use-after-free in Debug, and passes on Lua 5.5.

Upstream: no corresponding fix. In Lua 5.4 and later an upvalue is a collectable
object with its own age, which carries the value through this transition. Ravi's
reference-counted upvalues have no age. The generational coroutine check described
in `INTERPRETER_REVIEW.md` did not cover this sequence.

#### Fix

Status: fixed.

The change is confined to `remarkupvals` in `src/lgc.c`. This is the last point at
which a barrier can still act: it runs in the atomic phase, before the sweep that
frees the coroutine and closes its upvalues. It already visits every unmarked thread
that has open upvalues.

In generational mode, each open upvalue of an unmarked thread is treated as
if its value were being stored in a closed upvalue:

1. If the upvalue is referenced by a closure (`refcount > 0`) and its value is
   collectable, mark the value.
2. If the value is not already old, set its age to `G_OLD0`.

```c
for (uv = thread->openupval; uv != NULL; uv = uv->u.open.next) {
  work++;
  if (g->gckind == KGC_GEN) {
    if (uv->refcount > 0 && iscollectable(uv->v)) {
      GCObject *o = gcvalue(uv->v);
      markobject(g, o);
      if (!isold(o))
        setage(o, G_OLD0);  /* closure may be old */
    }
    uv->u.open.touched = 0;
  }
  else if (uv->u.open.touched) {
    markvalue(g, uv->v);  /* remark upvalue's value */
    uv->u.open.touched = 0;
  }
}
```

Why this is sufficient:

- It is the rule `luaC_upvalbarrier_` already applies when a value is stored in a
  closed upvalue. The value becomes `G_OLD1` in this cycle's sweep, and `markold`
  visits it in the next cycle, so objects it refers to are promoted in turn.
- `atomic` calls `propagateall` straight after `remarkupvals`, so anything marked
  here is traversed in the same cycle.
- `touched` cannot be relied on in generational mode. It is set only when a closure
  is traversed outside the atomic phase, and an old closure is not traversed at all.
  `upvaluejoin` can attach such a closure. The test is therefore on `refcount`.
- Entries for `defer` have a reference count of zero and are skipped. They are
  discarded when the thread is freed, without being called.
- If the thread is marked later in the same atomic phase, `traversethread` puts it
  back on the `twups` list as it does now. The early promotion is harmless.
- Incremental mode is unchanged. So are the full collections that generational mode
  performs: they run with `gckind == KGC_INC` and visit every live closure.

#### Cost

The collector cannot tell which closures share an upvalue, so it also promotes
values whose only closures are dead. Such a value, and whatever it refers to, can
survive until the next major collection. `luaC_upvalbarrier_` already makes the same
trade-off.

In a worst-case loop that abandoned 300,000 coroutines, each with a captured table
and an unreachable closure, peak memory was 70 KB with the change and 68 KB without
it, and the running time was about the same.

#### Alternatives considered

- **Apply the barrier when the upvalue is closed.** This happens during the sweep,
  when colours and ages are being changed and barriers must not act.
- **Record the age of the oldest closure in `UpVal`.** This would be more precise,
  but the field would have to be maintained wherever closures age or share upvalues.
- **Make upvalues collectable objects, as in Lua 5.4.** This is a redesign of
  Ravi's upvalues, not a bug fix.

#### Tests

`tests/language/gc1_abandoned_coroutine.lua`, run from `tests/run_tests.sh` with the
JIT disabled and enabled, covers:

1. Both scenarios above: a closure kept in a closed upvalue, and `debug.upvaluejoin`.
2. Six kinds of captured value: a nested table, a long string, a closure, another
   coroutine, the abandoned coroutine itself, and a typed array.
3. For the first scenario, zero to four collection steps between creating the closure
   and abandoning the coroutine, so that the closure is tested at every age.

#### Validation

Tested 2026-12-25 on Linux and Windows x64.

Linux (Ubuntu 22.04 under WSL2, built without readline):

- MIR JIT Release: every entry in `tests/run_tests.sh` passes with the fix. On the
  sources before the fix, only the two entries for the new test fail.
- No-JIT Debug with ASAN and `ltests` (leak detection off): the new test, `gc.lua`,
  `gengc.lua`, `coroutine.lua` and `closure.lua` pass.

Windows (MSVC):

- The new test fails on the unmodified sources and passes with the fix in four
  configurations: no-JIT Release, no-JIT Debug with ASAN, and MIR JIT Release with
  `ravi.jit(false)` and with `ravi.auto(true,1)`.
- The full `tests/lua53` suite passes on the no-JIT Release build, and on the JIT
  build with `ravi.jit(false)`. In Debug with ASAN, `gc.lua`, `gengc.lua`,
  `coroutine.lua` and `closure.lua` pass.
- On the JIT build, `all.lua` with `ravi.auto(true)` and `ravi.auto(true,1)` stops at
  `strings.lua:290`. `ravi_tests1.ravi` (both modes), `defer_tests.ravi` with
  `ravi.auto(true,1)`, and `comptests/test.lua` exit abnormally. The unmodified JIT
  build fails at the same points, so these are not caused by the fix, and they do not
  occur on Linux. The other
  scripts in `run_tests.sh` pass.

`T.checkmemory()` cannot be used in the typed array case: `checkrefs` in
`src/ltests.c` does not handle Ravi arrays and asserts on unmodified sources too.

### GC-2 P1 — New metatable of an all-weak table is freed while still in use

Location: `src/lgc.c`, `traversetable` (line 624).

A table with mode `"kv"` that is visited during the propagate phase goes straight
to the `allweak` list and is not visited again in the atomic phase. The table is
then gray, so `setmetatable` triggers no barrier, and a metatable assigned after
the visit is never marked.

```lua
collectgarbage("incremental")
collectgarbage("setpause", 0)
local big = {}
for i = 1, 20000 do big[i] = {i} end
local t = {}
for i = 1, 50 do t[i] = setmetatable({}, {__mode = "kv", id = 0}) end
for r = 1, 400 do
  for i = 1, 50 do setmetatable(t[i], {__mode = "kv", id = r}) end
  for k = 1, 3 do collectgarbage("step", 0) end
  local junk = {}
  for i = 1, 60 do junk[i] = {x = i} end
  for i = 1, 50 do
    local m = getmetatable(t[i])
    assert(type(m) == "table" and m.id == r and m.__mode == "kv")
  end
end
```

Actual: Release crashes with an access violation; Debug reports a
heap-use-after-free in `traversetable`. With `ltests` the failure is deterministic
(Ravi's `T.gcstate` calls the state before the atomic phase `"atomic"`):

```lua
if T then
  T.gcstate("propagate")
  local t = setmetatable({}, {__mode = "kv"})
  T.gcstate("atomic")
  setmetatable(t, {__mode = "kv"})
  T.gcstate("pause")
  assert(getmetatable(t).__mode == "kv")
end
```

Upstream: `9386e49a`, "New metatable in an all-weak table can fool the GC".

#### Fix

Status: fixed.

This ports the upstream change to `traversetable` in `src/lgc.c`. During the propagate
phase, an all-weak table is linked into `grayagain`, so that it is visited again in the
atomic phase. In the atomic phase, it is linked into `allweak` as before.

```c
else {  /* all weak; nothing to traverse */
  if (g->gcstate == GCSpropagate)
    linkgclist(h, g->grayagain);  /* must visit again its metatable */
  else
    linkgclist(h, g->allweak);  /* must clear collected entries */
}
```

This code is derived from Lua 5.4. The change is the upstream one and makes the
all-weak case behave like the two other kinds of weak table, which already go to
`grayagain` during propagation.

Why this is sufficient:

- `atomic` traverses the `grayagain` list after the program can no longer run.
  `traversetable` then marks whatever metatable the table has at that point.
- The table stays gray between the two visits, so `setmetatable` still needs no
  barrier.
- `atomic` traverses `grayagain` before it first clears values from `allweak`. Dead
  entries are therefore cleared in the same cycle as before.
- The second visit also reads `__mode` again. If the new metatable has a different
  mode, the table is handled according to that mode.
- Generational collections are unaffected. They traverse tables only in the atomic
  phase, where the behaviour does not change.
- Ravi's typed arrays do not go through `traversetable` and cannot be weak.

#### Cost

Each all-weak table reached during propagation is visited twice per cycle. The
second visit marks the metatable and reads its mode; it does not scan the entries.
With 20,000 all-weak tables of 20 entries, the time for a full collection showed no
difference beyond the variation between runs (3.5 to 5.7 ms with the change, 3.9 to
5.6 ms without). The work estimate counts these tables twice, as it already does for
other weak tables.

#### Alternatives considered

- **Add a barrier in `lua_setmetatable` for gray tables.** `luaC_objbarrier` acts
  only on black objects, and every other gray object relies on being visited later.
  This would make all-weak tables a special case and differ from upstream.

#### Tests

`tests/language/gc2_allweak_metatable.lua`, run from `tests/run_tests.sh` with the JIT
disabled and enabled, covers:

1. The first reproducer with small collector steps, so that metatables change at many
   points of the cycle. The whole test takes about 0.25 seconds in Release and
   1.5 seconds with ASAN.
2. The `ltests` reproducer, when `T` is available.
3. Entries of an all-weak table are still cleared when their key or value is
   collected, and strings, numbers and live objects are kept, in both modes.

#### Validation

Tested 2026-12-25 on Linux x64 (Ubuntu 22.04 under WSL2, gcc, built without readline):

- The new test crashes the unmodified MIR JIT Release build, with `ravi.jit(false)`
  and with `ravi.auto(true,1)`, and reports a heap-use-after-free in the no-JIT Debug
  build with ASAN. With the fix it passes in all three configurations.
- Both reproducers above fail on the unmodified sources and pass with the fix.
- With the fix, every entry in `tests/run_tests.sh` passes on the MIR JIT Release
  build. On the no-JIT Debug build with ASAN and `ltests` (leak detection off),
  `gc.lua`, `gengc.lua`, `closure.lua`, `coroutine.lua`, `nextvar.lua` and
  `events.lua` pass.

### GC-3 P1 — `__newindex` assignment applies the write barrier to the wrong table

Location: `src/lvm.c`, `luaV_finishset`.

When the assignment is repeated over a `__newindex` table, `t` points at the table
field that holds that table. If the assignment overwrites that same field,
`luaV_finishfastset` reads `t` again for the barrier and finds the new value
instead of the table that was modified. The modified table gets no barrier.

```lua
collectgarbage("generational")
local parent = {}
parent.__newindex = parent
collectgarbage()
local child = setmetatable({}, parent)
child.__newindex = {x = "hello"}
collectgarbage("step")
local junk = {}
for i = 1, 200 do junk[i] = {i} end
assert(parent.__newindex.x == "hello")
```

Expected: the assertion holds, as it does in Lua 5.5. Actual: Release fails the
assertion; Debug reports a heap-use-after-free.

The default incremental mode is affected too. This was not reproduced in the original
investigation, but fails when the collector runs in small steps:

```lua
collectgarbage()
collectgarbage("incremental", 100, 100, 6)  -- small steps
local live = {}
for i = 1, 2000 do live[i] = {i} end
local parent, child = {}, {}
for i = 1, 50 do
  parent[i] = {}
  child[i] = setmetatable({}, parent[i])
end
for r = 1, 300 do
  for i = 1, 50 do
    rawset(parent[i], "__newindex", parent[i])
    child[i].__newindex = {id = r}
  end
  collectgarbage("step", 0)
  for i = 1, 50 do
    local v = rawget(parent[i], "__newindex")
    assert(type(v) == "table" and v.id == r)
  end
end
```

Actual: Release crashes or fails the assertion; Debug reports a heap-use-after-free.

Upstream: `b996f8fd`, "Bug: Issues with write barrier for __newindex".

#### Fix

Status: fixed.

`luaV_finishset` in `src/lvm.c` now saves the table before storing the value, and uses
the saved table for the barrier:

```c
t = tm;  /* else repeat assignment over 'tm' */
if (luaV_fastget(L, t, key, slot, luaH_get)) {
  Table *h = hvalue(t);  /* 't' may be the value at 'slot' */
  setobj2t(L, cast(TValue *, slot), val);
  luaC_barrierback(L, obj2gco(h), val);
  return;  /* done */
}
```

This code is derived from Lua 5.3 and 5.4. The change has the same effect as the
upstream one. Upstream also expands the lookup by hand, because in Lua 5.5 the lookup
and the store are a single operation (`luaH_pset`). In Ravi they are separate, and the
lookup does not modify the table, so only the store and the barrier need to change.

Why this is sufficient:

- `h` is read after the lookup and before the store, so it is always the table that is
  modified, even when `t` points into that table.
- The other branch of `luaV_finishset`, which adds a new key, already saves the table
  before modifying it.
- The other users of `luaV_finishfastset`, in `src/lapi.c`, and the inline assignments
  in `src/lvm.c` take `t` from a register, an upvalue, the registry or a stack slot, not
  from the field being assigned. They do not need to change.
- The JIT compilers have no copy of this code. No file in `src/ravi_*.c` or
  `ravicomp/src` contains its own `__newindex` handling or backward barrier.

#### Cost

None. The same operations are performed, and only when `__newindex` is a table that
already has the key.

#### Alternatives considered

- **Port the upstream text exactly.** It would replace `luaV_fastget` with an expanded
  copy for no benefit in Ravi.
- **Change the `luaV_finishfastset` macro to save the table.** This would fix the same
  case, but it alters a macro that has other users which are already correct.

#### Tests

`tests/language/gc3_newindex_barrier.lua`, run from `tests/run_tests.sh` with the JIT
disabled and enabled, covers:

1. The incremental reproducer.
2. The generational reproducer, with the assignment made through a chain of two
   `__newindex` tables.
3. An assignment through `__newindex` to a different existing field, and one of a
   value that is not collectable.
4. Checks that the assignment does not create a field in the child table.

It takes about 0.1 seconds in Release and 0.4 seconds with ASAN.

#### Validation

Tested 2026-12-25 on Linux x64 (Ubuntu 22.04 under WSL2, gcc, built without readline):

- The new test fails on the unmodified sources in the MIR JIT Release build, with
  `ravi.jit(false)` and with `ravi.auto(true,1)`, and reports a heap-use-after-free in
  the no-JIT Debug build with ASAN. With the fix it passes in all three configurations.
- Both reproducers above fail on the unmodified sources and pass with the fix.
- With the fix, every entry in `tests/run_tests.sh` passes on the MIR JIT Release
  build. On the no-JIT Debug build with ASAN and `ltests` (leak detection off),
  `gc.lua`, `gengc.lua`, `closure.lua`, `coroutine.lua`, `nextvar.lua` and
  `events.lua` pass.

A typed array used as `__newindex` also reaches this code and crashes, with or without
this change, because `luaV_fastget` treats it as a Lua table. That is a separate
problem, documented as Bug-6 in `INTERPRETER_REVIEW.md`, and is not addressed here.

### GC-4 P1 — Loading a binary chunk through a reader function uses freed strings

Location: `src/lundump.c`, `LoadString`, `LoadProtos` and `luaU_undump`.

A reader passed to `load` can run Lua code, and therefore the collector, while the
chunk is being built. Two things are missing:

- A long string is created and then filled by calls to the reader, without being
  anchored. It can be freed while its contents are still being written.
- No write barrier is used when strings and nested prototypes are attached to a
  prototype, or when the main prototype is attached to its closure.

```lua
local L = string.rep("L", 300)
local bin = string.dump(assert(load("return '" .. L .. "'")))
local i = 0
local fn = assert(load(function()
  i = i + 1
  if i > #bin then return nil end
  if i % 5 == 0 then collectgarbage() end
  return bin:sub(i, i)
end, "x", "b"))
assert(fn() == L)
```

Expected: no error, as in Lua 5.5. Actual: Release crashes with an access
violation; Debug reports a heap-use-after-free write from `LoadString`. This
reproducer shows the missing anchor.

The missing barriers fail on their own. The chunk here has no long strings:

```lua
collectgarbage("generational")
for r = 1, 20 do
  local src = {}
  for i = 1, 10 do
    src[i] = string.format("local v%d_%d = 'k%d_%d'", r, i, r, i)
  end
  local bin = string.dump(assert(load(table.concat(src, "\n"), "=x")))
  collectgarbage()
  local i = 0
  local fn = assert(load(function()
    i = i + 1
    collectgarbage("step", 0)
    return bin:sub(i, i)
  end, "x", "b"))
  collectgarbage("step", 0)
  local junk = {}
  for j = 1, 200 do junk[j] = "junk" .. r .. "_" .. j end
  assert(string.dump(fn) == bin)
end
```

Expected: the assertion holds. Actual: Release does not finish; Debug reports a
heap-use-after-free when the loaded function is dumped. Incremental mode is also
affected, when the collector runs in small steps.

Upstream: `6d7cd31f`, "Fixed missing GC barriers in compiler and undump";
`eabf425c`, "Correct anchoring and GC barriers in 'loadString'".

#### Fix

Status: fixed.

All changes are in `src/lundump.c`, which now also includes `lgc.h`. `LoadString` gets
the prototype that will own the string as a parameter. It keeps a long string on the
stack while it is being read, and applies the barrier before it returns:

```c
static TString *LoadString (LoadState *S, Proto *p) {
  lua_State *L = S->L;
  TString *ts;
  size_t size = LoadByte(S);
  if (size == 0xFF)
    LoadVar(S, size);
  if (size == 0)
    return NULL;
  else if (--size <= LUAI_MAXSHORTLEN) {  /* short string? */
    char buff[LUAI_MAXSHORTLEN];
    LoadVector(S, buff, size);
    ts = luaS_newlstr(L, buff, size);
  }
  else {  /* long string */
    ts = luaS_createlngstrobj(L, size);
    setsvalue2s(L, L->top, ts);  /* anchor it ('LoadVector' can call the GC) */
    luaD_inctop(L);
    LoadVector(S, getstr(ts), size);  /* load directly in final place */
    L->top--;  /* remove anchor */
  }
  luaC_objbarrier(L, p, ts);
  return ts;
}
```

Every call is now `LoadString(S, f)`, including those for the Ravi `usertype` names.

`LoadProtos`, after a nested prototype is created:

```c
f->p[i] = luaF_newproto(S->L);
luaC_objbarrier(S->L, f, f->p[i]);
```

`luaU_undump`, after the main prototype is created:

```c
cl->p = luaF_newproto(L);
luaC_objbarrier(L, cl, cl->p);
```

This code is derived from Lua 5.3. The barriers are those of `6d7cd31f`. The chunk
format does not change.

Why this is sufficient:

- The collector can run while a chunk is loaded only when the reader is called, or in
  an emergency collection when an allocation fails. Neither can happen between the
  return of `LoadString` and the assignment of its result, so the string needs no
  anchor after it is removed from the stack.
- A short string is read into a C buffer first, and created only when complete.
- The closure is already on the stack, and each prototype is attached to its parent
  before it is filled. The arrays of a prototype are cleared before the reader is
  called again.
- A nested function without a source uses its parent's (`f->source = psource`). This
  needs no barrier. The parent refers to the source before the nested prototype is
  created, and the nested prototype can only be reached through the parent, so the
  source is marked before the nested prototype is traversed.
- If the reader raises an error, the stack is restored by the protected call, as it
  already is for the closure.

The fix is about valid chunks. It adds no checks on the contents of a chunk.

#### Cost

For each string and prototype, a test of two mark bits. For each long string, one
stack slot while it is read. The text parser already uses two slots during a load,
so a C reader function sees no more stack in use than it does there.

#### Alternatives considered

- **Port `eabf425c`.** It anchors each string in the field that will hold it, and uses
  the `source` field for constants. That works in Lua 5.5 because `source` was moved
  after the constants in the chunk. In Ravi `source` comes first, so the chunk format
  would have to change. The error that commit fixed came from the table of saved
  strings, which Ravi does not have.
- **Stop the collector during the load.** Reader functions can run any Lua code, which
  could restart it, and garbage created by the reader would not be collected.
- **Read a long string into a buffer first.** This needs a second copy of the string,
  and the barriers would still be missing.

#### Tests

`tests/language/gc4_undump_reader.lua`, run from `tests/run_tests.sh` with the JIT
disabled and enabled, loads chunks that have nested functions, short and long
constants, and variable, upvalue and type names, with and without debug information.
After each load it checks that the function dumps to the same chunk and that it runs.
The reader calls the collector in three ways:

1. A complete collection at each read.
2. Small incremental steps, with different read sizes, to stop at many points of the
   cycle.
3. Generational steps.

It takes about 0.1 seconds in Release, 0.7 seconds with the JIT, and 0.5 seconds with
ASAN.

#### Validation

Tested 2026-12-25 on Linux x64 (Ubuntu 22.04 under WSL2, gcc, built without readline):

- The new test fails on the unmodified sources in the MIR JIT Release build, with
  `ravi.jit(false)` and with `ravi.auto(true,1)`, and reports a heap-use-after-free in
  the no-JIT Debug build with ASAN. With the fix it passes in all three configurations.
- Both reproducers above fail on the unmodified sources and pass with the fix.
- With the anchor but not the barriers, the first reproducer passes and the second
  still fails.
- The new test also fails under ASAN if the barrier in `LoadString` or the one in
  `LoadProtos` is left out. It does not fail without the one in `luaU_undump`. That
  one matters only if an emergency collection runs while the main prototype is being
  allocated, which was not reproduced.
- With the fix, every entry in `tests/run_tests.sh` passes on the MIR JIT Release
  build. On the no-JIT Debug build with ASAN and `ltests` (leak detection off),
  `gc.lua`, `gengc.lua`, `closure.lua`, `coroutine.lua`, `nextvar.lua`, `events.lua`,
  `calls.lua` and `strings.lua` pass.

### GC-5 P2 — `os.exit(true, true)` crashes with active `defer` blocks and a pending finalizer

Location: `src/lstate.c`, `close_state`.

`close_state` runs the deferred functions, which lowers `L->top`, but leaves `L->ci`
at the frame that called `os.exit`. Finalizers then run with an inconsistent call
stack.

```lua
local o = setmetatable({}, {__gc = function() print("gc ran", #debug.traceback() > 0) end})
local function deep(n)
  local a, b, c, d, e, f, g = 1, 2, 3, 4, 5, 6, 7
  defer local z = {}; print("defer", n) end
  if n == 0 then os.exit(true, true) end
  deep(n - 1)
  return a
end
deep(5)
```

Expected: six `defer` lines, then `gc ran true`, and exit code 0. Actual: the
`defer` lines are printed, then Release crashes with an access violation and Debug
fails an assertion in `src/ldebug.c`, line 350.

A finalizer is not required. The deferred functions also run with the inconsistent
call stack, and fail in the same way if they inspect it:

```lua
local function deep(n)
  local a, b, c, d, e, f, g = 1, 2, 3, 4, 5, 6, 7
  defer local z = {}; print("defer", n, #debug.traceback() > 0) end
  if n == 0 then os.exit(true, true) end
  deep(n - 1)
  return a
end
deep(5)
```

Expected: six `defer` lines ending in `true`. Actual: Release crashes after two lines;
Debug fails the same assertion.

Upstream: `1de95e97`, "Bug: Lua stack still active when closing a state".

#### Fix

Status: fixed.

This ports the upstream change to `close_state` in `src/lstate.c`. The list of active
calls is now unwound before the deferred functions are run:

```c
static void close_state (lua_State *L) {
  global_State *g = G(L);
  if (g->version)  /* closing a fully built state? */
    L->ci = &L->base_ci;  /* unwind CallInfo list */
#ifdef RAVI_DEFER_STATEMENT
  luaF_close(L, L->stack, CLOSEPROTECT);  /* close all upvalues for this thread */
```

The rest of the function does not change. The code is derived from Lua 5.3. As
upstream, the change applies only to a state that was completely built;
`g->version` is the test that Ravi already uses for this.

Why this is sufficient:

- Deferred functions and finalizers are called from the base level, which is always
  valid. The calls that led to `os.exit` are never resumed: `lua_close` frees the state,
  and `os.exit` then ends the process.
- The values of pending `defer` statements are found through the list of open upvalues,
  not through the call list. They are closed from the top of the stack down, and each
  function is called just above its own value, so the values still to be closed are not
  overwritten.
- `luaF_close` is called with `CLOSEPROTECT`, so each deferred function already runs in
  its own protected call. After an error, `luaD_pcall` restores `L->ci` to the base
  level. The behaviour of errors does not change: the remaining deferred functions
  run, and the exit code is the one given to `os.exit`.
- If the stack is reallocated, `correctstack` corrects the pointers of the calls that
  can be reached from `L->ci`. The base level is one of them. The abandoned calls are
  not corrected, and are not used again.
- When `os.exit` is called in a coroutine, `lua_close` switches to the main thread, and
  it is the main thread's call list that is unwound. The deferred functions of the
  coroutine itself are not run, as now.
- `lua_resetthread` already unwinds the call list in the same way before it calls
  `luaF_close`.

#### Cost

None. One assignment when a state is closed.

#### Alternatives considered

- **Also empty the stack before finalizers run**, with `L->top = L->stack + 1` after
  `luaF_close`. Lua 5.5 does this (`921832be`). It is not needed for this bug. It fixes
  a different one: if the stack is nearly full when `os.exit` is called, finalizers that
  need stack space fail, with no message. That happens without `defer` too, and is not
  addressed here.
- **Keep the call list and correct `L->top` before finalizers run.** Deferred functions
  would still run with an inconsistent call stack.

#### Tests

`tests/language/gc5_exit_defer.lua`, run from `tests/run_tests.sh` with the JIT
disabled and enabled. `os.exit` ends the process, so the test runs each case in a new
process, with its own JIT settings, and checks the output and the exit code. It covers:

1. The two reproducers.
2. Deferred functions that raise errors, run the collector, or grow the stack.
3. `os.exit` inside `pcall`, inside a coroutine, and inside a finalizer.
4. An exit code other than 0, an exit without deferred functions, and a script that
   ends normally.

#### Validation

Tested 2026-12-26 on Linux x64 (Ubuntu 22.04 under WSL2, gcc, built without readline)
and on Windows x64 (Visual Studio):

- The new test and both reproducers fail on the unmodified sources and pass with the
  fix, with `ravi.jit(false)` and with `ravi.auto(true,1)` in the MIR JIT Release build
  on both systems, and in the no-JIT Debug build with ASAN on Linux.
- With the fix, every entry in `tests/run_tests.sh` passes on the MIR JIT Release build
  on both systems. On the no-JIT Debug build with ASAN and `ltests` (leak detection
  off), `gc.lua`, `gengc.lua`, `closure.lua`, `coroutine.lua`, `nextvar.lua`,
  `events.lua` and `calls.lua` pass.

### GC-6 P2 — A finalizer can close a file while it is being read

Location: `src/liolib.c`, `read_line`, `read_all`, `read_chars`, `test_eof` and
`g_read`.

The read functions fetch the `FILE *` once. Growing the read buffer allocates
memory, which can run a finalizer that closes the file. Reading then continues on
the closed `FILE *`, which is undefined behaviour in C.

```lua
local name = os.tmpname()
local f = assert(io.open(name, "w"))
f:write(("x"):rep(3000000))
f:close()
f = assert(io.open(name))
local reading = false
local function arm()
  setmetatable({}, {__gc = function()
    if reading then reading = false; f:close() else arm() end
  end})
end
for i = 1, 50 do arm() end
collectgarbage("generational")
reading = true
local ok, r = pcall(f.read, f, "a")
print(ok, ok and #r or r, io.type(f))
os.remove(name)
assert(not ok)
```

Expected: `false`, "attempt to use a closed file", as in Lua 5.5. Actual:
`true 3000000 closed file`. The read reports success although the file was closed
part way through. In other runs a read returned `nil` and no error.

All forms of reading are affected: `file:read`, `io.read`, `file:lines` and `io.lines`,
with every format. For a number, the file must be closed while an earlier format of the
same call is read.

There is also a crash. When the iterator of `io.lines` finds the end of the file, it
closes the file with `aux_close`, which calls the close function in the file handle.
This function is `NULL` if a finalizer has already closed the file. A script can
only do that by getting the handle from the iterator with the `debug` library:

```lua
local name = os.tmpname()
assert(io.open(name, "w")):close()
for i = 1, 3000 do
  local iter = io.lines(name, 50000)
  local _, h = debug.getupvalue(iter, 1)
  local inside = false
  setmetatable({}, {__gc = function() if inside then h:close() end end})
  inside = true
  pcall(iter)
  inside = false
end
os.remove(name)
```

Expected: no crash. Actual: Release crashes on Windows, and on Linux with
`ravi.jit(false)`. It did not crash on Linux with `ravi.auto(true,1)` or in Debug,
because it depends on when the collector runs.

Upstream: `564aab76`, "Bug: Finalizer can close file while it is being read".

#### Fix

Status: fixed.

This ports the upstream change to the read functions in `src/liolib.c`. They now receive
the file handle (`LStream *`) instead of the `FILE *`, and get the `FILE *` from it again
after each operation that can run a finalizer. A new function does the check that was
in `tofile`:

```c
static FILE *getopenfile (lua_State *L, LStream *p) {
  if (isclosed(p))
    luaL_error(L, "attempt to use a closed file");
  lua_assert(p->f);
  return p->f;
}


static FILE *tofile (lua_State *L) {
  return getopenfile(L, tolstream(L));
}
```

It is called at these points:

| Function | Where |
|---|---|
| `read_line`, `read_all` | in the loop, after each `luaL_prepbuffer` and before the file is locked or read |
| `read_chars` | after `luaL_prepbuffsize` |
| `test_eof`, `read_number` | at the start |
| `g_read` | before `clearerr`, and before the final `ferror` |

For example, in `read_all`:

```c
char *buff = luaL_prepbuffer(&b);
FILE *f = getopenfile(L, p);  /* previous call can close the file */
nr = fread(buff, sizeof(char), LUAL_BUFFERSIZE, f);
```

`getiofile` is now `getiostream` and returns the handle. `io_write` and `io_flush` use
its `f` field. `f_read` and `io_readline` pass the handle to `g_read`.

This code is derived from Lua 5.3.

Why this is sufficient:

- A finalizer runs only when an object is created. In the read functions this happens
  when a buffer grows and when a result is pushed. The file is checked after both,
  before it is used again. `read_number` and the locked part of `read_line` create no
  objects.
- The handle itself cannot be collected during a read. It is on the stack, or is an
  upvalue of the running iterator.
- If the check raises an error while a buffer is in use, the buffer is a userdata on
  the stack and is collected as usual.
- The crash in `io_readline` cannot happen, because nothing is created between the last
  check in `g_read` and the call to `aux_close`.
- The other functions do not need to change. `g_write` creates no objects while it uses
  the file. `f_seek` and `f_setvbuf` can create a string only from a number given as an
  option name, and then raise an error without using the file.

If the file is closed while the last result is being created, the read raises an error
although all the data was read. Lua 5.5 does the same.

#### Differences from upstream

- `io_readline` keeps its own check and its message, "file is already closed", which
  `tests/lua53/files.lua` expects. Upstream changed the message.
- `io_readline` still calls `aux_close` directly, for the reason given above. Upstream
  uses `f_close`.
- The changes to the write functions are not needed, as explained above.

#### Cost

A test of one field for each buffer of data read.

#### Alternatives considered

- **Stop the collector during a read.** A long read would create a lot of garbage that
  could not be collected, and `luaL_error` would have to restart the collector.
- **Refuse to close a file while it is being read.** This needs a new field in
  `luaL_Stream`, which is part of the public API and is used by other C libraries.

#### Tests

`tests/language/gc6_close_while_reading.lua`, run from `tests/run_tests.sh` with the
JIT disabled and enabled. In incremental and generational modes, it repeats each read
until a finalizer closes the file, and checks that this read raises the error. It
covers:

1. `file:read`, `io.read` and `file:lines`, with each format, with several formats, and
   with none.
2. A file of `io.lines` that is closed when the end of the file is found.
3. Reads that are not interrupted.

It takes about 0.1 seconds on Linux and 0.2 seconds on Windows.

#### Validation

Tested 2026-12-26 on Linux x64 (Ubuntu 22.04 under WSL2, gcc, built without readline)
and on Windows x64 (Visual Studio):

- The new test fails on the unmodified sources and passes with the fix, with
  `ravi.jit(false)` and with `ravi.auto(true,1)` in the MIR JIT Release build on both
  systems, and in the no-JIT Debug build with ASAN on Linux.
- The first reproducer fails on the unmodified sources in every configuration, and
  passes with the fix. The second crashes the unmodified Release build on Windows, and
  on Linux with `ravi.jit(false)`, and passes with the fix.
- With the fix, every entry in `tests/run_tests.sh` passes on the MIR JIT Release build
  on both systems. On the no-JIT Debug build with ASAN and `ltests` (leak detection
  off), `gc.lua`, `gengc.lua`, `closure.lua`, `coroutine.lua`, `nextvar.lua`,
  `events.lua`, `calls.lua` and `files.lua` pass.

### GC-7 P2 — A finalizer that runs near the C stack limit is lost

Location: `src/lgc.c`, `finishgencycle` and the `GCScallfin` case of `singlestep`.

The collector did not check that there was room to call a finalizer. `GCTM` first
removes the object from the pending list. If the call then failed with a C stack
overflow, the error was discarded and the finalizer was never tried again.

```lua
local created, ran = 0, 0
local function mkobj()
  created = created + 1
  setmetatable({}, {__gc = function() ran = ran + 1 end})
end
local function f(n)
  mkobj()
  collectgarbage()
  if n > 0 then string.gsub("a", "a", function() f(n - 1) end) end
end
print(pcall(f, 1000))
collectgarbage()
collectgarbage()
print(created, ran)
assert(created == ran)
```

Expected: both counts are equal, as in Lua 5.5. Actual: 122 objects created, 121
finalized, with `ravi.jit(false)`. Use a Release build: the Debug/ASAN build can run out
of native stack first. With `ravi.auto(true,1)` compiled functions use more C levels, and
this example happens to stop at a level where nothing is lost; other nestings do lose a
finalizer.

The same happened when the Lua stack was almost full: the call failed with a stack
overflow and the finalizer was lost.

Upstream: `a5522f06`, "GC checks stack space before running finalizer";
`2a7cf4f3`, "More effort in avoiding errors in finalizers".

#### Fix

Status: fixed.

The collector now checks that there is room before calling finalizers. If there is not,
the objects stay in the pending list (`tobefnz`), and a later cycle finalizes them.
This ports `a5522f06`, with a larger C stack margin.

A new function in `src/ldo.c`, declared in `src/ldo.h`:

```c
/*
** Check whether there is room to run a simple function (such as a
** finalizer): BASIC_STACK_SIZE slots in the Lua stack and 4 levels of C
** calls. (A JIT-compiled function uses two levels.)
*/
int luaD_checkminstack (lua_State *L) {
  return (L->nCcalls < LUAI_MAXCCALLS - 4 &&
          L->top - L->stack <= LUAI_MAXSTACK - BASIC_STACK_SIZE - EXTRA_STACK);
}
```

In `src/lgc.c`, `finishgencycle` (generational mode):

```c
  if (!g->gcemergency && luaD_checkminstack(L))
    callallpendingfinalizers(L);
```

and the `GCScallfin` case of `singlestep` (incremental mode):

```c
      if (g->tobefnz && !g->gcemergency && luaD_checkminstack(L)) {
```

When the check fails, `singlestep` takes the existing `else` branch, which ends the cycle.
This is what already happens in an emergency collection, so pending objects that outlive a
cycle are not a new state: `atomic` marks them again (`markbeingfnz`) in the next one.

`luaC_freeallobjects` does not check, because there is no later cycle when the state is
being closed.

#### Why 4 levels

Upstream reserves 2. In Ravi, a call to a JIT-compiled function counts twice in
`nCcalls`: once in `luaD_call` and once in `luaD_precall`. A finalizer that calls one
function or metamethod therefore needs 4 levels when both are compiled. With a margin of
2, 56 of 120 combinations of finalizer and nesting still lost a finalizer with
`ravi.auto(true,1)`; with 4, none did.

The margin only covers simple finalizers. One that nests calls more deeply can still
fail near the limit, as in Lua 5.5.

#### Effect on programs

- A finalizer can run later than before, but only when the stack is almost full.
- `collectgarbage()` called that deep can return with finalizers still pending. The next
  collection made with enough room runs them.

#### Differences from upstream

- The margin is 4 levels instead of 2.
- The Lua stack is checked by the slots in use, not by the allocated size
  (`stacksize`). The allocated size can be at the limit while most of the stack is free,
  and finalizers would then be postponed without need.
- `2a7cf4f3` is not ported. It allocates the stack slots and `CallInfo`s before the call,
  so that a finalizer is not lost when memory runs out. It is a different failure, needs
  changes to `luaE_extendCI` and `luaD_growstack`, and its tests need functions that
  Ravi's `ltests` does not have. It can be handled separately if wanted.

#### Cost

Two comparisons, made only when a cycle ends or finalizers are about to be called.

#### Alternatives considered

- **Put the object back in the list when the call fails.** The finalizer can have run in
  part, and would run twice.
- **Raise the C stack limit while finalizers run.** Ravi lowered `LUAI_MAXCCALLS` to 125,
  and this would use native stack beyond it.

#### Tests

`tests/language/gc7_finalizer_stack.lua`, run from `tests/run_tests.sh` with the JIT
disabled and enabled. In incremental and generational modes, it checks that every
finalizer runs when objects are created and collected:

1. At each level of nesting until the C stack overflows, through a C function callback, a
   metamethod and coroutines, from three starting levels. The finalizers are a simple
   one, and ones that call a function, a metamethod and `pcall`, or use `defer`.
2. With 25 to 50 slots left in the Lua stack.

#### Validation

Tested 2026-12-26 on Linux x64 (Ubuntu 22.04 under WSL2, gcc, built without readline)
and on Windows x64 (Visual Studio):

- The new test fails on the unmodified sources and passes with the fix, with
  `ravi.jit(false)` and with `ravi.auto(true,1)` in the MIR JIT Release build on both
  systems, and in the no-JIT Debug build with ASAN on Linux. It takes about 1 second in
  Release.
- The example above fails on the unmodified sources with `ravi.jit(false)` on both
  systems, and passes with the fix.
- With the fix, every entry in `tests/run_tests.sh` passes on the MIR JIT Release build
  on both systems. On the no-JIT Debug build with ASAN and `ltests` (leak detection
  off), `gc.lua`, `gengc.lua`, `closure.lua`, `coroutine.lua`, `nextvar.lua`,
  `events.lua`, `calls.lua` and `files.lua` pass.

### GC-8 P2 — Loading binary chunks never runs the collector

Location: `src/lapi.c`, `lua_load`; `src/ravi_complib.c`, `load_and_compile_internal`.

Undumping allocates memory but never checked whether a collection was due. A program
that loaded binary chunks without other allocations that trigger the collector
grew without limit.

This affected chunks loaded from a string (`load`, `luaL_loadbufferx`), including ones
that fail to load. Loads through a reader function or `loadfile` make other allocations
that run the collector, and text chunks are checked by the parser.

`compiler.load` and `compiler.loadfile` had the same problem. They do not go through
`lua_load`; the generated code creates the functions and never checks for a collection.
On Linux, a loop that only loads a small chunk with `compiler.load` grew from 30 KB to
437 KB in 1000 loads and to 843 KB in 2000, and a full collection released it.

```lua
local t = {}
for i = 1, 100 do t[i] = "local v" .. i .. "='s" .. i .. "'" end
local bin = string.dump(assert(load(table.concat(t, " "))))
collectgarbage()
local before = collectgarbage("count")
for i = 1, 20000 do load(bin, "b", "b") end
local after = collectgarbage("count")
print("KB before", before // 1, "KB after", after // 1)
assert(after < before * 10)
```

Expected: memory stays bounded; this script on Lua 5.5 goes from 32 KB to
45 KB. Actual: about 45 KB grows to about 146 MB. A full collection then releases it.

Upstream: `f1bb2773`, "Bug: Loading a binary chunk does not run the GC".

#### Fix

Status: fixed.

`lua_load` now checks at its start whether a collection is due, as upstream does:

```c
  lua_lock(L);
  luaC_checkGC(L);
  if (!chunkname) chunkname = "?";
```

`load_and_compile_internal`, which both `compiler.load` and `compiler.loadfile` use, does
the same:

```c
static int load_and_compile_internal(lua_State* L, const char* s, const char* options) {
  luaC_checkGC(L); /* before anything is created, as in lua_load() */
```

Memory that one load allocates is then accounted for at the start of the next.

The check is made before the load and not in `luaU_undump`, because there the new
objects are only partly built. At the start of `lua_load` nothing has been created yet.

The collection can free objects, move the Lua stack and run finalizers, so the pointers
that a caller passes in must stay valid. `lua_load` already has this requirement, since
the parser collects while it reads the text. All callers in Ravi meet it: the buffers and
chunk names are strings on the stack, or are in C memory.

In `load_and_compile_internal` the check comes before the compiler's memory is allocated
and before MIR is used. A finalizer that runs there can itself call `compiler.load` or
trigger the JIT, and does not interrupt a compilation. The source is a string on the
stack, or for `compiler.loadfile` a C buffer; a collection does not raise errors, so the
buffer is still freed.

#### Effect on programs

- Loading a chunk, also with `compiler.load`, can run finalizers of other objects. This
  already happens for text chunks loaded with `load`.
- A text chunk gets one extra check.

#### Differences from upstream

The change to `lua_load` is the same. The compiler exists only in Ravi.

#### Cost

One comparison for each load, plus the collections that were missing.

#### Alternatives considered

- **Check in `luaU_undump` after each function is loaded.** This would also bound the
  garbage made during one large load, but nothing created by a load that succeeds is
  garbage.
- **Check after the load.** The new closure would have to be protected, and a load that
  fails would need its own check.

#### Not covered

The machine code that MIR generates for a loaded chunk is not part of the memory that the
collector counts, and is not freed with the function. This does not change.

#### Tests

`tests/language/gc8_load_binary.lua`, run from `tests/run_tests.sh` with the JIT disabled
and enabled. In incremental and generational modes, it checks that:

1. Memory stays below 10 times its initial size during 500 loads of a binary chunk from a
   string, a reader function and a file, and of a truncated chunk, which fails.
2. The loaded functions return the right values.
3. A finalizer that runs during `load` can itself load a binary chunk.
4. If the compiler is available, repeated calls of `compiler.load` and of
   `compiler.loadfile` run the collector: it frees an unused object within 100 calls.
   Memory is not measured, because compiling enough chunks would be slow.
5. A finalizer that runs during `compiler.load` can itself call `compiler.load`.

#### Validation

Tested 2026-12-26 on Linux x64 (Ubuntu 22.04 under WSL2, gcc, built without readline)
and on Windows x64 (Visual Studio):

- In the example above, memory after the loop goes from about 146 MB to 65 KB on both
  systems.
- An unused object was not freed by 200 calls of `compiler.load` on the unmodified
  sources. With the fix it was freed within 29 calls on both systems.
- The new test fails on the unmodified sources, and also with only the change to
  `lua_load`. It passes with both changes, with `ravi.jit(false)` and with
  `ravi.auto(true,1)` in the MIR JIT Release build on both systems. It takes about 1.7
  seconds with the JIT disabled and 3 seconds with it enabled, mostly to compile chunks.
- The no-JIT Debug build with ASAN on Linux does not include the compiler. There the
  new test fails on the unmodified sources and passes with the fix.
- With the fix, every entry in `tests/run_tests.sh` passes on the MIR JIT Release build
  on both systems. On the no-JIT Debug build with ASAN and `ltests` (leak detection
  off), `gc.lua`, `gengc.lua`, `closure.lua`, `coroutine.lua`, `nextvar.lua`,
  `events.lua`, `calls.lua` and `files.lua` pass.

### GC-9 P3 — The upvalue barrier ages objects in incremental mode

Location: `src/lgc.c`, `luaC_upvalbarrier_` (line 298).

The barrier sets the age of the assigned object to `G_OLD0` without checking the
collector mode. In incremental mode every object should stay `G_NEW`. The sweep
resets the age, and no failure was seen in Release, but builds with `ltests` fail
an assertion in `luaC_barrierback_`:

```lua
if T then
  local function mk() local cell; return function(f) cell = f end end
  local set = mk()
  collectgarbage("incremental")
  T.gcstate("pause")
  T.gcstate("propagate")
  local t = {}
  set(t)
  print(T.gcage(t))  -- old0; should be new
  T.gcstate("atomic")
  t[1] = {}          -- assertion fails
  T.gcstate("pause")
end
```

Upstream: `d2c2e32e`, "All objects are kept 'new' in incremental GC", established
the rule. The barrier function itself is specific to Ravi.

## Other observations

Neither of these has been shown to cause a failure.

- `registerlocalvar` and `newupvalue` in `src/lparser.c` (lines 413 and 548) store a
  `usertype` string in the prototype without a write barrier. The adjacent variable
  name has one. The scanner's string table appears to keep the string alive in practice.
- `traverseephemeron` ignores its `inv` argument, so `convergeephemerons` never
  reverses direction. Long chains of ephemeron keys can take more passes to
  converge than in Lua 5.5. This affects speed only.
