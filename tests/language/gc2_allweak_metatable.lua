-- GC-2 #315: a metatable given to an all-weak table after the table had been
-- visited in the propagate phase was freed while still in use

local oldmode = collectgarbage("incremental")
local oldpause = collectgarbage("setpause", 100)
local oldstepmul = collectgarbage("setstepmul", 100)

-- change metatables at many different points of the collection cycle
do
  collectgarbage("incremental", 0, 0, 6)  -- small steps
  local live = {}  -- gives the collector some work to do in each cycle
  for i = 1, 2000 do live[i] = {i} end
  local t = {}
  for i = 1, 50 do t[i] = setmetatable({}, {__mode = "kv", id = 0}) end
  for r = 1, 300 do
    for i = 1, 50 do setmetatable(t[i], {__mode = "kv", id = r}) end
    collectgarbage("step", 0)
    for i = 1, 50 do
      local m = getmetatable(t[i])
      assert(type(m) == "table" and m.id == r and m.__mode == "kv")
    end
  end
  collectgarbage("incremental", 0, 0, 13)  -- default step size
end

-- the same at an exact point, when built with ltests
-- (here "atomic" is the state before the atomic phase)
if T then
  T.gcstate("propagate")
  local t = setmetatable({}, {__mode = "kv"})
  T.gcstate("atomic")
  setmetatable(t, {__mode = "kv"})
  T.gcstate("pause")
  assert(getmetatable(t).__mode == "kv")
end

-- entries must still be cleared, and only those that were collected
for _, mode in ipairs {"incremental", "generational"} do
  collectgarbage(mode)
  for steps = 0, 30 do
    local w = setmetatable({}, {__mode = "kv"})
    local live = {}
    for i = 1, 500 do live[i] = {i} end
    for i = 1, steps do collectgarbage("step", 0) end
    for i = 1, 20 do
      w[i] = {}         -- dead value
      w[{}] = i         -- dead key
      w["k" .. i] = {}  -- dead value with a string key
    end
    local k, v = {}, {}
    w[k] = v
    w.s = "str"
    w[100] = 5
    collectgarbage("step", 0)
    setmetatable(w, {__mode = "kv", new = true})
    collectgarbage()
    collectgarbage()
    local n = 0
    for _ in pairs(w) do n = n + 1 end
    assert(n == 3 and w[k] == v and w.s == "str" and w[100] == 5)
    assert(getmetatable(w).new)
  end
end

collectgarbage("incremental")
collectgarbage("setpause", oldpause)
collectgarbage("setstepmul", oldstepmul)
collectgarbage(oldmode)
print("GC-2 regression OK")
