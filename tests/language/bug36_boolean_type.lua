-- COMPILER_ISSUES.md Bug-36, and #214: 'boolean' is not a predefined type. Like any other
-- unknown type name it is the name of a user-defined type, so a value must have the metatable
-- that is registered under that name.

local loaders = { load } -- uses the parser of the interpreter
-- the new compiler may not be in the build
local has_compiler, compiler = pcall(require, 'compiler')
if has_compiler and type(compiler) == 'table' then
  loaders[2] = function(code)
    local ok, f, msg = pcall(compiler.load, code)
    if ok then return f, msg end
    return nil, f
  end
end

-- the same code must behave in the same way for 'boolean' and for another unknown name
local function each_name(f)
  f('boolean')
  f('some_unknown_type')
end

local MT = {}
local object = setmetatable({}, MT)

for _, loader in ipairs(loaders) do
  each_name(function(name)
    local function compile(code)
      code = code:gsub('TYPE', name)
      return assert(loader(code)), code
    end

    -- the value is checked at run time
    local checked = {
      'local function f(b: TYPE) return b end return f(...)',
      'local v = ... local b: TYPE = v return b',
      'local v = ... local b: TYPE b = v return b',
      'local v = ... local b: TYPE local function f() b = v end f() return b',
      'local v = ... return @TYPE(v)',
    }
    for _, body in ipairs(checked) do
      -- the new compiler does not support var args
      local f, code = compile('return function(v) ' .. body:gsub('local v = %.%.%. ', ''):gsub('%.%.%.', 'v') .. ' end')
      f = f()
      for _, value in ipairs { true, false, 1, 'a', {}, object } do
        local ok, msg = pcall(f, value)
        assert(not ok and msg:find('type mismatch', 1, true), code .. ': ' .. tostring(value))
      end
      assert(f(nil) == nil, code) -- nil is always allowed

      -- a type registered under this name is accepted
      debug.getregistry()[name] = MT
      local ok, result = pcall(f, object)
      local ok2 = pcall(f, true)
      debug.getregistry()[name] = nil
      assert(ok and result == object, code)
      assert(not ok2, code)
    end
  end)
end

-- a constant is rejected, at compile time or at run time
for _, loader in ipairs(loaders) do
  each_name(function(name)
    local f = loader('local b: ' .. name .. ' = true return b')
    assert(not f or not pcall(f))
  end)
end

print('OK')
