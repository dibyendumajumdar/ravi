-- Issues #328 and #291: casts of function calls and of integer expressions

local pre = [[
local function f() return 3, 4 end
local function g() return 2.0, 9 end
local function n() end
local function s() return 'a', 'b' end
local function t() return {7}, 8 end
local function h(a, b, c) return a, b, c end
]]

local function check(code, ...)
    local expected, actual = table.pack(...), table.pack(compiler.load(pre .. code)())
    assert(expected.n == actual.n, code)
    for i = 1, expected.n do
        assert(expected[i] == actual[i] and math.type(expected[i]) == math.type(actual[i]), code)
    end
end

local function check_error(code)
    assert(not pcall(compiler.load(pre .. code)), code)
end

-- #328: a unary operator takes only the first value of a function call
check('return @integer f()', 3)
check('return @number f()', 3.0)
check('return @integer g(), @number g()', 2, 2.0)
check('local x = @integer f() return x', 3)
check('local x: integer, y: number = @integer f(), @number f() return x, y', 3, 3.0)
check('return @integer f() + 1, 1 + @integer f() * @number f()', 4, 10.0)
check('return ({4, 5, 6})[@integer f()]', 6)
check('local z = 0 for i = @integer g(), 9, @integer f() do z = z + i end return z', 15)
check('local a: integer[], b: number[] = {}, {} a[1], b[1] = @integer f(), @number f() return a[1], b[1]', 3, 3.0)
check('local a = {f = f} return @integer a.f(), @number a:f()', 3, 3.0)
check('return -@integer f(), @number @integer f(), @integer(f())', -3, 3.0, 3)
check('return @integer f() and @number f(), nil or @integer f()', 3.0, 3)
check('local x do local c = function() return @integer f() end x = c() end return x', 3)
check('return h(@integer f())', 3, nil, nil)
check('return h(1, @string s())', 1, 'a', nil)
check('return #{@integer f()}, #{@string s()}, #{@table t()}', 1, 1, 1)
check('local a, b = @integer f() return a, b', 3, nil)
check('local a, b = @string s() return a, b', 'a', nil)
check('local a, b a, b = @table t() return a[1], b', 7, nil)
check('local a, b = -f() return a, b', -3, nil)
check('return @string n(), not n(), -f(), ~f(), #s()', nil, true, -3, -4, 1)
check_error 'return @integer s()'
check_error 'return @integer n()'
check_error 'return @number n()'
check_error 'return @table n()'

-- #291: the operand is an integer
check('local x = 5 local y: number = @number x return y, x', 5.0, 5)
check('local x: integer = 5 return @number x, @number(x + 1), -@number x', 5.0, 6.0, -5.0)
check('local x: integer = 5 return @number x / 2, @number x // 2, x // 2', 2.5, 2.0, 2)
check('local a: integer[] = {4, 5} return @number a[1], a[1], @number #a', 4.0, 4, 2.0)
check('local a: integer[], b: number[] = {4}, {} b[1] = @number a[1] return b[1], a[1]', 4.0, 4)
check('local z = 0 for i = 1, 3 do local y = @number i z = z + y + i end return z', 12.0)
check('local x: integer = 5 local t = {@number x, x} return t[1], t[2]', 5.0, 5)
check('local x: integer = 5 return h(@number x, x)', 5.0, 5, nil)
check('local x: integer, z = 3 x, z = 4, @number x return x, z', 4, 3.0)
check('return @number 5, @number -5', 5.0, -5.0)
check('local x: integer = 9007199254740993 return @number x, x', 9007199254740992.0, 9007199254740993)
-- the variable must not be changed, also if it is an upvalue of another function
check('local x: integer = 5 local function q() return x end local y = @number x return y, q(), x // 2', 5.0, 5, 2)
check('local x: integer = 5 local function q() x = x + 1 return x end local y = @number x return y, q(), x + 1', 5.0, 6, 7)
check('local x: integer = 5 local function q() local y: number = @number x return y, x end return q()', 5.0, 5)
-- nor may a variable without a type
check('local function q(x) local y = @number x return y, x end return q(5)', 5.0, 5)
check('local function q(x) local y = @integer x return y, x end return q(5.0)', 5, 5.0)
check('local function q(x) local function r() return x end local y = @integer x return y, r() end return q(5.0)', 5, 5.0)
check('local function q(x) x = @number x return x end return q(5)', 5.0)
check_error 'local function q(x) return @integer x end return q("5")'
check_error 'local function q(x) return @number x end return q("5")'

print 'OK'
