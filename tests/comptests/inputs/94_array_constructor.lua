-- The elements of a typed array constructor are converted to the array's type,
-- or checked at runtime.
-- See Bug-27 in readthedocs/COMPILER_ISSUES.md

local function show(a)
    local s = {}
    for i = 1, #a do s[i] = tostring(a[i]) end
    return table.concat(s, ' ')
end

local function nums(a: number[], expected, what)
    local got = show(a)
    assert(got == expected, 'number[] ' .. what .. ': expected ' .. expected .. ' got ' .. got)
end

local function ints(a: integer[], expected, what)
    local got = show(a)
    assert(got == expected, 'integer[] ' .. what .. ': expected ' .. expected .. ' got ' .. got)
end

local function fails(what, f)
    assert(not pcall(f), what .. ': expected an error')
end

local x = 3
local i: integer = 4
local n: number = 2.0
local str = 'abc'
local t = { 7, 8.0 }
local function one() return 5 end
local function three() return 6, 7.0, 8 end
local function none() end

-- constants
do
    local a: number[] = { 1, 2, 3 }
    nums(a, '1.0 2.0 3.0', 'integer constants')
    local b: number[] = { 1, 2.5, -7 }
    nums(b, '1.0 2.5 -7.0', 'mixed constants')
    local c: integer[] = { 3.0, 4, -5.0 }
    ints(c, '3 4 -5', 'mixed constants')
end

-- variables and expressions
do
    local a: number[] = { x, i, n, i + 1, x * 2, #str, t[1], x and 1 or 2 }
    nums(a, '3.0 4.0 2.0 5.0 6.0 3.0 7.0 1.0', 'expressions')
    local b: integer[] = { x, i, n, i + 1, x * 2, #str, t[2], i / 2 }
    ints(b, '3 4 2 5 6 3 8 2', 'expressions')
end

-- calls: only the last element can give more than one value
do
    local a: number[] = { one(), 1 }
    nums(a, '5.0 1.0', 'call')
    local b: number[] = { three() }
    nums(b, '6.0 7.0 8.0', 'multiple values')
    local c: number[] = { 1, x, three() }
    nums(c, '1.0 3.0 6.0 7.0 8.0', 'multiple values at the end')
    local d: number[] = { three(), three() }
    nums(d, '6.0 6.0 7.0 8.0', 'multiple values twice')
    local e: number[] = { 1, (three()) }
    nums(e, '1.0 6.0', 'multiple values in parentheses')
    local f: number[] = { 1, none() }
    nums(f, '1.0', 'no values')

    local g: integer[] = { three() }
    ints(g, '6 7 8', 'multiple values')
    local h: integer[] = { 1, x, three() }
    ints(h, '1 3 6 7 8', 'multiple values at the end')
    local j: integer[] = { 1, none() }
    ints(j, '1', 'no values')
end

-- elements with a key
do
    local a: number[] = { [1] = 5, [2] = 6.5 }
    nums(a, '5.0 6.5', 'constant keys')
    local b: integer[] = { [1] = 5, [2] = 6.0 }
    ints(b, '5 6', 'constant keys')
    local k = 1
    local m: integer = 2
    local c: integer[] = { [k] = 5, [m] = x }
    ints(c, '5 3', 'variable keys')
end

-- casts, several variables, parameters and upvalues
do
    nums(@number[] { 1, x }, '1.0 3.0', 'cast')
    ints(@integer[] { 1.0, x }, '1 3', 'cast')
    local a: number[], b: integer[] = { 1, x }, { 2.0, x }
    nums(a, '1.0 3.0', 'first of two variables')
    ints(b, '2 3', 'second of two variables')
    local function make(p, q) local r: number[] = { p, q, x } return r end
    nums(make(1, 2.5), '1.0 2.5 3.0', 'parameters and an upvalue')
    a[3] = 4
    nums(a, '1.0 3.0 4.0', 'append')
end

-- constructors that are not for a typed array still create tables
do
    local u = { 1, 2 }
    local v: table = { 1.5, 2.5 }
    u.name = 'u'
    v.name = 'v'
    assert(u[2] == 2 and v[2] == 2.5 and u.name == 'u' and v.name == 'v', 'plain tables')
end

-- values and keys that are not valid
fails('fraction in integer[]', function() local a: integer[] = { n + 0.5 } return a end)
fails('constant fraction in integer[]', function() local a: integer[] = { 1, 2.5 } return a end)
fails('string in integer[]', function() local a: integer[] = { str } return a end)
fails('string in number[]', function() local a: number[] = { 1, str } return a end)
fails('nil in number[]', function() local a: number[] = { nil } return a end)
fails('boolean in number[]', function() local a: number[] = { true } return a end)
fails('table in number[]', function() local a: number[] = { t } return a end)
fails('string from a call', function()
    local function f() return 1, 'abc' end
    local a: number[] = { f() }
    return a
end)
fails('string key', function() local a: number[] = { name = 1 } return a end)
fails('string variable as key', function() local a: number[] = { [str] = 1.5 } return a end)
fails('float variable as key', function() local a: number[] = { [n] = 1.5 } return a end)
fails('key past the end', function() local a: integer[] = { [i] = 1 } return a end)

print '94 Ok'
