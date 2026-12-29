-- #342: a captured integer or number that is declared without a value must be 0, not nil
-- The variables are read with debug.getupvalue too, as compiled code does not look at the type tag
local getupvalue, mtype = debug.getupvalue, math.type

local function check(f, kind)
  local _, v = getupvalue(f, 1)
  assert(mtype(v) == kind and v == 0, tostring(v))
  v = f()
  assert(mtype(v) == kind and v == 0, tostring(v))
end

-- leave other values in the registers
local function fill() local a, b, c, d, e, f = 'a', {}, 1.5, 'd', {}, 77 return f end

do
  fill()
  local i: integer
  local n: number
  check(function() return i end, 'integer')
  check(function() return n end, 'float')
end

-- variables without a value after others that have one
do
  local a, i: integer, n: number = 'x'
  check(function() return i end, 'integer')
  check(function() return n end, 'float')
end

-- set again each time the declaration is executed
for k = 1, 3 do
  local s = 'str' .. k
  local i: integer
  local n: number
  check(function() return i end, 'integer')
  check(function() return n end, 'float')
  i = k
  n = k + 0.5
  assert(i == k and n == k + 0.5)
end

do
  local k = 0
  ::again::
  do
    local i: integer
    check(function() return i end, 'integer')
    i = 5
  end
  k = k + 1
  if k < 3 then goto again end
end

-- used in calculations, and from a function two levels down
do
  local i: integer
  local n: number
  local function add(x: integer)
    return function() i = i + x n = n + x end
  end
  add(1)() add(2)()
  assert(mtype(i) == 'integer' and i == 3)
  assert(mtype(n) == 'float' and n == 3.0)
end

-- types that allow nil, and variables without a type, are still nil
do
  local x
  local s: string
  local c: closure
  local a, b = 1
  local function get() return x, s, c, b end
  local p, q, r, t = get()
  assert(p == nil and q == nil and r == nil and t == nil)
  local function clear() a, x = 2 end
  x = 1
  clear()
  assert(a == 2 and x == nil)
end

-- arrays and tables are created
do
  local i: integer[]
  local n: number[]
  local t: table
  local function get() return i, n, t end
  local p, q, r = get()
  assert(ravitype(p) == 'integer[]' and ravitype(q) == 'number[]' and ravitype(r) == 'table')
end

print '122 Ok'
