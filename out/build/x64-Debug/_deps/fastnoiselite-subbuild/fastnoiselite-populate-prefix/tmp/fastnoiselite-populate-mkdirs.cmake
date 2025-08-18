# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "B:/ScranVox/out/build/x64-Debug/_deps/fastnoiselite-src")
  file(MAKE_DIRECTORY "B:/ScranVox/out/build/x64-Debug/_deps/fastnoiselite-src")
endif()
file(MAKE_DIRECTORY
  "B:/ScranVox/out/build/x64-Debug/_deps/fastnoiselite-build"
  "B:/ScranVox/out/build/x64-Debug/_deps/fastnoiselite-subbuild/fastnoiselite-populate-prefix"
  "B:/ScranVox/out/build/x64-Debug/_deps/fastnoiselite-subbuild/fastnoiselite-populate-prefix/tmp"
  "B:/ScranVox/out/build/x64-Debug/_deps/fastnoiselite-subbuild/fastnoiselite-populate-prefix/src/fastnoiselite-populate-stamp"
  "B:/ScranVox/out/build/x64-Debug/_deps/fastnoiselite-subbuild/fastnoiselite-populate-prefix/src"
  "B:/ScranVox/out/build/x64-Debug/_deps/fastnoiselite-subbuild/fastnoiselite-populate-prefix/src/fastnoiselite-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "B:/ScranVox/out/build/x64-Debug/_deps/fastnoiselite-subbuild/fastnoiselite-populate-prefix/src/fastnoiselite-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "B:/ScranVox/out/build/x64-Debug/_deps/fastnoiselite-subbuild/fastnoiselite-populate-prefix/src/fastnoiselite-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
