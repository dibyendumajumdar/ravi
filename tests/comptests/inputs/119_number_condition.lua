-- #336: a value of type integer or number used as a condition is always true
local compiler = require 'compiler'

local function check(code, want)
  local f = assert(compiler.load(code))
  local got = f()
  assert(got == want, code .. ': ' .. tostring(got))
end

local function check_error(code, msg)
  local f = assert(compiler.load(code))
  local ok, err = pcall(f)
  assert(not ok and err:find(msg, 1, true), code .. ': ' .. tostring(err))
end

check('local x: integer = 4 if x then return 1 end return 2', 1)
check('local x: integer = 0 if x then return 1 else return 2 end', 1)
check('local x: number = 0.0 if x then return 1 end return 2', 1)
check('local x: integer = 4 if x + 1 then return x end return 2', 4)
check('local x: number = 4.0 if -x then return x end return 2', 4.0)
check('local x: integer = 4 if x == 1 then return 1 elseif x then return 2 else return 3 end', 2)
check('local x: integer = 4 while x do x = x + 1 if x > 9 then break end end return x', 10)
check('local x: integer = 4 repeat x = x + 1 until x return x', 5)
check('local x: integer = 4 if x then goto done end do return 2 end ::done:: return 1', 1)
check('for i = 1, 3 do if i then return i end end', 1)
check('local a: integer[] = {5} if a[1] then return 1 end return 2', 1)
check('local a: number[] = {5} if a[1] then return 1 end return 2', 1)
check('local a: integer[] = {5} if #a then return 1 end return 2', 1)
check('local n = 2 if @integer(n) then return 1 end return 2', 1)
check('local n = 2.5 if @number(n) then return 1 end return 2', 1)
check('local x: integer, y: number = 1, 2.5 if x then if y then if x * y then return y end end end return 0', 2.5)
check('local x: integer = 4 if not x then return 1 end return 2', 2)
check('local x: integer = 4 return not (x + 1)', false)
check('local x: number = 4.0 if not -x then return 1 end return 2', 2)
check('local x: integer = 0 return not not (x * 2)', true)
check('local x: integer = 3 local function f() x = x + 1 end if x then f() end return x', 4)

-- the value is still calculated
check_error('local x: integer = 5 if x // 0 then return 1 end return 2', 'attempt to divide by zero')
check_error('while 1 // 0 do end', 'attempt to divide by zero')
check_error("local n = 'a' .. 1 if @integer(n) then return 1 end return 2", 'integer')
check('local n = 0 local function f() n = n + 1 return 3 end if @integer(f()) then return n end', 1)

print 'OK'
