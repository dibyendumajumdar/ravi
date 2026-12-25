# Ravi garbage collector issues

Tested 2026-12-25 at commit `46c15df4fe8dad96589380cff094308f7e300946`.
Scope: Ravi's collector (`src/lgc.c`) and the code that must cooperate with it
(write barriers, object anchoring, finalizers, state closing), compared with the
Lua 5.5 development sources at commit `febad3d2`. No implementation files were
changed. This document records the bugs and reproducers only; fixes are to be
designed separately for each issue.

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
| GC-1 #314 | P1 | Value captured from an abandoned coroutine is freed while still in use | Generational | Open |
| GC-2 #315 | P1 | New metatable of an all-weak table is freed while still in use | Incremental | Open |
| GC-3 #316 | P1 | `__newindex` assignment applies the write barrier to the wrong table | Generational | Open |
| GC-4 #317 | P1 | Loading a binary chunk through a reader function uses freed strings | Both | Open |
| GC-5 #318 | P2 | `os.exit(true, true)` crashes with active `defer` blocks and a pending finalizer | Both | Open |
| GC-6 #319 | P2 | A finalizer can close a file while it is being read | Both | Open |
| GC-7 #320 | P2 | A finalizer that runs near the C stack limit is lost | Both | Open |
| GC-8 #321 | P2 | Loading binary chunks never runs the collector | Both | Open |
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

### GC-3 P1 — `__newindex` assignment applies the write barrier to the wrong table

Location: `src/lvm.c`, `luaV_finishset` (line 285).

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

The barrier is also skipped in incremental mode, but no failure was reproduced there.

Upstream: `b996f8fd`, "Bug: Issues with write barrier for __newindex".

### GC-4 P1 — Loading a binary chunk through a reader function uses freed strings

Location: `src/lundump.c`, `LoadString` (line 93), `LoadProtos` and `luaU_undump`.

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
violation; Debug reports a heap-use-after-free write from `LoadString`. The
reproducer shows the missing anchor. The missing barriers were found by inspection
and have not been shown to fail on their own.

Upstream: `6d7cd31f`, "Fixed missing GC barriers in compiler and undump";
`eabf425c`, "Correct anchoring and GC barriers in 'loadString'".

### GC-5 P2 — `os.exit(true, true)` crashes with active `defer` blocks and a pending finalizer

Location: `src/lstate.c`, `close_state` (line 259).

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
fails an assertion in `src/ldebug.c`, line 350. A variant without a finalizer
exits normally.

Upstream: `1de95e97`, "Bug: Lua stack still active when closing a state".

### GC-6 P2 — A finalizer can close a file while it is being read

Location: `src/liolib.c`, `read_line`, `read_all`, `read_chars`, `test_eof` and
`g_read` (from line 475).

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
part way through. Other C libraries may crash here.

Upstream: `564aab76`, "Bug: Finalizer can close file while it is being read".

### GC-7 P2 — A finalizer that runs near the C stack limit is lost

Location: `src/lgc.c`, `finishgencycle` (line 1327) and the `GCScallfin` case of
`singlestep` (line 1720).

The collector does not check that there is room to call a finalizer. `GCTM` first
removes the object from the pending list. If the call then fails with a C stack
overflow, the error is discarded and the finalizer is never tried again.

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
finalized. Use a Release build: the Debug/ASAN build runs out of native stack first.

Upstream: `a5522f06`, "GC checks stack space before running finalizer";
`2a7cf4f3`, "More effort in avoiding errors in finalizers".

### GC-8 P2 — Loading binary chunks never runs the collector

Location: `src/lapi.c`, `lua_load` (line 1345).

Undumping allocates memory but never checks whether a collection is due. A program
that loads binary chunks without other allocations that trigger the collector
grows without limit.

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
