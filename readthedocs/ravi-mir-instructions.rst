Instructions for Building With MIR JIT support
==============================================

Building with MIR support is straightforward as MIR is included in Ravi. On Linux or Mac OSX::

   mkdir build
   cd build
   cmake -DCMAKE_INSTALL_PREFIX=$HOME/Software/ravi -DCMAKE_BUILD_TYPE=Release ..
   make install
   
That's it. 

For Windows, assuming you have Visual Studio 2019 or later installed, you can build as follows::

   mkdir build
   cd build
   cmake -DCMAKE_INSTALL_PREFIX=/Software/ravi -DCMAKE_BUILD_TYPE=Release ..
   cmake --build . --config Release --target INSTALL

On Windows x64, raising errors through JIT compiled code requires stack unwinding support in MIR. The copy of MIR included
in Ravi has a `patch <https://github.com/dibyendumajumdar/ravi/blob/master/patches/mir-win64-unwind.md>`_ that provides this.

Build Options
-------------

* `-DNO_JIT=ON` disables MIR JIT, `OFF` by default.
* `-DASAN=ON` enables the address sanitizer in debug builds if the compiler supports it, `OFF` by default.
* `-DRAVICOMP=OFF` disables the new `compiler` module, enabled by default.
* `-DLTESTS=OFF` disables internal validation tests on debug builds, enabled by default.
* `-DSTATIC_BUILD=ON` builds a static version of Ravi, `OFF` by default.
* `-DCOMPUTED_GOTO=OFF` stops the interpreter using computed gotos on gcc and clang, enabled by default.
* `-DCMAKE_BUILD_TYPE=Debug` enables debug build.
* `-DCMAKE_BUILD_TYPE=Release` enables release build.
