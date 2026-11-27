-- 'and' / 'or' with a function call as an operand.
-- The call is adjusted to one value, and the second operand is only evaluated
-- when needed.
-- See Bug-11 in readthedocs/COMPILER_ISSUES.md

local calls = 0
-- returns its argument and an extra value, which must be discarded
local function v(x)
    calls = calls + 1
    return x, 'extra'
end
local function reset() calls = 0 end

-- call on the left, on the right, on both sides
do
    reset()
    local a = v(1) and 2
    local b = 1 and v(2)
    local c = v(1) and v(2)
    assert(a == 2 and b == 2 and c == 2)
    assert(calls == 4)

    reset()
    local d = v(false) or 3
    local e = false or v(4)
    local f = v(nil) or v(5)
    assert(d == 3 and e == 4 and f == 5)
    assert(calls == 4)
end

-- short circuit: the second operand is not evaluated
do
    reset()
    local a = v(false) and v(1)
    assert(a == false and calls == 1)
    reset()
    local b = v(nil) and v(1)
    assert(b == nil and calls == 1)
    reset()
    local c = v(7) or v(1)
    assert(c == 7 and calls == 1)
    reset()
    local d = v(0) or v(1)       -- 0 is true in Lua
    assert(d == 0 and calls == 1)
end

-- nil and false are kept distinct
do
    local a = v(nil) and 1
    local b = v(false) and 1
    local c = v(nil) or v(false)
    local d = v(false) or v(nil)
    assert(a == nil and b == false and c == false and d == nil)
end

-- non boolean values
do
    assert((v('a') and v('b')) == 'b')
    assert((v('a') or v('b')) == 'a')
    local t = {}
    assert((v(t) and v(t)) == t)
end

-- chains and nesting
do
    reset()
    assert((v(1) and v(nil) or v(3)) == 3)
    assert(calls == 3)
    reset()
    assert((v(1) and v(2) or v(3)) == 2)
    assert(calls == 2)
    reset()
    assert(((v(1) or v(2)) and (v(nil) or v(4))) == 4)
    assert(calls == 3)
    assert((v(nil) or v(false) or v('last')) == 'last')
    assert((v(1) and v(2) and v(3)) == 3)
end

-- method calls as operands
do
    local o = {}
    function o:m(x) return x, 'extra' end
    assert((o:m(1) and o:m(2)) == 2)
    assert((o:m(nil) or o:m(3)) == 3)
end

-- in a return list, call arguments and table constructor the
-- expression is one value, even when it is the last one
do
    local function r() return 0, v(1) and v(2) end
    local t = table.pack(r())
    assert(t.n == 2 and t[1] == 0 and t[2] == 2)

    local function r2() return v(nil) or v(5) end
    t = table.pack(r2())
    assert(t.n == 1 and t[1] == 5)

    assert(select('#', v(1) and v(2)) == 1)
    assert(select('#', v(1), v(nil) or v(2)) == 2)

    local c = { v(1) or v(2) }
    assert(#c == 1 and c[1] == 1)
    local c2 = { 0, v(1) and v(2) }
    assert(#c2 == 2 and c2[2] == 2)
end

-- within other expressions
do
    assert((v(1) and v(2)) + 10 == 12)
    assert((v('a') or v('b')) .. '!' == 'a!')
    assert(((v(1) and v(2)) == 2) == true)
    assert(not (v(1) and v(false)))
    local r = { 10, 20 }
    assert(r[v(nil) or v(2)] == 20)
    local s = {}
    s.x = v(nil) or v(9)
    assert(s.x == 9)
    local x: integer = v(1) and v(2)
    assert(x == 2 and math.type(x) == 'integer')
end

-- as conditions
do
    reset()
    local r
    if v(true) and v(false) then r = 'yes' else r = 'no' end
    assert(r == 'no' and calls == 2)

    reset()
    if v(false) or v(true) then r = 'yes' else r = 'no' end
    assert(r == 'yes' and calls == 2)

    local i = 0
    while v(i < 3) and v(true) do i = i + 1 end
    assert(i == 3)

    i = 0
    repeat i = i + 1 until v(i >= 3) or v(false)
    assert(i == 3)
end

-- operands that are locals and upvalues changed by the call
do
    local a = 1
    local function change() a = 2 return 10 end
    assert((a and change()) == 10)
    assert(a == 2)
    a = nil
    assert((a or change()) == 10)
end

print '84 Ok'
