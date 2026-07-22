# Install script for directory: D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/src/5.5-966575b391.clean/src

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/pkgs/raylib_x64-windows/debug")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Debug")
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
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE STATIC_LIBRARY OPTIONAL FILES "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-dbg/raylib/raylib.lib")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/bin" TYPE SHARED_LIBRARY FILES "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-dbg/raylib/raylib.dll")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include" TYPE FILE FILES
    "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/src/5.5-966575b391.clean/src/raylib.h"
    "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/src/5.5-966575b391.clean/src/rlgl.h"
    "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/src/5.5-966575b391.clean/src/raymath.h"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/pkgconfig" TYPE FILE FILES "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-dbg/raylib/raylib.pc")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/raylib" TYPE FILE FILES "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-dbg/raylib/raylib-config-version.cmake")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/raylib" TYPE FILE FILES "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/src/5.5-966575b391.clean/src/../cmake/raylib-config.cmake")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "D:/A2026 S1/ECSE/ECSEDesign-SkilledTetris/vcpkg_installed/vcpkg/blds/raylib/x64-windows-dbg/raylib/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
