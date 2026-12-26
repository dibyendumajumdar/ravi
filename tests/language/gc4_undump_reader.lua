-- GC-4 #317: a binary chunk loaded through a reader function that runs the
-- collector used strings and nested functions that had been freed

local oldmode = collectgarbage("incremental")
local oldpause = collectgarbage("setpause", 100)
local oldstepmul = collectgarbage("setstepmul", 100)
-- returns a chunk with strings that nothing else refers to: constants, names of
-- variables, upvalues and types, and nested functions
local function makechunk(id, n, strip)
  local t = {}
  for i = 1, n do
    local s = id .. "_" .. i
    t[#t + 1] = string.format([[
      local v_%s = 'k_%s'
      t[#t + 1] = function (p_%s: T_%s)
        return function () return v_%s, '%s', p_%s end
      end]], s, s, s, s, s, string.rep("L" .. s, 20), s)
  end
  local src = "local t = {} " .. table.concat(t, "\n") .. " return t"
  return string.dump(assert(load(src, "=src_" .. id .. string.rep("s", 60))), strip)
end
local function loadchunk(bin, size, collect)
  local i = 1
  return assert(load(function()
    collect()
    local s = bin:sub(i, i + size - 1)
    i = i + size
    return s
  end, "x", "b"))
end
local function check(id, size, n, strip, collect, finish)
  local bin = makechunk(id, n, strip)
  collectgarbage()  -- only 'bin' is left
  local fn = loadchunk(bin, size, collect)
  finish()
  local junk = {}
  for i = 1, 200 do junk[i] = id .. "junk" .. i end
  assert(string.dump(fn, strip) == bin)
  assert(#fn() == n)
end
local function step() collectgarbage("step", 0) end
local function full() collectgarbage() end
do  -- a complete collection at each read
  check("full", 7, 3, false, full, full)
  check("fullstrip", 7, 3, true, full, full)
end
do  -- incremental, at many points of the cycle
  collectgarbage("incremental", 0, 0, 6)
  local live = {}
  for i = 1, 500 do live[i] = {i} end
  for r = 1, 30 do check("inc" .. r, 10 + r, 10, r % 3 == 0, step, full) end
  collectgarbage("incremental", 0, 0, 13)
end
do  -- generational
  collectgarbage("generational")
  for r = 1, 10 do check("gen" .. r, 10 + r, 5, r % 3 == 0, step, step) end
end
collectgarbage("incremental")
collectgarbage("setpause", oldpause)
collectgarbage("setstepmul", oldstepmul)
collectgarbage(oldmode)
print("GC-4 regression OK")
