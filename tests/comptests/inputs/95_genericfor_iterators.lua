-- The last call in a generic for loop's expression list must provide the iterator
-- function, state and initial value, however the function is reached.
-- See Bug-22 in readthedocs/COMPILER_ISSUES.md

local function check(got, expected, what)
    assert(got == expected, what .. ': expected ' .. tostring(expected) .. ' got ' .. tostring(got))
end

local T = { 10, 20, 30 }

local function nextvalue(s, c) if c < #s then return c + 1, s[c + 1] end end
local function iterate(t, start) return nextvalue, t, start or 0 end
local function state() return T, 0 end
local function zero() return 0 end
local function get_pairs() return pairs end
local function get_get_ipairs() return function() return ipairs end end

local lib = { pairs = pairs, ipairs = ipairs, iterate = iterate, nextvalue = nextvalue,
              state = state, zero = zero, sub = { ipairs = ipairs }, [1] = ipairs }

local object = { T = T }
function object:items() return iterate(self.T) end
function object:me() return self end

-- iterators reached through a field or an index
do
    local r = ''
    for k, v in lib.pairs({ 5 }) do r = r .. k .. ':' .. v end
    check(r, '1:5', 'lib.pairs')
    r = 0
    for k, v in lib.ipairs(T) do r = r + k * v end
    check(r, 140, 'lib.ipairs')
    r = 0
    for k, v in lib['ipairs'](T) do r = r + k * v end
    check(r, 140, 'lib["ipairs"]')
    r = 0
    for k, v in lib[1](T) do r = r + k * v end
    check(r, 140, 'lib[1]')
    r = 0
    for k, v in lib.sub.ipairs(T) do r = r + k * v end
    check(r, 140, 'lib.sub.ipairs')
    r = 0
    for k, v in lib.iterate(T, 1) do r = r + k * v end
    check(r, 130, 'lib.iterate')
end

-- chained calls and methods
do
    local r = 0
    for k, v in get_pairs()(T) do r = r + k * v end
    check(r, 140, 'chained call')
    r = 0
    for k, v in get_get_ipairs()()(T) do r = r + k * v end
    check(r, 140, 'two chained calls')
    r = 0
    for k, v in object:items() do r = r + k * v end
    check(r, 140, 'method')
    r = 0
    for k, v in object:me():items() do r = r + k * v end
    check(r, 140, 'chained methods')
    r = ''
    for k, v in ('a=1 b=2'):gmatch('(%w)=(%w)') do r = r .. k .. v end
    check(r, 'a1b2', 'gmatch')
end

-- function in parentheses
do
    local r = 0
    for k, v in (lib.ipairs)(T) do r = r + k * v end
    check(r, 140, '(lib.ipairs)(T)')
    r = 0
    for k, v in (get_pairs())(T) do r = r + k * v end
    check(r, 140, '(get_pairs())(T)')
end

-- more than one expression: the last call provides the remaining values
do
    local r = 0
    for k, v in nextvalue, lib.state() do r = r + k * v end
    check(r, 140, 'state from a call')
    r = 0
    for k, v in lib.nextvalue, T, lib.zero() do r = r + k * v end
    check(r, 140, 'initial value from a call')
    r = 0
    for k, v in lib.nextvalue, T, 0 do r = r + k * v end
    check(r, 140, 'three values')
    r = 0
    for k, v in nextvalue, T, 0, lib.zero() do r = r + k * v end
    check(r, 140, 'four values')
end

-- a call in parentheses gives one value, so the state is nil
do
    local ok = pcall(function() for k, v in (lib.ipairs(T)) do end end)
    check(ok, false, 'call in parentheses')
end

-- different numbers of loop variables
do
    local r = 0
    for k in lib.ipairs(T) do r = r + k end
    check(r, 6, 'one variable')
    r = 0
    for k, v, w in lib.ipairs(T) do r = r + k * v check(w, nil, 'third variable') end
    check(r, 140, 'three variables')
end

-- nested loops, break, closures, shadowed names and surrounding locals
do
    local r = 0
    local a, b = 1, 2
    for i in lib.ipairs(T) do
        for j in lib.ipairs(T) do
            if j == 3 then break end
            r = r + i * j
        end
    end
    local c = 3
    check(r, 18, 'nested loops')
    check(a * 100 + b * 10 + c, 123, 'surrounding locals')
    r = 0
    for lib, v in lib.ipairs(T) do r = r + lib * v end
    check(r, 140, 'shadowed name')
    local f = {}
    for i, v in lib.ipairs(T) do f[i] = function() return v end end
    check(f[1]() + f[3](), 40, 'closures')
    local function upvalue()
        local s = 0
        for i, v in lib.ipairs(T) do s = s + i * v end
        return s
    end
    check(upvalue(), 140, 'upvalue')
end

print '95 Ok'
