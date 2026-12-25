-- Reading a typed array outside its bounds must raise an error.
-- See Bug-3 in readthedocs/COMPILER_ISSUES.md

local function check(got, expected, what)
    assert(got == expected, what .. ': expected ' .. tostring(expected) .. ' got ' .. tostring(got))
end

local function fails(what, f, a, b)
    local ok, err = pcall(f, a, b)
    assert(not ok, what .. ': expected an error, got ' .. tostring(err))
    assert(string.find(tostring(err), 'out of bounds', 1, true), what .. ': unexpected error ' .. tostring(err))
end

local function iget(a: integer[], i: integer) return a[i] end
local function nget(a: number[], i: integer) return a[i] end

local ints: integer[] = { 1, 2, 3 }
local nums: number[] = { 1.5, 2.5, 3.5 }

-- valid reads
for i = 1, 3 do
    check(iget(ints, i), i, 'integer[] read')
    check(nget(nums, i), i + 0.5, 'number[] read')
end
check(ints[3], 3, 'constant key, integer[]')
check(nums[3], 3.5, 'constant key, number[]')

-- keys out of range
local bad = { 4, 5, 100, 100000000, -1, -2, -100000000 }
for _, k in ipairs(bad) do
    fails('integer[] key ' .. k, iget, ints, k)
    fails('number[] key ' .. k, nget, nums, k)
end

-- constant keys
fails('integer[] constant len+1', function() local a: integer[] = { 1, 2, 3 } return a[4] end)
fails('number[] constant len+1', function() local a: number[] = { 1.5 } return a[2] end)
fails('integer[] constant -1', function() local a: integer[] = { 1, 2, 3 } return a[-1] end)
fails('number[] constant -1', function() local a: number[] = { 1.5 } return a[-1] end)
fails('integer[] constant far', function() local a: integer[] = { 1 } return a[100000000] end)

-- empty arrays
fails('empty integer[]', function() local a: integer[] = {} return a[1] end)
fails('empty number[]', function() local a: number[] = {} return a[1] end)

-- arrays and keys that are upvalues
fails('integer[] upvalue', function(i: integer) return ints[i] end, 4)
fails('number[] upvalue', function(i: integer) return nums[i] end, 4)
do
    local k: integer = 4
    fails('key upvalue', function() return ints[k] end)
    k = 2
    check(ints[k], 2, 'key variable')
end

-- the value read is used in other ways
fails('typed destination', function(a: integer[]) local i: integer = 4 local x: integer = a[i] return x end, ints)
fails('computed key', function(a: number[]) local i: integer = 3 return a[i + 1] end, nums)
fails('arithmetic', function(a: number[]) local i: integer = 4 return a[i] * 2.0 end, nums)
fails('condition', function(a: integer[]) local i: integer = 4 if a[i] > 0 then return 1 end return 2 end, ints)
fails('nested read', function(a: integer[]) return a[a[3] + 1] end, ints)
check(ints[ints[1]], 1, 'valid nested read')

-- a loop that runs past the end stops at the first bad read
do
    local s = 0
    fails('loop', function(a: integer[]) for i = 1, 10 do s = s + a[i] end end, ints)
    check(s, 6, 'elements read before the error')
end

-- a failed read does not perform the assignment
do
    local a: integer[] = { 7 }
    fails('assignment', function() local i: integer = 2 a[1] = a[i] end)
    check(a[1], 7, 'element is unchanged')
end

-- slices are checked against their own length
do
    local a: integer[] = table.intarray(4, 0) -- only fixed size arrays can be sliced
    for i = 1, 4 do a[i] = i end
    local s: integer[] = table.slice(a, 2, 2)
    check(s[1], 2, 'slice first')
    check(s[2], 3, 'slice last')
    fails('slice', iget, s, 3)
end

-- appending makes the new element readable
do
    local a: number[] = { 1.5 }
    fails('before append', nget, a, 2)
    a[2] = 2.5
    check(nget(a, 2), 2.5, 'after append')
    fails('after append', nget, a, 3)
end

print '91 Ok'
