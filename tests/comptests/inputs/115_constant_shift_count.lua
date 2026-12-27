-- #285: a shift by a negative constant generated invalid C
local compiler = require 'compiler'

local function check(code, want)
  local f = assert(compiler.load(code))
  local got = f()
  assert(got == want and math.type(got) == math.type(want), code .. ': ' .. tostring(got))
end

for _, x in ipairs {1, -5, 0, math.maxinteger, math.mininteger} do
  for _, n in ipairs {0, 1, 4, 63, 64, 65, 100, math.maxinteger} do
    local decl = 'local x: integer = ' .. (x == math.mininteger and '0x8000000000000000' or x) .. ' '
    check(decl .. 'return x >> -' .. n, x << n)
    check(decl .. 'return x << -' .. n, x >> n)
    check(decl .. 'return x >> ' .. n, x >> n)
    check(decl .. 'return x << ' .. n, x << n)
    check(decl .. 'local n: integer = -' .. n .. ' return x >> n', x << n)
  end
  check('local x: integer = ' .. (x == math.mininteger and '0x8000000000000000' or x) .. ' return x >> 0x8000000000000000', 0)
end
check('local x: integer = 1 local t = {} t[1] = x >> -4 return t[1]', 16)
check('local x: integer = 1 local y = x >> -4 local function f() return y end return f()', 16)
check('local n: integer = 2 return 1 >> -n', 4)

print 'OK'
