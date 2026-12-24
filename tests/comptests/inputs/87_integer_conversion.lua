-- A float with an integral value is converted when it is stored in an 'integer'
-- variable or cast with @integer; the result must be an integer with that value.
-- See Bug-5 and Bug-6 in readthedocs/COMPILER_ISSUES.md

local function check(got, expected, what)
    assert(math.type(got) == 'integer', what .. ': expected an integer, got ' .. tostring(math.type(got)))
    assert(got == expected, what .. ': expected ' .. tostring(expected) .. ' got ' .. tostring(got))
end

local function two() return 2.0 end
local function twothree() return 2.0, 3.0 end

-- assignment to an existing integer local
do
    local t = { 2.0 }
    local x: integer = 1
    x = two()
    check(x, 2, 'assign call')
    x = 1
    x = t[1]
    check(x, 2, 'assign table element')
    check(x + 1, 3, 'arithmetic after assign')
    assert(math.type(t[1]) == 'float', 'source table element is unchanged')
    x = 1
    local y = t[1]
    x = y
    check(x, 2, 'assign untyped local')
    local a: integer[] = { 10, 20, 30 }
    check(a[x], 20, 'array index after assign')
end

-- initialisation
do
    local t = { 2.0 }
    local a: integer = two()
    check(a, 2, 'init call')
    local b: integer = t[1]
    check(b, 2, 'init table element')
    local y = t[1]
    local c: integer = y
    check(c, 2, 'init untyped local')
end

-- multiple results
do
    local a: integer, b: integer = twothree()
    check(a, 2, 'init multiple 1')
    check(b, 3, 'init multiple 2')
    a, b = 0, 0
    a, b = twothree()
    check(a, 2, 'assign multiple 1')
    check(b, 3, 'assign multiple 2')
end

-- a local captured by a closure
do
    local x: integer = 1
    local function g() return x end
    x = two()
    check(g(), 2, 'captured local')
    local t = { x }
    check(t[1], 2, 'captured local in table')
end

-- integer upvalue (Bug-6)
do
    local x: integer = 1
    local function set(v) x = v end
    set(2.0)
    check(x, 2, 'upvalue')
    local t = { x }
    check(t[1], 2, 'upvalue in table')
    check(x + 1, 3, 'upvalue arithmetic')
    assert(x .. '' == '2', 'upvalue concat')
end

-- integer parameter (Bug-6)
do
    local function ret(a: integer) return a end
    check(ret(3.0), 3, 'param return')
    local function intable(a: integer) local t = { a } return t[1] end
    check(intable(3.0), 3, 'param in table')
    local function concat(a: integer) return a .. '' end
    assert(concat(3.0) == '3', 'param concat')
    local function captured(a: integer) return function() return a end end
    check(captured(3.0)(), 3, 'param captured')
    local function loop(n: integer)
        local s = 0
        for i = 1, n do
            s = s + i
            assert(i <= 3, 'loop limit was not converted')
        end
        return s
    end
    check(loop(3.0), 6, 'param as loop limit')
end

-- @integer cast
do
    local t = { 2.0 }
    check(@integer(two()), 2, 'cast call')
    check(@integer(t[1]), 2, 'cast table element')
    local y = t[1]
    local x = @integer(y)
    check(x, 2, 'cast local')
end

-- casting an upvalue does not change the upvalue
do
    local t = { 2.0, 2 }
    local y, z = t[1], t[2]
    local function toint() return @integer(y) end
    check(toint(), 2, 'cast upvalue')
    assert(math.type(y) == 'float' and y == 2.0, '@integer changed the upvalue')
    local function tonum() return @number(z) end
    local n = tonum()
    assert(math.type(n) == 'float' and n == 2.0, '@number of an upvalue')
    check(z, 2, '@number changed the upvalue')
    local d: integer = 2
    local function typed() return @number(d) end
    n = typed()
    assert(math.type(n) == 'float' and n == 2.0, '@number of an integer upvalue')
    check(d, 2, '@number changed the integer upvalue')
end

-- limits
do
    local t = { -0.0, 2.0 ^ 53, -(2.0 ^ 63) }
    local x: integer = 1
    x = t[1]
    check(x, 0, '-0.0')
    x = t[2]
    check(x, 9007199254740992, '2^53')
    x = t[3]
    check(x, math.mininteger, '-2^63')
end

-- values that cannot be converted are errors
do
    local function assign(v) local x: integer = 1 x = v return x end
    local function cast(v) return @integer(v) end
    local function param(v: integer) return v end
    local zero, zero2 = 0.0, 0.0
    local nan = zero / zero2
    for _, f in ipairs({ assign, cast, param }) do
        assert(not pcall(f, 2.5), '2.5')
        assert(not pcall(f, 2.0 ^ 63), '2^63')
        assert(not pcall(f, math.huge), 'inf')
        assert(not pcall(f, nan), 'nan')
        assert(not pcall(f, '2'), 'string')
        assert(not pcall(f, nil), 'nil')
    end
end

-- Controls: integers and number locals were already correct
do
    local t = { 7, 2 }
    local x: integer = 1
    x = t[1]
    check(x, 7, 'integer value')
    local n: number = 1.5
    n = t[2]
    assert(math.type(n) == 'float' and n == 2.0, 'number local')
end

print '87 Ok'
