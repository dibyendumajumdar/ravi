-- INTERPRETER_REVIEW.md Bug-11 (#337): when the type of a condition decides the
-- outcome, no jump is generated. The value must not be stored in the first local
-- variable, and its temporary register must be released.

local function check(expected, code)
  local f = assert(load(code))
  local r = table.pack(f())
  for i = 1, r.n do r[i] = tostring(r[i]) end
  local actual = table.concat(r, " ")
  if actual ~= expected then
    error(code .. "\nexpected: " .. expected .. "\nactual: " .. actual, 2)
  end
end

-- value calculated by an instruction that has no target register yet
check("5", "local x: integer = 5 if x + 1 then return x end")
check("5", "local x: integer = 5 while x + 1 do return x end")
check("5", "local x: integer = 5 repeat until x + 1 return x")
check("5 5", "local x: integer = 5 local y = (x + 1) and x or 3 return y, x")
check("keep", "local s, x: integer = 'keep', 5 if -x then return s end")
check("keep", "local s, x: integer = 'keep', 5 if x + 1 or false then return s end")
check("2.5 2.5", "local x: number = 2.5 local r = x * 2.0 and x return r, x")
check("7", "local a: integer[], x: integer = {7}, 5 if x + 1 then return a[1] end")
check("keep", "local s, a: integer[] = 'keep', {7} if a[1] then return s end")
-- always false
check("9 5", "local x: integer = 5 local r = (not (x + 1)) or 9 return r, x")
check("5", "local x: integer = 5 for i = 1, 2 do if not (x + 1) then break end end return x")

-- value already in a temporary register
check("5", "if {} then local y = 5 return y end")
check("5", "while {} do local y = 5 return y end")
check("5", "if function() end then local y = 5 return y end")
check("k 5 6", "local s = 'k' if {} then local y = 5 local z = 6 return s, y, z end")
check("5", "local function f() return 3 end if @integer f() then local y = 5 return y end")
check("5", "local a = {} and 5 return a")
check("5 6", "local a, b = {} and 5, 6 return a, b")
check("5 6", "local t = { {} and 5, 6 } return t[1], t[2]")
check("1 5", "return select('#', {} and 5), ({} and 5)")
check("1 5 7", "local function f(...) return ... end return f(1, {} and 5, 7)")

-- the value is still calculated, for its errors and side effects
local ok, msg = pcall(assert(load("local x: integer = 5 if x // 0 then return x end")))
assert(not ok and msg:find("attempt to divide by zero", 1, true))
check("1", "local n = 0 local function f() n = n + 1 return 3 end if @integer f() then return n end")

print 'Ok'
