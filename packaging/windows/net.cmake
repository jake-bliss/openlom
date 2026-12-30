# The netplay files use the C++ library, so they are built as ordinary 64-bit Windows objects and share only fixed-width types with the game.
set(lom_net_objects)
foreach(name lom_netplay lom_net_hello lom_net_state lom_net_scripts lom_netmenu lom_net_rtc)
  set(object ${CMAKE_BINARY_DIR}/${name}.native.obj)
  add_custom_command(OUTPUT ${object}
    COMMAND ${LOM_LLVM_MINGW}/bin/x86_64-w64-mingw32-clang++ -c -O2 -std=gnu++17 -fsigned-char -ffp-contract=off -DLOM_RTC=1 -DRTC_STATIC
      -ffile-prefix-map=${LOM_ROOT}=. -ffile-prefix-map=${LOM_RTC}=rtc -ffile-prefix-map=${LOM_LLVM_MINGW}=llvm-mingw
      -I ${LOM_ROOT}/platform/include -I ${LOM_ROOT}/platform/src -I ${LOM_SDL3}/include -I ${LOM_RTC}/include
      -MD -MF ${object}.d ${LOM_ROOT}/platform/src/net/${name}.cpp -o ${object}
    DEPENDS ${LOM_ROOT}/platform/src/net/${name}.cpp
    DEPFILE ${object}.d
    VERBATIM)
  list(APPEND lom_net_objects ${object})
endforeach()
set_source_files_properties(${lom_net_objects} PROPERTIES EXTERNAL_OBJECT TRUE GENERATED TRUE)
add_library(lomnet STATIC ${lom_net_objects})
set_property(TARGET lomnet PROPERTY LINKER_LANGUAGE CXX)
set(lom_net_libs)
foreach(lib datachannel-static juice-static usrsctp mbedtls mbedx509 mbedcrypto everest p256m)
  if(EXISTS ${LOM_RTC}/lib/lib${lib}.a)
    list(APPEND lom_net_libs ${LOM_RTC}/lib/lib${lib}.a)
  endif()
endforeach()
target_link_libraries(lomse PRIVATE -Wl,--whole-archive lomnet -Wl,--no-whole-archive ${lom_net_libs} ws2_32 iphlpapi bcrypt crypt32)
