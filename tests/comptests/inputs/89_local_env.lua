-- Globals must be accessed through _ENV when it is a local variable or parameter,
-- whichever register it is in; and a string key on a typed array must raise an error.
-- See Bug-14 in readthedocs/COMPILER_ISSUES.md

local function check(got, expected, what)
    assert(got == expected, what .. ': expected ' .. tostring(expected) .. ' got ' .. tostring(got))
end

-- _ENV as a local: q is in the first register
do
    local function load() local q = { y = 99 } local _ENV = { y = 5 } return y, _ENV.y end
    local r1, r2 = load()
    check(r1, 5, 'load')
    check(r2, 5, '_ENV after load')

    local function store() local q = {} local _ENV = {} y = 3 return q.y, _ENV.y end
    r1, r2 = store()
    check(r1, nil, 'store does not change q')
    check(r2, 3, 'store')

    local function call() local q = { g = 1 } local _ENV = { g = function(x) return x + 1 end } return g(7) end
    check(call(), 8, 'call')

    local function method()
        local q = { o = 1 }
        local _ENV = { o = { k = 3, f = function(self, x) return self.k + x end } }
        return o:f(4)
    end
    check(method(), 7, 'method call')

    local function field() local q = { g = 1 } local _ENV = { g = { h = 3 } } g.h = g.h + 1 return g.h end
    check(field(), 4, 'field of global')

    local function operands() local q = { a = 100, b = 100 } local _ENV = { a = 1, b = 2 } return a + b * a end
    check(operands(), 3, 'operands')

    local function func() local q = {} local _ENV = {} function foo() return 6 end return q.foo, foo() end
    r1, r2 = func()
    check(r1, nil, 'function statement does not change q')
    check(r2, 6, 'function statement')

    local function loop() local q = { i = 9 } local _ENV = { i = 0 } while i < 5 do i = i + 1 end return i, q.i end
    r1, r2 = loop()
    check(r1, 5, 'loop')
    check(r2, 9, 'loop does not change q')
end

-- _ENV as a parameter
do
    local function load(q, _ENV) return a end
    check(load({ a = 1 }, { a = 2 }), 2, 'parameter load')
    check(load(7, { a = 2 }), 2, 'parameter load, first parameter not a table')

    local function store(q, _ENV) y = 3 return q.y, _ENV.y end
    local r1, r2 = store({}, {})
    check(r1, nil, 'parameter store does not change q')
    check(r2, 3, 'parameter store')

    local function reassign(q, _ENV) local a1 = a _ENV = { a = 9 } return a1, a end
    r1, r2 = reassign({ a = 1 }, { a = 2 })
    check(r1, 2, 'before _ENV is reassigned')
    check(r2, 9, 'after _ENV is reassigned')
end

-- nested scopes, and _ENV as an upvalue
do
    local function nested()
        local q = { y = 9 }
        local _ENV = { y = 1 }
        do local _ENV = { y = 2 } y = y + 1 q.r = y end
        return q.r, y
    end
    local r1, r2 = nested()
    check(r1, 3, 'inner _ENV')
    check(r2, 1, 'outer _ENV')

    local function upvalue()
        local z = { y = 99 }
        local _ENV = { y = 5 }
        local g = function() local w = z return y end
        y = 6
        return g(), y
    end
    r1, r2 = upvalue()
    check(r1, 6, 'upvalue _ENV')
    check(r2, 6, 'captured local _ENV')
end

-- a string key on a typed array is an error when executed
do
    local function check_error(f, what)
        local ok, msg = pcall(f)
        assert(not ok, what .. ': expected an error')
        assert(string.find(msg, 'attempt to incorrectly index a table value', 1, true), what .. ': ' .. tostring(msg))
    end
    check_error(function() local a: integer[] = { 1, 2 } return a.x end, 'integer[] load')
    check_error(function() local a: number[] = { 1.0, 2.0 } return a.x end, 'number[] load')
    check_error(function() local a: integer[] = { 1, 2 } a.x = 1 end, 'integer[] store')
    check_error(function() local a: number[] = { 1.0, 2.0 } a.x = 1.0 end, 'number[] store')
    check_error(function() local a: integer[] = { 1, 2 } return a:m() end, 'integer[] method')
    check_error(function() local a: number[] = { 1.0, 2.0 } return a:m() end, 'number[] method')

    local function notexecuted(a: number[]) if a[1] > 5.0 then return a.x end return a[1] end
    check(notexecuted(table.numarray(1, 1.0)), 1.0, 'not executed')
end

print '89 Ok'
