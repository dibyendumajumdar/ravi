-- Float constants must keep their exact value, and infinity and NaN must compile.
-- See Bug-25 and Bug-10 in readthedocs/COMPILER_ISSUES.md

-- The expected values are given as text so that they are not compiled as constants
local function check(got, expected, what)
    local value = tonumber(expected)
    assert(math.type(got) == 'float' and got == value,
        what .. ': expected ' .. expected .. ' got ' .. string.format('%.17g', got))
end

local function isnan(x) return x ~= x end

-- constants assigned to existing elements
do
    local a: number[] = table.numarray(8, 0.0)
    a[1] = 123456789.0
    a[2] = 0.1234567890123
    a[3] = -123456789.125
    a[4] = 1.7976931348623157e308
    a[5] = 2.2250738585072014e-308
    a[6] = 9007199254740991.0
    a[7] = 1234567.0
    a[8] = 0.1
    check(a[1], '123456789.0', 'store 1')
    check(a[2], '0.1234567890123', 'store 2')
    check(a[3], '-123456789.125', 'store 3')
    check(a[4], '1.7976931348623157e308', 'store 4')
    check(a[5], '2.2250738585072014e-308', 'store 5')
    check(a[6], '9007199254740991.0', 'store 6')
    check(a[7], '1234567.0', 'store 7')
    check(a[8], '0.1', 'store 8')
end

-- constants in a constructor
do
    local a: number[] = { 0.1234567890123, 3.14159265358979, 123456789.5 }
    check(a[1], '0.1234567890123', 'constructor 1')
    check(a[2], '3.14159265358979', 'constructor 2')
    check(a[3], '123456789.5', 'constructor 3')
end

-- constants appended to the array
do
    local a: number[] = {}
    a[1] = 3.14159265358979
    a[2] = 1e300
    a[3] = 1.23456789e-300
    check(a[1], '3.14159265358979', 'append 1')
    check(a[2], '1e300', 'append 2')
    check(a[3], '1.23456789e-300', 'append 3')
end

-- constant expressions, variable keys, parameters and upvalues
do
    local a: number[] = table.numarray(3, 0.0)
    local i: integer = 2
    a[1] = 1 / 3
    a[i] = 987654321.5
    check(a[1], '0.33333333333333333', 'constant expression')
    check(a[2], '987654321.5', 'variable key')
    local function param(p: number[]) p[3] = 0.1234567890123 end
    param(a)
    check(a[3], '0.1234567890123', 'parameter')
    local function upval() a[3] = 123456789.0 end
    upval()
    check(a[3], '123456789.0', 'upvalue')
end

-- integer constants are converted
do
    local a: number[] = { 0.0 }
    a[1] = 123456789
    check(a[1], '123456789.0', 'integer constant')
end

-- the sign of zero is kept
do
    local function negzero() local a: number[] = { -0.0 } return a[1] end
    assert(1.0 / negzero() < 0, 'negative zero')
end

-- infinity and NaN in a number[]
do
    local a: number[] = { 1e999, -1e999, 0/0 }
    assert(a[1] == math.huge and a[2] == -math.huge and isnan(a[3]), 'constructor inf and nan')
    a[1] = -(1/0)
    a[2] = 1/0
    a[3] = 1.0
    a[3] = 0/0
    a[4] = 1/0
    a[5] = 0/0
    assert(a[1] == -math.huge and a[2] == math.huge and isnan(a[3]), 'store inf and nan')
    assert(a[4] == math.huge and isnan(a[5]), 'append inf and nan')
end

-- infinity and NaN elsewhere
do
    local function inf() return 1/0 end
    local function nan() return 0/0 end
    local function pow() return 2^1024 end
    local function mul() return 1e308 * 10 end
    assert(inf() == math.huge, 'return 1/0')
    assert(isnan(nan()), 'return 0/0')
    assert(pow() == math.huge, 'return 2^1024')
    assert(mul() == math.huge, 'return 1e308 * 10')
    local x = -(1/0)
    assert(x == -math.huge, 'local -(1/0)')
    local n: number = 1/0
    assert(n + 1 == math.huge, 'typed local')
    local t = { 1/0, -(1/0), 0/0 }
    assert(t[1] == math.huge and t[2] == -math.huge and isnan(t[3]), 'table constructor')
    assert(1/0 > 5, 'comparison')
end

print '92 Ok'
