-- GC-5 #318: when os.exit closed the state, deferred functions and finalizers
-- ran while the calls that led to os.exit were still active

-- find the interpreter that runs this script
local i = 0
while arg[i] do i = i - 1 end
local prog = arg[i + 1]
local auto, minsize, mincount = ravi.auto()
local init = string.format("ravi.jit(%s) ravi.auto(%s,%d,%d)", ravi.jit(), auto,
                           minsize, mincount)

-- runs 'code' in a new process and checks its output and exit code
local function check(code, expected, expectedcode)
  local name = os.tmpname()
  local f = assert(io.open(name, "w"))
  f:write(code)
  f:close()
  local cmd = string.format('"%s" -e "%s" "%s"', prog, init, name)
  if package.config:sub(1, 1) == "\\" then cmd = '"' .. cmd .. '"' end
  local p = assert(io.popen(cmd))
  local out = p:read("a"):gsub("\r", "")
  local ok, what, rc = p:close()
  os.remove(name)
  if out ~= expected or what ~= "exit" or rc ~= (expectedcode or 0) then
    error(string.format("%s\noutput: %s\n%s %s", code, out, what, rc))
  end
end

local gc = [[
local o = setmetatable({}, {__gc = function ()
  print("gc", #debug.traceback() > 0)
end})
]]

-- a function that exits from 'n' nested calls, each with a deferred function
local function deep(body)
  return [[
local function deep(n)
  local a, b, c, d, e, f, g = 1, 2, 3, 4, 5, 6, 7
  defer local z = {}; ]] .. body .. [[ end
  if n == 0 then os.exit(true, true) end
  deep(n - 1)
  return a
end
]]
end

local lines = "defer 0\ndefer 1\ndefer 2\ndefer 3\n"
local plain = deep "print('defer ' .. n)"

-- finalizer after deferred functions
check(gc .. plain .. "deep(3)", lines .. "gc\ttrue\n")
-- deferred functions that look at the call stack
check(deep "assert(#debug.traceback() > 0); print('defer ' .. n)" .. "deep(3)", lines)
-- deferred functions that raise errors, run the collector or grow the stack
check(gc .. deep "print('defer ' .. n); error('x')" .. "deep(3)", lines .. "gc\ttrue\n")
check(gc .. deep "collectgarbage(); print('defer ' .. n)" .. "deep(3)",
      lines .. "gc\ttrue\n")
check(gc .. deep "table.pack(table.unpack({}, 1, 5000)); print('defer ' .. n)" ..
      "deep(3)", lines .. "gc\ttrue\n")
-- os.exit inside a protected call must not return to it
check(gc .. plain .. "pcall(deep, 3) print('not reached')", lines .. "gc\ttrue\n")
-- os.exit inside a coroutine closes the main thread
check(gc .. plain .. [[
local function main()
  defer print("main defer") end
  coroutine.wrap(deep)(3)
end
main()
print("not reached")]], "main defer\ngc\ttrue\n")
-- os.exit inside a finalizer
check(gc .. [[
setmetatable({}, {__gc = function () print("exit") os.exit(true, true) end})
local function f()
  defer print("defer") end
  collectgarbage()
end
f()
print("not reached")]], "exit\ndefer\ngc\ttrue\n")
-- exit code; exit without deferred functions; normal end of a script
check(gc .. [[
local function f() defer print("defer") end os.exit(7, true) end
f()]], "defer\ngc\ttrue\n", 7)
check(gc .. "os.exit(true, true)", "gc\ttrue\n")
check(gc .. "defer print('defer') end", "defer\ngc\ttrue\n")

print("GC-5 regression OK")
