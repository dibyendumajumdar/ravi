-- Decimal literals up to the largest integer must be integers, and larger ones floats.
-- See Bug-15 in readthedocs/COMPILER_ISSUES.md

-- The expected values are given as text so that they are not compiled as literals
local function check(got, expected)
    assert(math.type(got) == 'integer' and got == math.tointeger(tonumber(expected)),
        'expected ' .. expected .. ' got ' .. tostring(got))
end

check(9223372036854775799, '0x7ffffffffffffff7')
check(9223372036854775800, '0x7ffffffffffffff8')
check(9223372036854775801, '0x7ffffffffffffff9')
check(9223372036854775802, '0x7ffffffffffffffa')
check(9223372036854775803, '0x7ffffffffffffffb')
check(9223372036854775804, '0x7ffffffffffffffc')
check(9223372036854775805, '0x7ffffffffffffffd')
check(9223372036854775806, '0x7ffffffffffffffe')
check(9223372036854775807, '0x7fffffffffffffff')
check(-9223372036854775807, '-0x7fffffffffffffff')
check(-9223372036854775807-1, '0x8000000000000000')

-- these do not fit in an integer
assert(math.type(9223372036854775808) == 'float' and 9223372036854775808 == 2^63)
assert(math.type(9223372036854775810) == 'float')
assert(math.type(92233720368547758070) == 'float')

assert(9223372036854775807 == math.maxinteger)
assert(9223372036854775806 ~= 9223372036854775807)
check(9223372036854775807 // 2, '0x3fffffffffffffff')
check(9223372036854775807 & 1, '1')

local i: integer = 9223372036854775807
check(i, '0x7fffffffffffffff')

-- the limit is below the largest integer because of Bug-9
local n = 0
for j = 9223372036854775804, 9223372036854775806 do
    n = n + 1
    check(j - 9223372036854775803, tostring(n))
end
assert(n == 3)

print '100 Ok'
