-- #290: a constant integer division by 0 must raise the error when it is executed
local compiler = require 'compiler'

local function check(code, want)
  local f = assert(compiler.load(code))
  local got = f()
  assert(got == want and math.type(got) == math.type(want), code .. ': ' .. tostring(got))
end

local function check_error(code, msg)
  local f = assert(compiler.load(code))
  local ok, err = pcall(f)
  assert(not ok and err:find(msg, 1, true), code .. ': ' .. tostring(err))
end

local div, mod = 'attempt to divide by zero', "attempt to perform 'n%0'"

-- code that is not executed
check('if false then return 1 // 0 end return 1', 1)
check('return 1 < 2 or 1 // 0', true)
check('local function f() return 1 % 0 end return 5', 5)
check('return pcall(function() return 1 // 0 end)', false)
check('return pcall(function() return 1 % 0 end)', false)

-- code that is executed
check_error('return 1 // 0', div)
check_error('return -1 // 0', div)
check_error('return 0 // 0', div)
check_error('return 1 % 0', mod)
check_error('return 0x8000000000000000 % 0', mod)
check_error('return 5 // (1 - 1)', div)
check_error('return 1 // 0 + 2', div)
check_error('return -(1 // 0)', div)
check_error('return ~(1 % 0)', mod)
check_error('return (1 // 0) .. "a"', div)
check_error('local t = {1 // 0} return t', div)
check_error('local x: integer = 1 // 0 return x', div)
check_error('local x: integer = 1 % 0 return x', mod)
check_error('for i = 1, 1 // 0 do end', div)

-- other constant divisions
check('return 7 // 2', 3)
check('return -7 // 2', -4)
check('return -7 % 3', 2)
check('return 0 // 5', 0)
check('return 1 // -1', -1)
check('return 1.0 // 0', 1 / 0)
check('return 1 // 0.0', 1 / 0)
check('return -1 // 0.0', -1 / 0)
check('return 1 / 0', 1 / 0)

print 'OK'
