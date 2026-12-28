cmake_minimum_required(VERSION 4.2.3)
project(Shirag)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
set(CMAKE_BUILD_TYPE Debug)
option(COMPILE_WITH_DISCORD_SDK "Compile with Discord SDK" OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS on)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/extern/raylib)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/extern/raylib/) 

file(GLOB_RECURSE SOURCE_FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
if(!COMPILE_WITH_DISCORD_SDK)
  list(REMOVE_ITEM SOURCE_FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/discord/discord.cpp")
endif()

file(GLOB_RECURSE HEADER_FILES "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp")

add_library(${PROJECT_NAME} STATIC ${SOURCE_FILES})

target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

if(COMPILE_WITH_DISCORD_SDK)
  target_compile_definitions(${PROJECT_NAME} PUBLIC COMPILE_WITH_DISCORD)
  set(DISCORD_SDK_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/extern/discord_social_sdk")
  set(DISCORD_SDK_LIB_DIR "${DISCORD_SDK_ROOT}/lib/release")
  set(DISCORD_SDK_BIN_DIR "${DISCORD_SDK_ROOT}/bin/release")
  set(DISCORD_SDK_INCLUDE_DIR "${DISCORD_SDK_ROOT}/include")

  target_include_directories(${PROJECT_NAME} PUBLIC ${DISCORD_SDK_INCLUDE_DIR})

  if(WIN32)
      set(DISCORD_LIB_PATH "${DISCORD_SDK_LIB_DIR}/discord_partner_sdk.lib")
      set(DISCORD_SHARED_LIB "${DISCORD_SDK_BIN_DIR}/discord_partner_sdk.dll")
  elseif(APPLE)
      set(DISCORD_LIB_PATH "${DISCORD_SDK_LIB_DIR}/libdiscord_partner_sdk.dylib")
      set(DISCORD_SHARED_LIB "${DISCORD_SDK_LIB_DIR}/libdiscord_partner_sdk.dylib")
  else()
      set(DISCORD_LIB_PATH "${DISCORD_SDK_LIB_DIR}/libdiscord_partner_sdk.so")
      set(DISCORD_SHARED_LIB "${DISCORD_SDK_LIB_DIR}/libdiscord_partner_sdk.so")
  endif()

  target_link_libraries(${PROJECT_NAME} ${DISCORD_LIB_PATH})
endif()

target_link_libraries(${PROJECT_NAME} "raylib")

set_target_properties(${PROJECT_NAME} PROPERTIES PUBLIC_HEADER "${HEADER_FILES}")

find_package(Doxygen)
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
  if (DOXYGEN_FOUND)
    add_custom_target(docs ALL
      COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_SOURCE_DIR}/Doxyfile
      WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
      COMMENT "Running Doxygen"
    )
  else()
    message(STATUS "Doxygen not found, not building docs")
  endif()
endif()