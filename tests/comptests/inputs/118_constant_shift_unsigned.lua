-- #335: a right shift of a constant must fill the free bits with zeros
local compiler = require 'compiler'

local function check(code, want)
  local f = assert(compiler.load(code))
  local got = f()
  assert(got == want and math.type(got) == 'integer', code .. ': ' .. tostring(got))
end

check('return -1 >> 1', 0x7fffffffffffffff)
check('return -1 >> 63', 1)
check('return -1 >> 64', 0)
check('return -1 >> 0', -1)
check('return -8 << -1', 0x7ffffffffffffffc)
check('return -8 >> 2.0', 0x3ffffffffffffffe)
check('return ~0 >> 60', 15)
check('return -1 >> 1 >> 1', 0x3fffffffffffffff)
check('return 0x8000000000000000 >> 63', 1)
check('local x: integer = -1 >> 1 return x', 0x7fffffffffffffff)
check('return 255 >> 4', 15)
-- left shifts
check('return -1 >> -1', -2)
check('return -5 << 1', -10)
check('return -1 << 63', 0x8000000000000000)
check('return 1 << 63', 0x8000000000000000)
check('return 0x7fffffffffffffff << 1', -2)
check('return -1 << 64', 0)
-- the same as for a variable
check('local x = -1 return (x >> 1) - (-1 >> 1)', 0)

print 'OK'
