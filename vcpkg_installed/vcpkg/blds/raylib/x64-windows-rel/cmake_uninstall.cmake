if(NOT EXISTS "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-rel/install_manifest.txt")
  message(FATAL_ERROR "Cannot find install manifest: D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-rel/install_manifest.txt")
endif()

file(READ "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-rel/install_manifest.txt" files)
string(REGEX REPLACE "\n" ";" files "${files}")
foreach(file ${files})
  message(STATUS "Uninstalling $ENV{DESTDIR}${file}")
  if(IS_SYMLINK "$ENV{DESTDIR}${file}" OR EXISTS "$ENV{DESTDIR}${file}")
    exec_program(
      "C:/Users/lenovo/AppData/Local/vcpkg/downloads/tools/cmake-4.3.2-windows/cmake-4.3.2-windows-x86_64/bin/cmake.exe" ARGS "-E remove \"$ENV{DESTDIR}${file}\""
      OUTPUT_VARIABLE rm_out
      RETURN_VALUE rm_retval
      )
    if(NOT "${rm_retval}" STREQUAL 0)
      message(FATAL_ERROR "Problem when removing $ENV{DESTDIR}${file}")
    endif()
  else(IS_SYMLINK "$ENV{DESTDIR}${file}" OR EXISTS "$ENV{DESTDIR}${file}")
    message(STATUS "File $ENV{DESTDIR}${file} does not exist.")
  endif()
endforeach()
