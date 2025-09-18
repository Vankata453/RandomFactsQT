#  RandomFactsQT
#  Copyright (C) 2025 provigz (Vankata453)
#
#  This program is free software: you can redistribute it and/or modify
#  it under the terms of the GNU General Public License as published by
#  the Free Software Foundation, either version 3 of the License, or
#  (at your option) any later version.
#
#  This program is distributed in the hope that it will be useful,
#  but WITHOUT ANY WARRANTY; without even the implied warranty of
#  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#  GNU General Public License for more details.
#
#  You should have received a copy of the GNU General Public License
#  along with this program.  If not, see <http://www.gnu.org/licenses/>.

cmake_minimum_required(VERSION 3.5)

# Initialize project

project(random-facts-qt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

include_directories(${PROJECT_SOURCE_DIR}/src)
include_directories(${CMAKE_BINARY_DIR})

# Copy data folders

file(GLOB DATA_SUBDIRS LIST_DIRECTORIES true ${PROJECT_SOURCE_DIR}/data/*)

file(REMOVE_RECURSE ${CMAKE_BINARY_DIR}/data)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/data)
file(COPY ${DATA_SUBDIRS} DESTINATION ${CMAKE_BINARY_DIR}/data)

# Get Git hash

find_package(Git)
if(GIT_FOUND)
  execute_process(COMMAND ${GIT_EXECUTABLE} rev-parse HEAD
                  RESULT_VARIABLE PACKAGE_BUILD_HASH_RESULT
                  OUTPUT_VARIABLE PACKAGE_BUILD_HASH
                  OUTPUT_STRIP_TRAILING_WHITESPACE)
  if(PACKAGE_BUILD_HASH_RESULT)
    message(WARNING "Failed to get Git hash: ${PACKAGE_BUILD_HASH_RESULT}")
  endif()
endif()

configure_file(${PROJECT_SOURCE_DIR}/version.h.in ${CMAKE_BINARY_DIR}/version.h)

# Find packages

find_package(Qt5 COMPONENTS Core Widgets Network REQUIRED)

# Add executable

file(GLOB RFQT_SOURCE ${PROJECT_SOURCE_DIR}/src/*.cpp)
add_executable(random-facts-qt ${RFQT_SOURCE})

# Link libraries

target_link_libraries(random-facts-qt PUBLIC Qt5::Core)
target_link_libraries(random-facts-qt PUBLIC Qt5::Widgets)
target_link_libraries(random-facts-qt PUBLIC Qt5::Network)
