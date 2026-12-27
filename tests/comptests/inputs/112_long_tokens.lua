-- Issue #306: a token that exactly fills the lexer's buffer. A build with assertions used to abort.
-- The buffer starts with 1024 bytes, and doubles.

local function run(code)
    return compiler.load(code)()
end

for _, size in ipairs { 1024, 2048, 4096 } do
    for len = size - 6, size + 2 do
        local s = ('x'):rep(len)
        assert(run('return "' .. s .. '"') == s)
        assert(run('return [==[' .. s .. ']==]') == s)
        assert(run('return "' .. s .. '\\65\\x42\\n"') == s .. 'AB\n')
        assert(run('--[[' .. s .. ']] return 1') == 1)
        assert(run('local ' .. s .. ' = 2 return ' .. s) == 2)
        assert(run('return ' .. ('0'):rep(len) .. '3') == 3)
        -- the token is added to the message
        assert(not pcall(compiler.load, 'return "' .. s))
        assert(not pcall(compiler.load, 'return 1 ' .. s .. ' ='))
        assert(run('local i: integer = 3 C__unsafe(i) [[ i = 4; //' .. s .. '\n]] return i') == 4)
    end
end

-- a long initialiser in embedded C (#303, CC-7)
local values = {}
for i = 1, 2000 do values[i] = i end
assert(run('local i: integer = 3 C__unsafe(i) [[ static int a[] = {' .. table.concat(values, ',') ..
           '}; i = a[1999]; ]] return i') == 2000)

print 'OK'
