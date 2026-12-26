-- Bug-2 in readthedocs/BYTECODE_JIT_ISSUES.md
-- ravi.jit(false) must prevent both explicit and automatic compilation

local old_jit = ravi.jit(true)
if not ravi.jit() then
  print 'JIT not available, skipped'
  return
end
local old_auto, old_size, old_count = ravi.auto()

-- Each call returns a function that has its own prototype
local function new() return assert(load("local a = ... ; return a + 1")) end

local function run(f)
  for i = 1, 5 do assert(f(i) == i + 1) end
end

-- jit, auto, whether run() compiles, whether ravi.compile() compiles
local cases = {
  { true,  false, false, true  },
  { true,  true,  true,  true  },
  { false, false, false, false },
  { false, true,  false, false },
}
for _, c in ipairs(cases) do
  local jit, auto, by_auto, by_compile = c[1], c[2], c[3], c[4]
  ravi.jit(jit)
  ravi.auto(auto, 1, 1)
  assert(ravi.jit() == jit)

  local f = new()
  run(f)
  assert(ravi.iscompiled(f) == by_auto)

  local g = new()
  assert(ravi.compile(g) == by_compile)
  assert(ravi.iscompiled(g) == by_compile)
  run(g)
  assert(ravi.iscompiled(g) == by_compile)
end
print 'jit and auto settings OK'

-- A table of functions; they can be compiled once the JIT is on again
do
  ravi.jit(false)
  ravi.auto(false)
  local f, g, h = new(), new(), new()
  assert(ravi.compile{f, g} == false)
  assert(not ravi.iscompiled(f) and not ravi.iscompiled(g))
  ravi.auto(true, 1, 1)
  run(h)
  assert(not ravi.iscompiled(h))

  ravi.jit(true)
  assert(not ravi.iscompiled(f) and not ravi.iscompiled(h))
  assert(ravi.compile{f, g} == true)
  assert(ravi.iscompiled(f) and ravi.iscompiled(g))
  run(h)
  assert(ravi.iscompiled(h))
  run(f)
  run(g)
end
print 'JIT on again OK'

-- A function that is already compiled is not affected
do
  ravi.auto(false)
  local f = new()
  assert(ravi.compile(f))
  ravi.jit(false)
  assert(ravi.iscompiled(f))
  assert(ravi.compile(f) == true)
  run(f)
end
print 'already compiled OK'

ravi.auto(old_auto, old_size, old_count)
ravi.jit(old_jit)
