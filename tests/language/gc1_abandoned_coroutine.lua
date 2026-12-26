-- GC-1 #314: in generational mode, a value captured from an abandoned
-- coroutine was freed while an old closure still referred to it

local oldmode = collectgarbage("generational")

local function step() collectgarbage("step", 0) end

-- overwrite stale stack slots that could keep an object alive
local function clean() local a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p end

-- run collections, reusing any memory freed by mistake
local function churn()
  for r = 1, 6 do
    step()
    local junk = {}
    for i = 1, 100 do junk[i] = {i} end
  end
end

-- a closed upvalue, which promotes the closure stored in it
local function newcell()
  local cell
  return function(f) cell = f end, function() return cell end
end

local kinds = {
  {"table", function() return {{"deep"}} end,
    function(v) return v[1][1] == "deep" end},
  {"string", function() return ("s"):rep(300) end,
    function(v) return v == ("s"):rep(300) end},
  {"closure", function() local z = {"z"}; return function() return z end end,
    function(v) return v()[1] == "z" end},
  {"coroutine",
    function()
      return coroutine.create(function() local q = {"in"}; coroutine.yield(q) end)
    end,
    function(v) local _, q = coroutine.resume(v); return q[1] == "in" end},
  {"itself", function() return (coroutine.running()) end,
    function(v) return coroutine.status(v) == "suspended" end},
  {"number[]", function() return table.numarray(5, 1.5) end,
    function(v) return #v == 5 and v[5] == 1.5 end},
}

-- 'delay' is the number of collections between creating the closure and
-- abandoning the coroutine, to test closures of every age
local function test_closure(make, delay)
  local set, get = newcell()
  for i = 1, 3 do step() end
  local H = {}
  local function start()
    H.co = coroutine.create(function()
      local x
      set(function() return x end)
      coroutine.yield()
      x = make()
      coroutine.yield()
    end)
    assert(coroutine.resume(H.co))
  end
  local function abandon()
    assert(coroutine.resume(H.co))
    H.co = nil
  end
  start(); clean()
  for i = 1, delay do step() end
  abandon(); clean()
  churn()
  return get()()
end

-- an old closure joined to an open upvalue of a new coroutine
local function test_upvaluejoin(make)
  local function mk() local u; return function() return u end end
  local f = mk()
  for i = 1, 4 do step() end
  local function go()
    local co = coroutine.create(function()
      local x = make()
      debug.upvaluejoin(f, 1, function() return x end, 1)
      coroutine.yield()
    end)
    assert(coroutine.resume(co))
  end
  go(); clean()
  churn()
  return f()
end

for _, k in ipairs(kinds) do
  local name, make, check = k[1], k[2], k[3]
  for delay = 0, 4 do
    assert(check(test_closure(make, delay)), name)
  end
  assert(check(test_upvaluejoin(make)), name)
end

collectgarbage(oldmode)
print("GC-1 regression OK")
