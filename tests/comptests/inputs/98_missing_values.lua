-- In a multiple assignment with too few values, the remaining fields, elements
-- and globals must be set to nil.
-- See Bug-29 in readthedocs/COMPILER_ISSUES.md

local function check(got, expected, what)
    assert(got == expected, what .. ': expected ' .. tostring(expected) .. ' got ' .. tostring(got))
end

-- elements and fields
do
    local x
    local t = { 11, 12, 13, a = 14, s = { b = 15 } }
    x, t[1] = 1
    check(x, 1, 'x')
    check(t[1], nil, 't[1]')
    check(t[2], 12, 't[2] is unchanged')
    x, t.a = 2
    check(x, 2, 'x')
    check(t.a, nil, 't.a')
    x, t.s.b = 3
    check(t.s.b, nil, 't.s.b')
    t[1], t[2], t[3] = 4, 5
    check(t[1], 4, 't[1] = 4')
    check(t[2], 5, 't[2] = 5')
    check(t[3], nil, 't[3]')
    t[1], t[2] = nil
    check(next(t), 's', 'only t.s is left')
end

-- variables as keys, including one assigned by the same statement
do
    local t = { 11, 12, 13, a = 14 }
    local x
    local k, i = 'a', 1
    local n: integer = 2
    x, t[k] = 1
    check(t.a, nil, 'string key')
    i, t[i] = 5
    check(i, 5, 'i')
    check(t[1], nil, 'key assigned by the same statement')
    n, t[n] = 6
    check(n, 6, 'n')
    check(t[2], nil, 'integer key')
    check(t[3], 13, 't[3] is unchanged')
end

-- different kinds of last expression
do
    local t = { 1, 2, 3, 4, 5, 6 }
    local x
    local function two() return 21, 22 end
    local function none() end
    x, t[1] = (two())
    check(x, 21, 'call in parentheses')
    check(t[1], nil, 'call in parentheses, t[1]')
    x, t[2] = x + 1
    check(x, 22, 'sum')
    check(t[2], nil, 'sum, t[2]')
    x, t[3] = 'a' .. 'b'
    check(x, 'ab', 'concatenation')
    check(t[3], nil, 'concatenation, t[3]')
    x, t[4] = t[5]
    check(x, 5, 'element')
    check(t[4], nil, 'element, t[4]')
    t[5], t[6] = 7, none()
    check(t[5], 7, 'call without results')
    check(t[6], nil, 'call without results, t[6]')
    t[1], t[2], t[3] = two()
    check(t[1] + t[2], 43, 'call with two results')
    check(t[3], nil, 'call with two results, t[3]')
end

-- globals and _ENV
do
    local x
    bug29_a, bug29_b = 1, 2
    x, bug29_a = 3
    check(bug29_a, nil, 'global')
    bug29_a, bug29_b = 4
    check(bug29_a, 4, 'first global')
    check(bug29_b, nil, 'second global')
    bug29_a = nil
    local e = { y = 1 }
    do
        local _ENV = e
        x, y = 5
    end
    check(e.y, nil, 'local _ENV')
end

-- methods, upvalues and loops
do
    local o = { a = 1, b = 2 }
    function o:clear() self.a, self.b = nil end
    o:clear()
    check(o.a, nil, 'self.a')
    check(o.b, nil, 'self.b')
    local t = { 1, 2, 3 }
    local x
    local function upvalue() x, t[1] = 4 end
    upvalue()
    check(x, 4, 'upvalue')
    check(t[1], nil, 'upvalue table')
    for i = 2, 3 do x, t[i] = i end
    check(next(t), nil, 'loop')
end

-- the store of nil runs metamethods
do
    local key, value = nil, 1
    local m = setmetatable({}, { __newindex = function(_, k, v) key = k value = v end })
    local x
    x, m.q = 1
    check(key, 'q', '__newindex key')
    check(value, nil, '__newindex value')
end

-- typed tables and arrays; an array element cannot be nil
do
    local x
    local t: table = { 1, a = 2 }
    x, t[1] = 1
    x, t.a = 1
    check(next(t), nil, 'typed table')
    local a: integer[] = { 5 }
    check(pcall(function() x, a[1] = 1 end), false, 'integer[]')
    check(a[1], 5, 'integer[] is unchanged')
    local b: number[] = { 5 }
    check(pcall(function() x, b[1] = 1 end), false, 'number[]')
end

print '98 Ok'
