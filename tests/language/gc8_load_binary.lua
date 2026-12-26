-- GC-8 #321: loading a binary chunk, or a chunk with 'compiler.load', did not
-- run the collector

local oldmode = collectgarbage("incremental")

local t = {}
for i = 1, 200 do t[i] = "local v" .. i .. "='value" .. i .. "'" end
t[#t + 1] = "return v1 .. v200"
local source = "do " .. table.concat(t, " ") .. " end"
source = source:gsub("local v(%d+)=", "V[%1]="):gsub("return v1 .. v200", "return V[1] .. V[200]")
source = "local V = {} " .. source
local binary = string.dump(assert(load(source)))
local truncated = binary:sub(1, -10)

local filename = os.tmpname()
local file = assert(io.open(filename, "wb"))
file:write(binary)
file:close()

local ways = {
  function() return load(binary, "chunk", "b") end,
  function()
    local done
    return load(function()
      if not done then done = true; return binary end
    end, "chunk", "b")
  end,
  function() return loadfile(filename, "b") end,
}

-- loads that create about 100 times the initial memory
local function check(f)
  collectgarbage()
  collectgarbage()
  local before = collectgarbage("count")
  local max = 0
  for i = 1, 500 do
    f()
    max = math.max(max, collectgarbage("count"))
  end
  assert(max < before * 10)
end

for _, mode in ipairs{"incremental", "generational"} do
  collectgarbage(mode)
  for _, way in ipairs(ways) do
    check(function() assert(way()) end)
    assert(way()() == "value1value200")
  end
  -- a chunk with an error
  check(function() assert(not load(truncated, "chunk", "b")) end)

  -- a finalizer that runs in 'load' and loads another chunk
  local count = 0
  local function new()
    setmetatable({}, {__gc = function()
      if load(binary, "chunk", "b")() == "value1value200" then count = count + 1 end
      if count < 5 then new() end
    end})
  end
  new()
  local i = 0
  while count < 5 do
    i = i + 1
    assert(i < 100000)
    assert(load(binary, "chunk", "b"))
  end
end

os.remove(filename)

if compiler then
  -- compiling is slow, so check that the collector frees an object instead of
  -- checking the size of the memory
  local source = "local a = 10 return function() return a end"
  local file = assert(io.open(filename, "w"))
  file:write(source)
  file:close()

  local function checkcompiler(f)
    collectgarbage()
    collectgarbage()
    local weak = setmetatable({{}}, {__mode = "v"})
    local n = 0
    while weak[1] do
      n = n + 1
      assert(n <= 100)
      f()
    end
  end

  for _, mode in ipairs{"incremental", "generational"} do
    collectgarbage(mode)
    -- start a new cycle at once
    local pause = collectgarbage("setpause", 100)
    local stepmul = collectgarbage("setstepmul", 1000)
    checkcompiler(function() assert(compiler.load(source)) end)
    checkcompiler(function() assert(compiler.loadfile(filename)) end)

    -- a finalizer that runs in 'compiler.load' and compiles another chunk
    local result
    setmetatable({}, {__gc = function() result = compiler.load(source)()() end})
    local n = 0
    while not result do
      n = n + 1
      assert(n <= 100)
      assert(compiler.load(source)()() == 10)
    end
    assert(result == 10)
    collectgarbage("setpause", pause)
    collectgarbage("setstepmul", stepmul)
  end
  os.remove(filename)
end

collectgarbage(oldmode)
print("GC-8 regression OK")
