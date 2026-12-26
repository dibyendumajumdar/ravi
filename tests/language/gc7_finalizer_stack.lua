-- GC-7 #320: a finalizer called when there was almost no C stack or Lua stack
-- left failed with a stack overflow and was lost

local oldmode = collectgarbage("incremental")

local ran
local function helper(x) return x end
local indexed = setmetatable({}, {__index = function(t, k) return k end})

local finalizers = {
  function() ran = ran + 1 end,
  function() helper(1); ran = ran + 1 end,
  function() local x = indexed.foo; ran = ran + 1 end,
  function() if pcall(helper, 1) then ran = ran + 1 end end,
  function() defer ran = ran + 1 end end,
}

-- functions that call 'f' at each level until the C stack overflows
local function callback(f)
  f()
  string.gsub("a", "a", function() callback(f) end)
end
local function metamethod(f)
  f()
  local t = setmetatable({}, {__index = function() metamethod(f) end})
  local x = t.a
end
local function coroutines(f)
  f()
  coroutine.wrap(function() coroutines(f) end)()
end

local function checkCstack(nest, finalizer, extra)
  local created = 0
  ran = 0
  local args = {}
  for i = 1, extra do args[i] = pcall end  -- each one uses one more level
  args[#args + 1] = nest
  args[#args + 1] = function()
    setmetatable({}, {__gc = finalizer})
    created = created + 1
    collectgarbage()
  end
  pcall(table.unpack(args))
  collectgarbage()
  collectgarbage()
  assert(created > 10 and created == ran)
end

-- 'n' is the number of slots of the Lua stack in use
local function checkLuastack(n)
  local created = 0
  ran = 0
  local function f(...)
    setmetatable({}, {__gc = function() string.rep("x", 2); ran = ran + 1 end})
    created = created + 1
    collectgarbage()
  end
  pcall(coroutine.wrap(function() pcall(f, table.unpack({}, 1, n)) end))
  collectgarbage()
  collectgarbage()
  assert(created == ran)
end

for _, mode in ipairs{"incremental", "generational"} do
  collectgarbage(mode)
  for _, finalizer in ipairs(finalizers) do
    for extra = 0, 2 do
      checkCstack(callback, finalizer, extra)
      checkCstack(metamethod, finalizer, extra)
      checkCstack(coroutines, finalizer, extra)
    end
  end
  for free = 25, 50 do checkLuastack(1000000 - free) end
end

collectgarbage(oldmode)
print("GC-7 regression OK")
