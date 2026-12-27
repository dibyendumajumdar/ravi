-- Bug-8: run-time errors must report the line of the operation that failed
local pre = [[
local ia: integer[] = {1}; local fa: number[] = {1.0}; local h = {}
local ui: integer = 1; local uf: number = 1.0; local ut: table = {}
local uia: integer[] = {1}; local ufa: number[] = {1.0}
]]
local cases = {  -- name, declarations, statement that fails, text of the message
  {'// 0', 'local x = 0', 'return 1 // x', 'divide by zero'},
  {'% 0', 'local x = 0', 'return 1 % x', "'n%%0'"},
  {'typed // 0', 'local x: integer = 0', 'return 1 // x', 'divide by zero'},
  {'typed % 0', 'local x: integer = 0', 'return 1 % x', "'n%%0'"},
  {'for limit', 'local x = "a"', 'for i = 1, x do end', 'limit'},
  {'for step', 'local x = {}', 'for i = 1, 2, x do end', 'step'},
  {'for init', 'local x = {}', 'for i = x, 2 do end', 'init'},
  {'integer[] read', 'local a: integer[] = ia', 'return a[9]', 'out of bounds'},
  {'number[] read', 'local a: number[] = fa', 'return a[9]', 'out of bounds'},
  {'integer[] write', 'local a: integer[] = ia', 'a[9] = 1', 'out of bounds'},
  {'integer[] write any', 'local a: integer[] = ia; local x = h.x or 1', 'a[9] = x', 'out of bounds'},
  {'number[] write', 'local a: number[] = fa', 'a[9] = 1.0', 'out of bounds'},
  {'number[] write any', 'local a: number[] = fa; local x = h.x or 1', 'a[9] = x', 'out of bounds'},
  {'integer[] value', 'local a: integer[] = ia; local x = "z"', 'a[1] = x', 'integer'},
  {'number[] value', 'local a: number[] = fa; local x = "z"', 'a[1] = x', 'number'},
  {'any read', 'local a = ia', 'return a[9]', 'out of bounds'},
  {'any read key', 'local a, k = ia, h.x or 9', 'return a[k]', 'out of bounds'},
  {'any read number[]', 'local a, k = fa, h.x or 9', 'return a[k]', 'out of bounds'},
  {'any read bad key', 'local a, k = ia, {}', 'return a[k]', 'index a table value'},
  {'any write', 'local a = ia', 'a[9] = 1', 'out of bounds'},
  {'any write key', 'local a, k = fa, h.x or 9', 'a[k] = 1', 'out of bounds'},
  {'any write value', 'local a, x = ia, 1.5', 'a[1] = x', 'converted to integer'},
  {'any write number', 'local a, x = fa, "z"', 'a[1] = x', 'converted to number'},
  {'any write bad key', 'local a, k = ia, {}', 'a[k] = 1', 'index a table value'},
  {'array field', 'local a = ia', 'return a.x', 'index a table value'},
  {'array set field', 'local a = ia', 'a.x = 1', 'index a table value'},
  {'local integer', 'local x = 1.5', 'local y: integer = x', 'integer'},
  {'local number', 'local x = "z"', 'local y: number = x', 'number'},
  {'local table', 'local x = 1', 'local y: table = x', 'table'},
  {'local integer[]', 'local x = 1', 'local y: integer[] = x', 'integer%[%]'},
  {'local number[]', 'local x = 1', 'local y: number[] = x', 'number%[%]'},
  {'local string', 'local x = 1', 'local y: string = x', 'string'},
  {'local closure', 'local x = 1', 'local y: closure = x', 'closure'},
  {'local user type', 'local x = 1', 'local y: My.type = x', 'type mismatch'},
  {'assign integer', 'local x = 1.5; local y: integer = 1', 'y = x', 'integer'},
  {'assign number', 'local x = "z"; local y: number = 1.0', 'y = x', 'number'},
  {'assign table', 'local x = 1; local y: table = {}', 'y = x', 'table'},
  {'assign call integer', 'local y: integer = 1', 'y = tostring(1)', 'integer'},
  {'assign call number', 'local y: number = 1.0', 'y = tostring(1)', 'number'},
  {'assign call integer[]', 'local y: integer[] = ia', 'y = tostring(1)', 'integer%[%]'},
  {'assign call number[]', 'local y: number[] = fa', 'y = tostring(1)', 'number%[%]'},
  {'assign call table', 'local y: table = {}', 'y = tostring(1)', 'table'},
  {'upvalue integer', 'local x = 1.5', 'ui = x', 'integer'},
  {'upvalue number', 'local x = "z"', 'uf = x', 'number'},
  {'upvalue table', 'local x = 1', 'ut = x', 'table'},
  {'upvalue integer[]', 'local x = 1', 'uia = x', 'integer%[%]'},
  {'upvalue number[]', 'local x = 1', 'ufa = x', 'number%[%]'},
  {'constructor', 'local x = 1.5', 'local y: integer[] = {x}', 'integer'},
  {'cast', 'local x = 1.5', 'return @integer(x)', 'integer'},
  {'nil index', 'local x', 'return x.y', 'index a nil value'},
  {'nil call', 'local x', 'x()', 'call a nil value'},
  {'arithmetic', 'local x', 'return x + 1', 'arithmetic on a nil value'},
  {'comparison', 'local x = {}', 'return x < 1', 'compare'},
  {'concatenation', 'local x = {}', 'return x .. "a"', 'concatenate'},
}
local failed = 0
local function check(name, want, got, text, msg)
  if want ~= got or (text and not msg:find(text)) then
    failed = failed + 1
    print(string.format('%s: expected line %d, got %s: %s', name, want, tostring(got), tostring(msg)))
  end
end
local _, base = pre:gsub('\n', '')
for _, c in ipairs(cases) do
  -- first: nothing in the function has saved a position yet; later: a call has
  for _, lead in ipairs {'', 'tostring(1)\n\n', 'for i = 1, 2 do tostring(i)\nend\n'} do
    local src = pre .. 'return function()\n' .. c[2] .. '\n' .. lead .. c[3] .. '\nend\n'
    local _, n = lead:gsub('\n', '')
    local f = assert(load(src, '=x'))()
    for i = 1, 2 do
      local ok, msg = pcall(f)
      assert(not ok, c[1])
      check(c[1], base + 3 + n, tonumber(msg:match('^x:(%d+):')), c[4], msg)
    end
  end
end

-- a line reported for a function while it runs deferred functions, varargs or finalizers
local function line(level) return debug.getinfo(level + 1, 'l').currentline end
local src = [[
local line, get = ...
local got = {}
local function on_return(x)
  defer got[1] = line(2) end
  tostring(x)

  local y = x
  return
end
on_return(1)
local function on_block(x)
  do
    defer got[2] = line(2) end
    tostring(x)

    local y = x
  end
  return x
end
on_block(1)
return got]]
local ok, got = pcall(load(src, '=y'), line)
assert(ok, got)
check('defer at return', 8, got[1])
if got[2] < 16 or got[2] > 17 then check('defer at end of block', 17, got[2]) end

local function va(n, ...)
  tostring(n)
  if n == 0 then return 0 end

  return select('#', va(n - 1, n, ...))
end
assert(not pcall(va, 1e6))

do  -- finalizer that runs while a table is created
  local got
  local function f()
    setmetatable({}, {__gc = function() got = line(2) end})
    tostring(1)

    while not got do
      local t = {}
    end
  end
  local first = debug.getinfo(f, 'S').linedefined
  f()
  if got < first + 4 or got > first + 6 then check('finalizer', first + 5, got) end
end
if failed > 0 then error(failed .. ' lines are wrong') end
print('ok', #cases)
