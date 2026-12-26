-- A parenthesised call (f()) is exactly one value: the first value returned
-- by f, or nil if f returns nothing.
-- See Bug-7 in readthedocs/COMPILER_ISSUES.md

local function none() end
local function one() return 1 end
local function two() return 1, 2 end

-- table.pack is used to count values, as the compiler does not support var args
local pack = table.pack

-- return list, alone
local function ret_none() return (none()) end
local function ret_one() return (one()) end
local function ret_two() return (two()) end
do
    local t = pack(ret_none())
    assert(t.n == 1 and t[1] == nil)
    t = pack(ret_one())
    assert(t.n == 1 and t[1] == 1)
    t = pack(ret_two())
    assert(t.n == 1 and t[1] == 1)
end

-- return list, after other values
local function ret_after_none() return 0, (none()) end
local function ret_after_two() return 0, (two()) end
do
    local t = pack(ret_after_none())
    assert(t.n == 2 and t[1] == 0 and t[2] == nil)
    t = pack(ret_after_two())
    assert(t.n == 2 and t[1] == 0 and t[2] == 1)
end

-- call arguments, alone and last
do
    local t = pack((none()))
    assert(t.n == 1 and t[1] == nil)
    t = pack((two()))
    assert(t.n == 1 and t[1] == 1)
    t = pack(0, (none()))
    assert(t.n == 2 and t[2] == nil)
    t = pack(0, (two()))
    assert(t.n == 2 and t[2] == 1)
end

-- table constructor, alone and last
do
    local t = { (none()) }
    assert(#t == 0 and t[1] == nil)
    t = { (two()) }
    assert(#t == 1 and t[1] == 1)
    t = { 0, (none()) }
    assert(#t == 1 and t[1] == 0)
    t = { 0, (two()) }
    assert(#t == 2 and t[2] == 1)
end

-- nested parentheses, method calls, call sugar
do
    assert(((none())) == nil)
    local t = pack(((none())))
    assert(t.n == 1 and t[1] == nil)

    local o = {}
    function o:m() end
    function o:n() return 'a', 'b' end
    t = pack((o:m()))
    assert(t.n == 1 and t[1] == nil)
    t = pack((o:n()))
    assert(t.n == 1 and t[1] == 'a')

    local function s(x) end
    t = pack((s"str"))
    assert(t.n == 1 and t[1] == nil)
    t = pack((s{}))
    assert(t.n == 1 and t[1] == nil)
end

-- local and multiple assignment
do
    local a = (none())
    assert(a == nil)
    local b, c = (two())
    assert(b == 1 and c == nil)
    local d, e, f = 0, (two())
    assert(d == 0 and e == 1 and f == nil)
    local g, h
    g, h = (two())
    assert(g == 1 and h == nil)
end

-- the value used in expressions
do
    assert((none()) == nil)
    assert(tostring((none())) == 'nil')
    assert(type((none())) == 'nil')
    local function g() return { 7 } end
    assert((g())[1] == 7)
end

-- Controls: a last call without parentheses still returns all its values
local function ret_all_none() return none() end
local function ret_all_two() return two() end
local function ret_all_after() return 0, two() end
do
    local t = pack(ret_all_none())
    assert(t.n == 0)
    t = pack(ret_all_two())
    assert(t.n == 2 and t[1] == 1 and t[2] == 2)
    t = pack(ret_all_after())
    assert(t.n == 3 and t[3] == 2)
    t = pack(none())
    assert(t.n == 0)
    t = pack(0, two())
    assert(t.n == 3)
    t = { two() }
    assert(#t == 2)
    t = { 0, two() }
    assert(#t == 3)
    local a, b = two()
    assert(a == 1 and b == 2)
end

print '85 Ok'
