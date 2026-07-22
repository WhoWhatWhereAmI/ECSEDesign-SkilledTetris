# Install script for directory: D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/src/6.0-abd625d2f0.clean/src

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/pkgs/raylib_x64-windows")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Release")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "OFF")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE STATIC_LIBRARY OPTIONAL FILES "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-rel/raylib/raylib.lib")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/bin" TYPE SHARED_LIBRARY FILES "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-rel/raylib/raylib.dll")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include" TYPE FILE FILES
    "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/src/6.0-abd625d2f0.clean/src/raylib.h"
    "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/src/6.0-abd625d2f0.clean/src/rcamera.h"
    "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/src/6.0-abd625d2f0.clean/src/rlgl.h"
    "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/src/6.0-abd625d2f0.clean/src/raymath.h"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/pkgconfig" TYPE FILE FILES "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-rel/raylib/raylib.pc")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/raylib" TYPE FILE FILES "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-rel/raylib/raylib-config-version.cmake")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/raylib" TYPE FILE FILES
    "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-rel/raylib/raylib-config-version.cmake"
    "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-rel/raylib/raylib-config.cmake"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/raylib/raylib-targets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/raylib/raylib-targets.cmake"
         "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-rel/raylib/CMakeFiles/Export/3f9a69e8808e76b29b64bee1688b3b35/raylib-targets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/raylib/raylib-targets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/raylib/raylib-targets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/raylib" TYPE FILE FILES "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-rel/raylib/CMakeFiles/Export/3f9a69e8808e76b29b64bee1688b3b35/raylib-targets.cmake")
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/raylib" TYPE FILE FILES "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-rel/raylib/CMakeFiles/Export/3f9a69e8808e76b29b64bee1688b3b35/raylib-targets-release.cmake")
  endif()
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-rel/raylib/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
