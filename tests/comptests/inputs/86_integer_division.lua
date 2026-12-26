-- The '/' operator always produces a float, even when both operands are integers.
-- Integer operands are converted to floats before dividing, so a zero divisor
-- gives inf or nan rather than an error.
-- See Bug-2 in readthedocs/COMPILER_ISSUES.md

local function check(got, expected, what)
    assert(math.type(got) == 'float', what .. ': expected a float, got ' .. tostring(math.type(got)))
    assert(got == expected, what .. ': expected ' .. tostring(expected) .. ' got ' .. tostring(got))
end

-- untyped locals holding integers
do
    local a, b = 7, 2
    check(a / b, 3.5, 'untyped')
    local c, d = 7, 3
    check(c / d, 7.0 / 3.0, 'untyped inexact')
end

-- typed integer locals
do
    local a: integer, b: integer = 7, 2
    check(a / b, 3.5, 'typed')
    check(a / 2, 3.5, 'typed / constant')
    check(7 / b, 3.5, 'constant / typed')
    local c: integer, d: integer = 7, 3
    check(c / d, 7.0 / 3.0, 'typed inexact')
end

-- negative operands
do
    local a: integer, b: integer = -7, 2
    check(a / b, -3.5, 'negative dividend')
    check(-a / -b, -3.5, 'negative divisor')
    check(a / -b, 3.5, 'both negative')
end

-- exact quotients are still floats
do
    local a: integer, b: integer = 6, 3
    local c = a / b
    check(c, 2.0, 'exact')
    assert(math.type(c) == 'float')
end

-- integer array elements and the numeric for index
do
    local x: integer[] = { 7, 2 }
    check(x[1] / x[2], 3.5, 'array elements')
    local r = {}
    for i = 1, 3 do r[i] = i / 2 end
    check(r[1], 0.5, 'for index 1')
    check(r[2], 1.0, 'for index 2')
    check(r[3], 1.5, 'for index 3')
end

-- the result stored in various places
do
    local a: integer, b: integer = 7, 2
    local t = {}
    t.x = a / b
    check(t.x, 3.5, 'table field')
    local c = a / b
    local function g() return c end
    check(g(), 3.5, 'escaping local')
    local n: number = a / b
    check(n, 3.5, 'number local')
    assert(tostring(a / b) == '3.5', 'argument')
end

-- division by zero and math.mininteger / -1 must not crash
do
    local one: integer, zero: integer, minus_one: integer = 1, 0, -1
    check(one / zero, math.huge, '1 / 0')
    check(minus_one / zero, -math.huge, '-1 / 0')
    local z: integer = 0
    local nan = z / zero
    assert(math.type(nan) == 'float' and nan ~= nan, '0 / 0')
    local m: integer = math.mininteger
    check(m / minus_one, 2.0 ^ 63, 'mininteger / -1')
    local u, v = 5, 0
    check(u / v, math.huge, 'untyped 5 / 0')
end

-- integers above 2^53: each operand is converted to a float first, as in Lua
do
    local a: integer, b: integer = 4611686018427387905, 3  -- 2^62 + 1
    check(a / b, 4611686018427387904.0 / 3.0, 'large')
    local c: integer, d: integer = 9007199254740993, 1     -- 2^53 + 1
    check(c / d, 9007199254740992.0, 'large exact')
end

-- Controls: these forms were already correct

do
    local a: integer, b: integer = 7, 2
    local q = a // b
    assert(q == 3 and math.type(q) == 'integer', '// stays integer')
    local f: number = 7.0
    check(f / b, 3.5, 'number / integer')
    check(a / 2.0, 3.5, 'integer / float constant')
    local g: number = 2.0
    check(f / g, 3.5, 'number / number')
    local u, v = 7, 2.0
    check(u / v, 3.5, 'untyped mixed')
    check(7 / 2, 3.5, 'constant folded')
end

print '86 Ok'
