-- The table and key of every target in a multiple assignment must be evaluated
-- before any of the assignments is performed.
-- See Bug-8 in readthedocs/COMPILER_ISSUES.md

local function check(got, expected, what)
    assert(got == expected, what .. ': expected ' .. tostring(expected) .. ' got ' .. tostring(got))
end

-- the key is assigned by the same statement
do
    local t = {}
    local i = 1
    i, t[i] = i + 1, 20
    check(i, 2, 'untyped key, i')
    check(t[1], 20, 'untyped key, t[1]')
    check(t[2], nil, 'untyped key, t[2]')
    t[i], i = 30, i + 1
    check(i, 3, 'key assigned last, i')
    check(t[2], 30, 'key assigned last, t[2]')
end
do
    local t = {}
    local i: integer = 1
    i, t[i] = i + 1, 20
    check(t[1], 20, 'integer key')
    local n: number = 1.5
    n, t[n] = n + 1, 30
    check(t[1.5], 30, 'number key')
    local k = 'a'
    k, t[k] = 'b', 40
    check(t.a, 40, 'string key')
    check(t.b, nil, 'string key, new value')
    local s: string = 'c'
    s, t[s] = 'd', 50
    check(t.c, 50, 'typed string key')
end
do
    local a: integer[] = { 1, 2, 3 }
    local i: integer = 1
    i, a[i] = i + 1, 20
    check(a[1], 20, 'integer[] a[1]')
    check(a[2], 2, 'integer[] a[2]')
    local b: number[] = { 1, 2, 3 }
    i, b[i] = i + 1, 20.5
    check(b[2], 20.5, 'number[] b[2]')
    check(b[3], 3.0, 'number[] b[3]')
end

-- the table is assigned by the same statement
do
    local t = {}
    local old = t
    t, t.x = { 9 }, 5
    check(old.x, 5, 'old table')
    check(t.x, nil, 'new table')
    check(t[1], 9, 'new table [1]')
    local u: table = {}
    local oldu = u
    u, u[1] = { 9 }, 5
    check(oldu[1], 5, 'typed table')
    check(u[1], 9, 'new typed table')
    local a: integer[] = { 1, 2 }
    local olda = a
    a, a[1] = table.intarray(2, 7), 5
    check(olda[1], 5, 'integer[]')
    check(a[1], 7, 'new integer[]')
end

-- more than one dependent target, and nested tables
do
    local t = {}
    local i, j = 1, 2
    i, j, t[i], t[j] = 3, 4, 'a', 'b'
    check(t[1] .. t[2], 'ab', 'two keys')
    check(t[3], nil, 'two keys, t[3]')
    local u = { {}, {} }
    i, j = 1, 2
    i, j, u[i][j], u[j][i] = 9, 8, 'p', 'q'
    check(u[1][2] .. u[2][1], 'pq', 'nested tables')
    local function values() return 7, 8, 9 end
    i, t[i], t[i + 1] = values()
    check(i, 7, 'call, i')
    check(t[9], 8, 'call, t[9]')
    check(t[10], 9, 'call, t[10]')
end

-- reverse a linked list
do
    local list
    for i = 1, 4 do list = { i, list } end
    local prev
    while list do prev, list, list[2] = list, list[2], prev end
    local r = ''
    while prev do r = r .. prev[1] prev = prev[2] end
    check(r, '1234', 'list reversal')
end

-- swaps still work
do
    local t = { 1, 2, 3 }
    local i, j = 1, 3
    while i < j do
        t[i], t[j] = t[j], t[i]
        i = i + 1
        j = j - 1
    end
    check(t[1] * 100 + t[2] * 10 + t[3], 321, 'swap')
end

-- parameters, upvalues and captured locals
do
    local function param(t, i: integer)
        i, t[i] = i + 1, 20
        return i
    end
    local t = {}
    check(param(t, 1), 2, 'parameter')
    check(t[1], 20, 'parameter, t[1]')

    local i = 1
    local n: integer = 5
    local u = {}
    local old = u
    local function upvalues()
        i, u[i] = i + 1, 'x'
        n, u[n] = n + 1, 'y'
        u, u.z = {}, 'z'
    end
    upvalues()
    check(i, 2, 'upvalue i')
    check(n, 6, 'upvalue n')
    check(old[1] .. old[5] .. old.z, 'xyz', 'upvalues')
    check(next(u), nil, 'new upvalue table')
    i, t[i] = i + 1, 'captured'
    check(t[2], 'captured', 'captured local')
end

-- an upvalue used as key is read before the right hand side changes it
do
    local t = {}
    local i = 1
    local function change() i = i + 1 return 9 end
    local function store() t[i] = change() end
    store()
    check(t[1], 9, 'upvalue key')
    check(t[2], nil, 'upvalue key, new value')
end

-- a metamethod run by one store does not change the key of another
do
    local t = {}
    local i = 1
    local m = setmetatable({}, { __newindex = function() i = 2 end })
    m.x, t[i] = 1, 5
    check(i, 2, '__newindex')
    check(t[1], 5, '__newindex, t[1]')
end

-- _ENV
do
    local e1, e2 = {}, {}
    do
        local _ENV = e1
        _ENV, x = e2, 5
    end
    check(e1.x, 5, 'local _ENV')
    check(e2.x, nil, 'new local _ENV')
    local function param(_ENV, new) _ENV, y = new, 6 end
    param(e1, e2)
    check(e1.y, 6, '_ENV parameter')
    check(e2.y, nil, 'new _ENV parameter')
    local original = _ENV
    local print = print
    _ENV, bug8_global = e2, 7
    local new = _ENV
    _ENV = original
    check(new, e2, 'chunk _ENV')
    check(bug8_global, 7, 'global in the original _ENV')
    check(e2.bug8_global, nil, 'global in the new _ENV')
    bug8_global = nil
end

print '96 Ok'
