-- #341: an assignment that has no value for a variable whose type does not allow nil must be rejected
local compiler = require 'compiler'

local function accept(code, want)
  local f = assert(compiler.load(code))
  local got = f()
  assert(got == want and math.type(got) == math.type(want), code .. ': ' .. tostring(got))
end

local function reject(code)
  assert(not pcall(compiler.load, code), 'not rejected: ' .. code)
end

-- the last expression is a call, so the number of values is only known at run time
local function run_error(code, msg)
  local f = assert(compiler.load(code))
  local ok, err = pcall(f)
  assert(not ok and err:find(msg, 1, true), code .. ': ' .. tostring(err))
end

local types = {
  { 'integer', '1' }, { 'number', '1.5' }, { 'table', '{}' }, { 'integer[]', '{1}' }, { 'number[]', '{1}' }
}
for _, t in ipairs(types) do
  local name, value = t[1], t[2]
  local decl = ('local x, y local a: %s, b: %s = %s, %s '):format(name, name, value, value)
  local g = 'local function g() return 1 end local function g0() end '
  for _, stmt in ipairs {
    'a, b = b', 'x, b = 1', 'x, y, b = 1, 2', 'x, a, b = 1', 'x, b, y = 1', 'x, b = nil',
    'x, b = (g())', 'x, b = g().y', 'x, b = g() or 1', 'if x then x, b = 1 end', 'for i = 1, 2 do x, b = i end'
  } do
    reject(g .. decl .. stmt)                                         -- local
    reject(g .. decl .. 'local function f() ' .. stmt .. ' end')      -- upvalue
  end
  reject(('local x local function f(b: %s) x, b = 1 end'):format(name)) -- parameter
  run_error(g .. decl .. 'x, b = g()', name .. ' expected')
  run_error(g .. decl .. 'x, b = 1, g0()', name .. ' expected')
  accept(decl .. 'a, b = b, a return 1', 1)
  accept(decl .. 'b, x = b return x', nil)
end

-- enough values
accept('local function g() return 1, 2 end local x local b: integer = 5 x, b = g() return b', 2)
accept('local b: integer, x = 5 b, x = 6 return b', 6)

-- types that allow nil, and variables without a type
accept('local x local s: string = "a" x, s = 1 return s', nil)
accept('local x local f: closure = function() end x, f = 1 return f', nil)
accept('local x, u = 1, 2 x, u = 1 return u', nil)
accept('local x, u = 1, 2 local function f() x, u = 1 end f() return u', nil)

-- fields and globals
accept('local x, t = 0, {5} x, t[1] = 1 return t[1]', nil)
accept('local x local t: table = {5} x, t[1] = 1 return t[1]', nil)
accept('local x gg = 1 x, gg = 1 return gg', nil)

-- a declaration gives the variable an initial value
accept('local a: integer, b: integer = 1 return b', 0)
accept('local a: integer, b: number = 1 return b', 0.0)
accept('local a: integer, b: integer[] = 1 return #b', 0)

print '121 Ok'
