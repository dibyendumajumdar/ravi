#!/bin/sh

LUA=$1
RUN_TRACEHOOK_TESTS=$2

if [ "$LUA" = "" ]
then
  echo "Please pass path to Ravi executable"
  exit 1
fi

run_lua53_tests() {
  arg=$1
  errmsg=$2
  cd lua53
  $LUA -e"$arg" all.lua
  rc=$?
  cd ..
  if [ $rc != 0 ]
  then
    echo "$errmsg"
    exit 1
  fi
}

run_ravi_tests() {
  dir=$1
  script=$2
  arg=$3
  cd $dir
  $LUA -e"$arg" $script
  rc=$?
  cd ..
  if [ $rc != 0 ]
  then
    echo "Test $script failed"
    exit 1
  fi
}

run_lua53_tests "_port=true ravi.jit(false)" "Lua53 interpreter test failed"
run_lua53_tests "_port=true ravi.auto(true)" "Lua53 auto JIT test failed"
run_lua53_tests "_port=true ravi.auto(true,1)" "Lua53 auto JIT all test failed"

run_ravi_tests language ravi_tests1.ravi "ravi.jit(false)"
run_ravi_tests language ravi_tests1.ravi "ravi.auto(true,1)"
run_ravi_tests language ravi_tests2.ravi "ravi.jit(false)"
run_ravi_tests language ravi_tests2.ravi "ravi.auto(true,1)"
run_ravi_tests language defer_tests.ravi "ravi.jit(false)"
run_ravi_tests language bug2_fixed_arrays.ravi "ravi.jit(false)"
run_ravi_tests language bug3_array_bounds.ravi "ravi.jit(false)"
run_ravi_tests language bug4_integer_array_conversion.ravi "ravi.jit(false)"
run_ravi_tests language bug4_integer_array_conversion.ravi "ravi.auto(true,1)"
run_ravi_tests language bug5_array_constructor.ravi "ravi.jit(false)"
run_ravi_tests language bug5_array_constructor.ravi "ravi.auto(true,1)"
run_ravi_tests language bug6_array_metamethods.lua "ravi.jit(false)"
run_ravi_tests language bug6_array_metamethods.lua "ravi.auto(true,1)"
run_ravi_tests language bug8_error_lines.lua "ravi.jit(false)"
run_ravi_tests language bug8_error_lines.lua "ravi.auto(true,1)"
run_ravi_tests language gc1_abandoned_coroutine.lua "ravi.jit(false)"
run_ravi_tests language gc1_abandoned_coroutine.lua "ravi.auto(true,1)"
run_ravi_tests language gc2_allweak_metatable.lua "ravi.jit(false)"
run_ravi_tests language gc2_allweak_metatable.lua "ravi.auto(true,1)"
run_ravi_tests language gc3_newindex_barrier.lua "ravi.jit(false)"
run_ravi_tests language gc3_newindex_barrier.lua "ravi.auto(true,1)"
run_ravi_tests language gc4_undump_reader.lua "ravi.jit(false)"
run_ravi_tests language gc4_undump_reader.lua "ravi.auto(true,1)"
run_ravi_tests language gc5_exit_defer.lua "ravi.jit(false)"
run_ravi_tests language gc5_exit_defer.lua "ravi.auto(true,1)"
run_ravi_tests language gc6_close_while_reading.lua "ravi.jit(false)"
run_ravi_tests language gc6_close_while_reading.lua "ravi.auto(true,1)"
run_ravi_tests language gc7_finalizer_stack.lua "ravi.jit(false)"
run_ravi_tests language gc7_finalizer_stack.lua "ravi.auto(true,1)"
run_ravi_tests language gc8_load_binary.lua "ravi.jit(false)"
run_ravi_tests language gc8_load_binary.lua "ravi.auto(true,1)"
run_ravi_tests language jit1_integral_floats.lua "ravi.jit(false)"
run_ravi_tests language jit1_integral_floats.lua "ravi.auto(true,1)"
run_ravi_tests language jit2_disable.lua "ravi.jit(false)"
run_ravi_tests language jit2_disable.lua "ravi.auto(true,1)"
run_ravi_tests language jit3_integer_constants.lua "ravi.jit(false)"
run_ravi_tests language jit3_integer_constants.lua "ravi.auto(true,1)"
run_ravi_tests language jit4_for_limit.lua "ravi.jit(false)"
run_ravi_tests language jit4_for_limit.lua "ravi.auto(true,1)"
run_ravi_tests language bug9_casts.lua "ravi.jit(false)"
run_ravi_tests language bug9_casts.lua "ravi.auto(true,1)"
run_ravi_tests language bug10_and_or_types.lua "ravi.jit(false)"
run_ravi_tests language bug10_and_or_types.lua "ravi.auto(true,1)"
run_ravi_tests language bug11_conditions.lua "ravi.jit(false)"
run_ravi_tests language bug11_conditions.lua "ravi.auto(true,1)"
run_ravi_tests language bug12_for_length.lua "ravi.jit(false)"
run_ravi_tests language bug12_for_length.lua "ravi.auto(true,1)"
run_ravi_tests language bug36_boolean_type.lua "ravi.jit(false)"
run_ravi_tests language bug36_boolean_type.lua "ravi.auto(true,1)"
run_ravi_tests language defer_tests.ravi "ravi.auto(true,1)"
run_ravi_tests language ravi_tests3.ravi "ravi.auto(true,1)"
run_ravi_tests language ravi_errors.ravi "ravi.auto(true,1)"
run_ravi_tests language basics.lua "ravi.auto(true,1)"
run_ravi_tests extra gaussian2.lua "ravi.auto(true,1)"
run_ravi_tests extra bittest.lua "ravi.auto(true,1)"
run_ravi_tests performance fannkuchen.ravi "ravi.auto(true,1)"
run_ravi_tests performance mandel1.ravi "ravi.auto(true,1)"
run_ravi_tests performance matmul1_ravi.lua "ravi.auto(true,1)"
run_ravi_tests performance sieve.ravi "ravi.auto(true,1)"
run_ravi_tests performance pisum.ravi "ravi.auto(true,1)"
run_ravi_tests performance md5test.lua "ravi.auto(true,1)"
run_ravi_tests comptests test_codegen.lua "ravi.jit(false)"
run_ravi_tests comptests test.lua "ravi.jit(false)"
exit 0