-- The values in a multiple assignment must all be evaluated before any of the
-- assignments is performed, including the values of integer and number locals.
-- See Bug-28 in readthedocs/COMPILER_ISSUES.md

local function check(what, expected, values)
    local got = table.concat(values, ' ')
    assert(got == expected, what .. ': expected ' .. expected .. ' got ' .. got)
end

-- integer locals
do
    local a: integer, b: integer, c: integer = 1, 2, 3
    a, b = b, a
    check('swap', '2 1 3', { a, b, c })
    a, b = (b), (a)
    check('swap in parentheses', '1 2 3', { a, b, c })
    a, b, c = b, c, a
    check('rotate left', '2 3 1', { a, b, c })
    a, b, c = c, a, b
    check('rotate right', '1 2 3', { a, b, c })
    a, b = 5, a
    check('constant', '5 1 3', { a, b, c })
    a, b = a + b, a
    check('sum', '6 5 3', { a, b, c })
    a, b = -b, a
    check('negate', '-5 6 3', { a, b, c })
    a, b = b, a, c
    check('extra value', '6 -5 3', { a, b, c })
end

-- number locals
do
    local a: number, b: number, c: number = 1.5, 2.5, 3.5
    a, b = b, a
    check('number swap', '2.5 1.5 3.5', { a, b, c })
    a, b, c = b, c, a
    check('number rotate', '1.5 3.5 2.5', { a, b, c })
    a, b = a + b, a
    check('number sum', '5.0 1.5 2.5', { a, b, c })
end

-- values stored in tables, arrays and untyped locals
do
    local a: integer, b: integer = 1, 2
    local t = {}
    a, t[1] = 5, a
    check('table element', '5 1', { a, t[1] })
    a, t.x, b = b, a, a
    check('table field', '2 5 5', { a, t.x, b })
    local x
    a, x = 7, a
    check('untyped local', '7 2', { a, x })
    local v: integer[] = { 4, 5, 6 }
    local i: integer, j: integer = 1, 3
    i, j, v[i], v[j] = j, i, v[j], v[i]
    check('integer[]', '3 1 6 5 4', { i, j, v[1], v[2], v[3] })
end

-- calls, and a local captured by a closure
do
    local a: integer, b: integer, c: integer = 1, 2, 3
    local function same(x) return x end
    a, b, c = b, same(a), a
    check('call', '2 1 1', { a, b, c })
    local d: integer, e: integer = 1, 2
    local function get() return e end
    d, e = e, d
    check('one local captured', '2 1 1', { d, e, get() })
end

-- parameters
do
    local function f(a: integer, b: number, c: integer)
        local d: integer = 9
        a, c, d = d, a, c
        return a, b, c, d
    end
    check('parameters', '9 2.5 1 3', { f(1, 2.5, 3) })
end

-- loops
do
    local a: integer, b: integer = 0, 1
    for i = 1, 50 do a, b = b, a + b end
    check('fibonacci', '12586269025 20365011074', { a, b })
    a, b = 1071, 462
    while b ~= 0 do a, b = b, a % b end
    check('gcd', '21 0', { a, b })
    a, b = 1, 2
    for i = 1, 3 do a, b = b, a end
    check('repeated swap', '2 1', { a, b })
    for i = 1, 5 do a, b = i, a end
    check('loop index', '5 4', { a, b })
    if a > b then a, b = b, a end
    check('conditional swap', '4 5', { a, b })
end

print '97 Ok'
