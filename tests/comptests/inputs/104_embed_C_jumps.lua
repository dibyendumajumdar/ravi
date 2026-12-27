-- Issue #302, CC-5: return, goto and function calls must be rejected everywhere in embedded C

local function compile(code)
    return compiler.load('local i: integer = 3 C__unsafe(i) [==[\n' .. code .. '\n]==] return i')
end

-- These are allowed
local function check(expected, code)
    assert(compile(code)() == expected, code)
end
check(8, 'int n = 0; for (int k = 0; k < 10; k++) { if (k == 2) continue; if (k == 5) break; n += k; } i = n;')
check(8, 'switch (i) { case 1: i = 0; break; case 3: i = 8; break; default: i = 9; }')
check(15, 'while (1) { i++; if (i > 20) break; } do { i--; if (i == 15) break; } while (i);')
check(119, 'int returned = 2; int gotoo = 3; const char *s = "return; goto x;"; i = returned + gotoo + s[0]; // return goto')

-- Grouped by the message that is printed
local rejected = {
    ["'return' is not allowed"] = {
        'return 0;',
        'if (i) return 0;',
        'for (;;) { return 0; }',
        'while (i) return 0;',
        'do { return 0; } while (0);',
        'switch (i) { case 3: i = 7; return 0; }',
        'switch (i) { default: return 0; }',
        'i = ({ return 0; 1; });',
        'int a[1] = { [0] = ({ return 0; 1; }), [0] = 2 }; i = a[0];',
    },
    ["'goto' is not allowed"] = {
        'goto done; done: i = 1;',
        'for (;;) { goto done; } done: i = 1;',
        'raviX__error_code = 1; goto Lraise_error;',
        'void *p = &&done; goto *p; done: i = 1;',
    },
    ['Calling functions'] = {
        'int abs(int); i = abs(-5);',
        'int abs(int); for (int k = 0; k < 1; k++) { i = abs(-5); }',
        'int abs(int); while (1) { i = abs(-5); break; }',
        'int abs(int); switch (i) { case 3: i = 1; i = abs(-5); }',
        'typedef struct { int a; } S; S getpoint(int); i = getpoint(1).a;',
    },
}
for _, list in pairs(rejected) do
    for _, code in ipairs(list) do
        local ok, msg = pcall(compile, code)
        assert(not ok and msg:find('Failed to compile', 1, true), code)
    end
end

print 'OK'
