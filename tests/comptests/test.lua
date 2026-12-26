-- Compiles and runs the compiler tests, see tests.lua for the list

local function runfile(file)
    --local f = compiler.loadfile(file, "--verbose --dump-ir")
    local f = compiler.loadfile(file)
    assert(f and type(f) == 'function')
    f()
end

for _, test in ipairs(dofile("tests.lua")) do
    local file = "inputs/" .. test[1]
    if test.before then
        test.before()
    end
    if test.compile then
        runfile(file)
    else
        dofile(file)
    end
end

local failed = failed_count()
if failed > 0 then
    error(failed .. " lua-Harness checks failed, search the output for 'not ok'")
end

print 'SUCCESS'

