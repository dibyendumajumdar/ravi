-- INTERPRETER_REVIEW.md Bug-12 (#338): a bound of a numeric 'for' loop that
-- starts with '#' was assumed to be an integer, even if '#t' was only the first
-- operand, as in 'for i = 1, #t / 2'.

local env = setmetatable({
  t = {1, 2, 3},
  t4 = {1, 2, 3, 4},
  s = "abc",
  half = setmetatable({}, {__len = function() return 2.5 end}),
  whole = setmetatable({}, {__len = function() return 3.0 end}),
  numeral = setmetatable({}, {__len = function() return "3" end}),
  text = setmetatable({}, {__len = function() return "x" end}),
  no = setmetatable({}, {__len = function() return false end}),
}, {__index = _G})

-- Runs the loop and returns the values of the loop variable, at most 5
local function run(bounds, prefix)
  local code = (prefix or "") .. " local r = {} for i = " .. bounds ..
    " do r[#r + 1] = tostring(i) if #r == 5 then break end end return table.concat(r, ' ')"
  return pcall(assert(load(code, code, "t", env)))
end

local function check(expected, bounds, prefix)
  local ok, actual = run(bounds, prefix)
  if not ok or actual ~= expected then
    error(bounds .. "\nexpected: " .. expected .. "\nactual: " .. tostring(actual), 2)
  end
end

local function check_error(expected, bounds)
  local ok, msg = run(bounds)
  if ok or not msg:find(expected, 1, true) then
    error(bounds .. "\nexpected error: " .. expected .. "\nactual: " .. tostring(msg), 2)
  end
end

-- limit: rounded down, and the loop variable is an integer
check("1 2 3", "1, #t")
check("1 2", "1, #t - 1")
check("1 2 3 4", "1, #t + 1")
check("1", "1, #t / 2")
check("1 2", "1, #t4 / 2")
check("1", "1, #t * 0.5")
check("1 2 3", "1, #t + 0.5")
check("1 2", "1, #t and 2.5")
check("1 2", "1, #t and 2.5 or #t4")
check("", "1, #t / 4")
check("1", "1, #s / 2")
check("1 2 3", "1, #s")
check("1", "1, #a / 2", "local a: integer[] = {1, 2, 3}")
check("1", "1, #a / 2", "local a: number[] = {1, 2, 3}")
check("1", "1, #a / 2", "local a: table = {1, 2, 3}")
check("1 2", "1, #half")
check("1 2 3", "1, #half + 1")
check("1 2 3", "1, #whole")
check("1 2 3", "1, #numeral")

-- constant step greater than 1
check("1 3", "1, #t4 - 0.5, 2")
check("1", "1, #t / 2, 2")
check("1 3", "1, #t * 1.0, 2")

-- limits outside the range of integers
check("1 2 3 4 5", "1, #t * math.huge")
check("1 3 5 7 9", "1, #t * math.huge, 2")
check("", "1, #t * -math.huge")
check("", "1, #t * (0/0)")
check("", "1, #t * -1e300, 2")
check("", "math.mininteger, #t * -math.huge")
check("", "i0, #t * -math.huge", "local i0: integer = math.mininteger")
check("", "i0, #t * -math.huge, 2", "local i0: integer = math.mininteger")
check("9223372036854775806 9223372036854775807", "i0, #t * 0 + math.maxinteger",
      "local i0: integer = math.maxinteger - 1 local n = 0" ..
      " for i = i0, #t * 0 + math.maxinteger do n = n + 1 if n == 2 then break end end" ..
      " if n ~= 2 then error('n') end do return '9223372036854775806 9223372036854775807' end")

-- negative and variable steps
check("3 2 1", "#t, 1, -1")
check("2 1", "#t - 1, 1, -1")
check("4 3 2 1", "#t + 1, 1, -1")
check("5 4 3", "5, #t, -1")
check("1 3", "1, #t, k", "local k = 2")
check("1 3", "1, #t, k", "local k: integer = 2")
check("5 3", "5, #t, k", "local k: integer = -2")

-- start: a float gives a float loop
check("1.5 2.5", "#t / 2, 3")
check("3.0 2.0 1.0", "#t * 1.0, 1, -1")
check("2.5 3.5", "#t and 2.5, 4")
check("2.5 3.5", "#t and 2.5 or #t4, 4")
check("3 4", "#no or #t, 4")
check("3.5 2.5 1.5", "#t + 0.5, 1, -1")
check("6 5", "#t + #t, 5, -1")
check("5 4", "#t + n, 4, -1", "local n = 2")
check("2.5 1.5", "#half, 1, -1")
check("3.0 2.0 1.0", "#whole, 1, -1")
check("3.5 2.5 1.5", "#half + 1, 1, -1")
check("3 2 1", "@integer #t, 1, -1")
check("3 2 1", "#a, 1, -1", "local a: integer[] = {1, 2, 3}")
check("1.5 2.5", "#half - 1, 3")
check("1.5 2.5", "#t / 2, #t")
check("1.5 0.5", "#a / 2, 0, -1", "local a: integer[] = {1, 2, 3}")

-- step
check("1 4", "1, 4, #t")
check("1.0 3.5", "1, 4, #half")
check("1 3", "1, 4, #t - 1")
check("1.0 2.5 4.0", "1, 4, #t / 2")
check("1.0 3.5", "1, 4, #t and 2.5")
check("1.0 2.5 4.0", "1, 4, #half - 1")

-- the loop variable can be used as an integer
check("ok", "1, 1", [[
  local a: number[] = {1, 2, 3, 4}
  local n: number = 0.0
  for i = 1, #a / 2 do n = n + a[i] end
  for i = 1, #t4 / 2 do local j: integer = i n = n + a[j + 1] end
  for i = 4, #t / 2, -1 do n = n + i // 1 end
  assert(n == 17.0)
  do return "ok" end]])

-- nested loops, and a loop that is entered again with another type of limit
check("ok", "1, 1", [[
  local n = 0
  for _, x in ipairs{t, half, t4, whole} do
    for i = 1, #x do for j = 1, #x / 2 do n = n + 1 end end
  end
  assert(n == 3 + 2 + 8 + 3)
  do return "ok" end]])

-- errors
check_error("limit must be a number", "1, #text")
check_error("limit must be a number", "1, #t .. 'x'")
check_error("limit must be a number", "1, #t and nil, 2")
check_error("limit must be a number", "1, #t == 3")
check_error("initial value must be a number", "#text, 1, -1")

print 'Ok'
