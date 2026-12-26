-- GC-6 #319: a file closed by a finalizer while it was being read was still used

local oldmode = collectgarbage("incremental")
local name, empty = os.tmpname(), os.tmpname()
local f = assert(io.open(name, "w"))
f:write(("1234567 "):rep(8000))  -- one line of 64000 bytes
f:close()
assert(io.open(empty, "w")):close()

local file, closed

-- creates garbage with a finalizer that closes 'file'
local function closelater()
  closed = false
  setmetatable({}, {__gc = function () closed = true; file:close() end})
end

-- repeats a read until the finalizer runs; that read must raise an error
local function check(read, ...)
  file = assert(io.open(name))
  io.input(file)
  closelater()
  local ok, msg
  repeat
    file:seek("set")
    ok, msg = pcall(read, ...)
  until closed or not ok
  assert(closed and not ok and msg:find("attempt to use a closed file", 1, true))
  assert(io.type(file) == "closed file")
end

local function checkall()
  local function read(...) return file:read(...) end
  local function lines(...) return file:lines(...)() end
  for _, r in ipairs{read, io.read, lines} do
    check(r)  -- a line
    check(r, "l")
    check(r, "L")
    check(r, "a")
    check(r, 50000)
    check(r, 5000, 0)
    check(r, 5000, "n")
    check(r, 2000, 2000, 2000, 2000)
  end
  -- file created by 'io.lines' closed when the end of the file is found
  for i = 1, 500 do
    local iter = io.lines(empty, 50000)
    local _, h = debug.getupvalue(iter, 1)
    file = h
    closelater()
    local ok, msg = pcall(iter)
    assert(ok or msg:find("closed", 1, true))
    collectgarbage("step", 0)
  end
end

checkall()
collectgarbage("generational")
checkall()
collectgarbage(oldmode)
io.input(io.stdin)

-- reads that are not interrupted
f = assert(io.open(name))
assert(f:read("n") == 1234567 and f:read(0) == "" and f:read(1) == " ")
assert(#f:read("L") == 63992 and f:read("l") == nil and f:read("a") == "")
f:close()
assert(not pcall(f.read, f))

os.remove(name)
os.remove(empty)
print("GC-6 regression OK")
