target_include_directories(lomse PRIVATE ${LOM_WIN_DIR}/compat)
add_library(lomwin OBJECT ${LOM_WIN_DIR}/win_posix.c)
target_include_directories(lomwin PRIVATE ${LOM_WIN_DIR}/compat)
target_link_libraries(lomse PRIVATE lomwin pthread winmm)
target_sources(lomse PRIVATE ${LOM_WIN_DIR}/abi_check.c)
find_package(Python3 COMPONENTS Interpreter REQUIRED)
add_custom_target(lom_layouts
  COMMAND ${CMAKE_COMMAND} -E env PYTHONDONTWRITEBYTECODE=1 ${Python3_EXECUTABLE} -I ${LOM_WIN_DIR}/check_layouts.py ${LOM_LLVM_MINGW} ${LOM_SDL3} ${LOM_ZLIB} ${LOM_WIN_SYS}
  VERBATIM)
add_dependencies(lomse lom_layouts)
set_property(TARGET lomse PROPERTY C_LINKER_LAUNCHER ${Python3_EXECUTABLE} -B -I ${LOM_WIN_DIR}/link.py ${LOM_LLVM_MINGW} win_posix.c)
set_property(TARGET lomse PROPERTY CXX_LINKER_LAUNCHER ${Python3_EXECUTABLE} -B -I ${LOM_WIN_DIR}/link.py ${LOM_LLVM_MINGW} win_posix.c)
target_link_options(lomse PRIVATE -mwindows -static -Wl,--export-all-symbols)
if(LOM_XP)
  target_link_options(lomse PRIVATE -Wl,--major-os-version=5,--minor-os-version=2,--major-subsystem-version=5,--minor-subsystem-version=2)
endif()
add_custom_command(TARGET lomse POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E env PYTHONDONTWRITEBYTECODE=1 ${Python3_EXECUTABLE} -I ${LOM_WIN_DIR}/check_imports.py ${LOM_LLVM_MINGW} ${LOM_SDL3} $<TARGET_FILE:lomse>
  VERBATIM)
target_compile_options(lomse PRIVATE "$<$<COMPILE_LANGUAGE:C>:SHELL:-include ${LOM_WIN_DIR}/compat/lom_win.h>")
set(CMAKE_CXX_USE_RESPONSE_FILE_FOR_OBJECTS 1)
set(CMAKE_CXX_LINK_EXECUTABLE "<CMAKE_CXX_COMPILER> <FLAGS> <CMAKE_CXX_LINK_FLAGS> <LINK_FLAGS> <OBJECTS> -o <TARGET> <LINK_LIBRARIES>")
add_custom_command(OUTPUT ${CMAKE_BINARY_DIR}/lomse_res.obj
  COMMAND ${LOM_LLVM_MINGW}/bin/x86_64-w64-mingw32-windres ${lom_rc_flags} -I ${LOM_WIN_DIR} ${LOM_WIN_DIR}/lomse.rc -O coff -o ${CMAKE_BINARY_DIR}/lomse_res.obj
  DEPENDS ${LOM_WIN_DIR}/lomse.rc ${LOM_WIN_DIR}/lomse.manifest ${LOM_WIN_DIR}/lomse-xp.manifest ${LOM_WIN_DIR}/../../platform/include/lom_version.h VERBATIM)
target_sources(lomse PRIVATE ${CMAKE_BINARY_DIR}/lomse_res.obj)
set_source_files_properties(${CMAKE_BINARY_DIR}/lomse_res.obj PROPERTIES EXTERNAL_OBJECT TRUE GENERATED TRUE)
