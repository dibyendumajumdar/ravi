-- String constants are output in the generated C code, both as string literals and in
-- comments showing the IR. Every byte value must survive this unchanged.
-- See Bug-4 in readthedocs/COMPILER_ISSUES.md
-- Note: trigraph sequences such as "??=" are not handled, and are not tested here.

local function check(got, expected, what)
    assert(got == expected, (what or '') .. ': expected ' .. string.format('%q', expected) .. ' got ' .. string.format('%q', tostring(got)))
end

-- Every byte value as a constant, alone and between other characters.
-- The constants are compiled from source text built here, so that each one is
-- a separate string constant in the generated code.
for b = 0, 255 do
    local src = string.format('return "\\%d", "x\\%dy", "\\%d\\%d"', b, b, b, b)
    local f = compiler.load(src)
    assert(f, 'failed to compile byte ' .. b)
    local s1, s2, s3 = f()
    check(s1, string.char(b), 'byte ' .. b)
    check(s2, 'x' .. string.char(b) .. 'y', 'byte ' .. b .. ' embedded')
    check(s3, string.char(b, b), 'byte ' .. b .. ' repeated')
end

-- Characters that have a meaning in C strings
check("a\\b", 'a' .. string.char(92) .. 'b', 'backslash b')
check("a\\nb", 'a' .. string.char(92) .. 'nb', 'backslash n')
check(#"a\\nb", 4, 'backslash n length')
check("a\\", 'a' .. string.char(92), 'trailing backslash')
check("\\", string.char(92), 'backslash only')
check("q\"x", 'q' .. string.char(34) .. 'x', 'double quote')
check("\"", string.char(34), 'double quote only')
check("it's", 'it' .. string.char(39) .. 's', 'single quote')
check('\'', string.char(39), 'single quote only')
check("\\\"\\", string.char(92, 34, 92), 'mixed')

-- Line breaks: these used to end the comment in the generated code
check("a\nb", 'a' .. string.char(10) .. 'b', 'newline')
check(#"a\nb", 3, 'newline length')
check("\r\n", string.char(13, 10), 'crlf')
check("a\\\nb", 'a' .. string.char(92, 10) .. 'b', 'backslash newline')
local long = [[
first line
"second" line \ with 'quotes'
third]]
check(long, 'first line' .. string.char(10) .. string.char(34) .. 'second' .. string.char(34) ..
        ' line ' .. string.char(92) .. ' with ' .. string.char(39) .. 'quotes' .. string.char(39) ..
        string.char(10) .. 'third', 'long string')

-- Comment markers
check("*/ x /*", '*' .. '/ x /' .. '*', 'comment markers')
check("// x", '/' .. '/ x', 'line comment marker')

-- Bytes outside ASCII, including 0xFF
check("\200\255", string.char(200, 255), 'high bytes')
check("\255", string.char(255), 'byte 255')
check("caf\xc3\xa9", 'caf' .. string.char(0xc3, 0xa9), 'utf8')

-- Octal escapes in the generated code must not absorb following digits
check("\0" .. "1", string.char(0, 49), 'nul then digit')
check("\0011", string.char(1, 49), 'byte 1 then digit')
check("\1" .. "7", string.char(1, 55), 'byte 1 then 7')

-- Embedded NUL: content and length
local z = "x\0y\0"
check(#z, 4, 'nul length')
check(z:byte(2), 0, 'nul byte')
check(z:sub(3, 3), 'y', 'after nul')

-- String constants as table keys, field names, concat operands and arguments
do
    local t = {}
    t["k\"ey"] = 1
    t["a\nb"] = 2
    t["back\\slash"] = 3
    t["\255"] = 4
    check(t['k' .. string.char(34) .. 'ey'], 1, 'key with quote')
    check(t['a' .. string.char(10) .. 'b'], 2, 'key with newline')
    check(t['back' .. string.char(92) .. 'slash'], 3, 'key with backslash')
    check(t[string.char(255)], 4, 'key with byte 255')
    local u = { ["it's"] = 'v' }
    check(u["it's"], 'v', 'constructor key with quote')
    check("a\"" .. "\\b" .. "\n", 'a' .. string.char(34, 92) .. 'b' .. string.char(10), 'concat')
    check(string.format("%s|\"%s\"", "x\ty", "\\"), 'x' .. string.char(9) .. 'y|' .. string.char(34, 92, 34), 'format')
end

-- --dump-ir places the IR inside an #if 0 block in the generated code
do
    local src = 'return "it\'s", "q\\"x", "a\\nb", "back\\\\slash", "\\255"'
    local f = compiler.load(src, '--dump-ir')
    assert(f, '--dump-ir failed to compile')
    local a, b, c, d, e = f()
    check(a, 'it' .. string.char(39) .. 's', 'dump-ir quote')
    check(b, 'q' .. string.char(34) .. 'x', 'dump-ir double quote')
    check(c, 'a' .. string.char(10) .. 'b', 'dump-ir newline')
    check(d, 'back' .. string.char(92) .. 'slash', 'dump-ir backslash')
    check(e, string.char(255), 'dump-ir byte 255')
end

-- Embedded C code is itself stored as a string constant
do
    local src = [=[
local n: integer = 0
C__unsafe(n) [[
    const char *s = "x\"y\\";
    n = s[0] * 1000000 + s[1] * 10000 + s[2] * 100 + s[3];
]]
return n
]=]
    local f = compiler.load(src)
    assert(f, 'embedded C with a string literal failed to compile')
    check(f(), 120 * 1000000 + 34 * 10000 + 121 * 100 + 92, 'embedded C string literal')
end

print '83 Ok'
