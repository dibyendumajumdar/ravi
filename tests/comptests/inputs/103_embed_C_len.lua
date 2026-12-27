-- Issue #332: the len of a userdata was wrong in embedded C

C__decl [[
typedef struct { char data[]; } Bytes;
typedef struct { double x, y; } Point;
]]

local function userdata_len(u)
    local len: integer = -1
    C__unsafe(u, len) [[ len = u.len; ]]
    return len
end

for _, n in ipairs { 0, 1, 7, 16, 1000, 100000 } do
    assert(userdata_len(C__new('Bytes', n)) == n)
end
assert(userdata_len(C__new('Point', 1)) == 16)
assert(userdata_len(C__new('Point', 3)) == 48)

-- len and ptr must agree: write to every byte, then read them back
local function fill(u, value: integer)
    C__unsafe(u, value) [[ for (unsigned i = 0; i < u.len; i++) u.ptr[i] = value; ]]
end
local function sum(u)
    local total: integer = 0
    C__unsafe(u, total) [[ for (unsigned i = 0; i < u.len; i++) total += u.ptr[i]; ]]
    return total
end
local before, bytes, after = C__new('Bytes', 100), C__new('Bytes', 100), C__new('Bytes', 100)
fill(before, 1) fill(after, 2) fill(bytes, 3)
assert(sum(before) == 100 and sum(bytes) == 300 and sum(after) == 200)

-- Other types that have a len
assert(userdata_len('') == 0)
assert(userdata_len('abc') == 3)
assert(userdata_len('a\0b') == 3)
assert(userdata_len(('x'):rep(300)) == 300)

local ints: integer[] = { 1, 2, 3 }
local nums: number[] = { 1, 2 }
local n: integer = 0
C__unsafe(ints, n) [[ n = ints.len; ]]
assert(n == 4) -- includes the element at index 0
C__unsafe(nums, n) [[ n = nums.len; ]]
assert(n == 3)

print 'OK'
