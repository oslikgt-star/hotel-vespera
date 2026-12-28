# Hotel Véspera - CMake toolchain for Android ARM64 (API 26+)
#
# Standard path: uses the Android NDK's own clang (r26+).
# Fallback path: some constrained environments cannot execute the NDK's
# Android-hosted binaries (for example an Alpine Linux chroot on a phone).
# In that case a native host clang/LLVM is used against the NDK sysroot,
# headers and runtime libraries. Both paths produce ordinary Android ARM64
# shared libraries; nothing here depends on Unreal Engine.

set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)
set(ANDROID TRUE)
set(HOTEL_ANDROID_BUILD TRUE)

# Do not embed build-tree RPATH/RUNPATH in Android shared libraries.
# The Android linker resolves DT_NEEDED by the APK's jniLibs directory.
set(CMAKE_SKIP_RPATH TRUE CACHE BOOL "" FORCE)
set(CMAKE_SKIP_INSTALL_RPATH TRUE CACHE BOOL "" FORCE)
set(CMAKE_SKIP_BUILD_RPATH TRUE CACHE BOOL "" FORCE)
set(CMAKE_BUILD_WITH_INSTALL_RPATH FALSE CACHE BOOL "" FORCE)
set(CMAKE_INSTALL_RPATH "")
set(CMAKE_BUILD_RPATH "")

if(NOT ANDROID_NDK_HOME AND DEFINED ENV{ANDROID_NDK_HOME})
  set(ANDROID_NDK_HOME "$ENV{ANDROID_NDK_HOME}")
elseif(NOT ANDROID_NDK_HOME AND DEFINED ENV{ANDROID_NDK_ROOT})
  set(ANDROID_NDK_HOME "$ENV{ANDROID_NDK_ROOT}")
endif()
if(NOT ANDROID_NDK_HOME)
  message(FATAL_ERROR "ANDROID_NDK_HOME is not set. Point it to an Android NDK r26+ (for example .../Android/Sdk/ndk/27.2.12479018).")
endif()
file(TO_CMAKE_PATH "${ANDROID_NDK_HOME}" ANDROID_NDK_HOME)
get_filename_component(ANDROID_NDK_HOME "${ANDROID_NDK_HOME}" ABSOLUTE)
if(NOT EXISTS "${ANDROID_NDK_HOME}/toolchains/llvm/prebuilt/linux-x86_64/sysroot")
  message(FATAL_ERROR "ANDROID_NDK_HOME does not look like an Android NDK: ${ANDROID_NDK_HOME}")
endif()
set(ANDROID_NDK "${ANDROID_NDK_HOME}")

set(NDK_API 26)
set(_ndk_tc "${ANDROID_NDK_HOME}/toolchains/llvm/prebuilt/linux-x86_64")
set(_api_triple "aarch64-linux-android${NDK_API}")
set(CMAKE_SYSROOT "${_ndk_tc}/sysroot")
set(CMAKE_C_COMPILER_TARGET "${_api_triple}")
set(CMAKE_CXX_COMPILER_TARGET "${_api_triple}")

# Android libraries are not versioned (libfoo.so, never libfoo.so.10).
set(CMAKE_PLATFORM_NO_VERSIONED_SONAME TRUE CACHE BOOL "" FORCE)

# Prefer the real NDK compiler when it can run on this host.
set(_ndk_clang "${_ndk_tc}/bin/${_api_triple}-clang")
set(_ndk_clangxx "${_ndk_tc}/bin/${_api_triple}-clang++")
set(_ndk_clang_ok FALSE)
if(EXISTS "${_ndk_clang}" AND EXISTS "${_ndk_clangxx}")
  execute_process(COMMAND "${_ndk_clang}" --version RESULT_VARIABLE _ndk_rc OUTPUT_QUIET ERROR_QUIET)
  if(_ndk_rc EQUAL 0)
    set(_ndk_clang_ok TRUE)
  endif()
endif()

if(_ndk_clang_ok)
  message(STATUS "Hotel Véspera toolchain: NDK clang (${_api_triple})")
  set(CMAKE_C_COMPILER "${_ndk_clang}")
  set(CMAKE_CXX_COMPILER "${_ndk_clangxx}")
  set(CMAKE_C_FLAGS_INIT "--sysroot=${CMAKE_SYSROOT}")
  set(CMAKE_CXX_FLAGS_INIT "--sysroot=${CMAKE_SYSROOT} -static-libstdc++")
  set(CMAKE_EXE_LINKER_FLAGS_INIT "")
  set(CMAKE_SHARED_LINKER_FLAGS_INIT "")
  set(CMAKE_MODULE_LINKER_FLAGS_INIT "")
else()
  # Fallback: host clang + NDK sysroot + NDK runtime libraries.
  find_program(HOTEL_HOST_CLANG NAMES clang-22 clang-21 clang-20 clang-19 clang-18 clang)
  find_program(HOTEL_HOST_CLANGXX NAMES clang++-22 clang++-21 clang++-20 clang++-19 clang++-18 clang++)
  if(NOT HOTEL_HOST_CLANG OR NOT HOTEL_HOST_CLANGXX)
    message(FATAL_ERROR "The NDK clang cannot run on this host and no host clang/clang++ was found. Install Android Studio's SDK/NDK on a normal desktop or install LLVM (clang, lld) on this machine.")
  endif()
  execute_process(COMMAND "${HOTEL_HOST_CLANG}" -print-resource-dir OUTPUT_VARIABLE _host_res OUTPUT_STRIP_TRAILING_WHITESPACE RESULT_VARIABLE _res_rc)
  if(NOT _res_rc EQUAL 0 OR NOT EXISTS "${_host_res}/include")
    message(FATAL_ERROR "Could not query the host clang resource directory.")
  endif()
  file(GLOB _builtins_list "${_ndk_tc}/lib/clang/*/lib/linux/libclang_rt.builtins-aarch64-android.a")
  file(GLOB _unwind_list "${_ndk_tc}/lib/clang/*/lib/linux/aarch64/libunwind.a")
  if(NOT _builtins_list OR NOT _unwind_list)
    message(FATAL_ERROR "NDK runtime libraries (libclang_rt.builtins / libunwind) were not found under ${_ndk_tc}.")
  endif()
  list(SORT _builtins_list)
  list(SORT _unwind_list)
  list(GET _builtins_list -1 _builtins)
  list(GET _unwind_list -1 _unwind)

  set(HOTEL_ANDROID_SHIM_DIR "${CMAKE_BINARY_DIR}/host-clang-shim")
  set(_shim_libdir "${HOTEL_ANDROID_SHIM_DIR}/lib/aarch64-unknown-linux-android${NDK_API}")
  file(MAKE_DIRECTORY "${_shim_libdir}")
  if(NOT EXISTS "${HOTEL_ANDROID_SHIM_DIR}/include")
    file(CREATE_LINK "${_host_res}/include" "${HOTEL_ANDROID_SHIM_DIR}/include" SYMBOLIC)
  endif()
  file(CREATE_LINK "${_builtins}" "${_shim_libdir}/libclang_rt.builtins.a" SYMBOLIC)
  file(CREATE_LINK "${_unwind}" "${_shim_libdir}/libunwind.a" SYMBOLIC)
  # The host clang driver (musl) passes -lssp_nonshared to the linker, but
  # NDK r30 no longer ships that archive. Provide an empty stub archive.
  find_program(HOTEL_HOST_AR NAMES llvm-ar ar)
  if(NOT EXISTS "${_shim_libdir}/libssp_nonshared.a" AND HOTEL_HOST_AR)
    file(WRITE "${HOTEL_ANDROID_SHIM_DIR}/ssp_stub.c" "void hotel_vespera_ssp_stub(void) {}\n")
    execute_process(
      COMMAND "${HOTEL_HOST_CLANG}" --target=${_api_triple} --sysroot=${CMAKE_SYSROOT} -fno-stack-protector
              -c "${HOTEL_ANDROID_SHIM_DIR}/ssp_stub.c" -o "${HOTEL_ANDROID_SHIM_DIR}/ssp_stub.o"
      RESULT_VARIABLE _ssp_cc_rc OUTPUT_QUIET ERROR_QUIET)
    if(_ssp_cc_rc EQUAL 0)
      execute_process(COMMAND "${HOTEL_HOST_AR}" rcs "${_shim_libdir}/libssp_nonshared.a" "${HOTEL_ANDROID_SHIM_DIR}/ssp_stub.o"
                      RESULT_VARIABLE _ssp_ar_rc OUTPUT_QUIET ERROR_QUIET)
    endif()
    if(NOT _ssp_cc_rc EQUAL 0 OR NOT _ssp_ar_rc EQUAL 0)
      message(WARNING "Could not build libssp_nonshared.a stub; if linking fails, use the NDK's own clang on a host where it runs.")
    endif()
  endif()

  message(STATUS "Hotel Véspera toolchain: NDK clang is not executable here; using host ${HOTEL_HOST_CLANG} + NDK sysroot")
  set(CMAKE_C_COMPILER "${HOTEL_HOST_CLANG}")
  set(CMAKE_CXX_COMPILER "${HOTEL_HOST_CLANGXX}")
  set(_host_common "--sysroot=${CMAKE_SYSROOT} -resource-dir=${HOTEL_ANDROID_SHIM_DIR} -fno-stack-protector")
  set(CMAKE_C_FLAGS_INIT "${_host_common}")
  set(CMAKE_CXX_FLAGS_INIT "${_host_common} -static-libstdc++")
  set(CMAKE_EXE_LINKER_FLAGS_INIT "-fuse-ld=lld")
  set(CMAKE_SHARED_LINKER_FLAGS_INIT "-fuse-ld=lld")
  set(CMAKE_MODULE_LINKER_FLAGS_INIT "-fuse-ld=lld")
  find_program(HOTEL_HOST_RANLIB NAMES llvm-ranlib ranlib)
  if(HOTEL_HOST_AR)
    set(CMAKE_AR "${HOTEL_HOST_AR}")
  endif()
  if(HOTEL_HOST_RANLIB)
    set(CMAKE_RANLIB "${HOTEL_HOST_RANLIB}")
  endif()
endif()

set(CMAKE_FIND_ROOT_PATH "${CMAKE_SYSROOT}")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
