# example-soralog
Project to reuse the soralog package created with Conan C and C++ package manager


```shell
$ conan --version
Conan version 2.36.0

$ conan profile show
Host profile:
[settings]
arch=armv8
build_type=Release
compiler=apple-clang
compiler.cppstd=20
compiler.libcxx=libc++
compiler.version=21
os=Macos
[conf]
tools.build:jobs=8
tools.cmake.cmaketoolchain:generator=Unix Makefiles
tools.cmake:cmake_program=/Users/penghuaping/.conan2/p/cmake4a54f96f17849/p/CMake.app/Contents/bin/cmake

Build profile:
[settings]
arch=armv8
build_type=Release
compiler=apple-clang
compiler.cppstd=20
compiler.libcxx=libc++
compiler.version=21
os=Macos
[conf]
tools.build:jobs=8
tools.cmake.cmaketoolchain:generator=Unix Makefiles
tools.cmake:cmake_program=/Users/penghuaping/.conan2/p/cmake4a54f96f17849/p/CMake.app/Contents/bin/cmake
```


```shell
$ cmake --version
cmake version 4.5.1

CMake suite maintained and supported by Kitware (kitware.com/cmake).
```

```shell
$ gcc --version
Apple clang version 21.0.0 (clang-2100.3.20.102)
Target: arm64-apple-darwin27.3.0
Thread model: posix
InstalledDir: /Applications/Xcode-beta.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin
```

```shell
$ g++ --version
Apple clang version 21.0.0 (clang-2100.3.20.102)
Target: arm64-apple-darwin27.3.0
Thread model: posix
InstalledDir: /Applications/Xcode-beta.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin
```

编译

```shell
$ ./build.sh
```

运行

```shell
$ ./run.sh
```
