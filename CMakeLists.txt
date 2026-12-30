cmake_minimum_required(VERSION 3.16)
project(SmartBiz LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_library(shop src/Product.cpp src/InventoryManager.cpp src/SalesManager.cpp
                 src/FileManager.cpp src/Reports.cpp)
target_include_directories(shop PUBLIC include)
add_executable(smartbiz src/main.cpp)
target_link_libraries(smartbiz PRIVATE shop)

# Seed the local demo once. Reconfiguring must preserve subsequent sales.
file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/data")
foreach(name products sales)
  if(NOT EXISTS "${CMAKE_BINARY_DIR}/data/${name}.txt")
    configure_file(sample-data/${name}.txt data/${name}.txt COPYONLY)
  endif()
endforeach()

include(CTest)
if(BUILD_TESTING)
  foreach(name product inventory sales file)
    add_executable(${name}_test tests/${name}_test.cpp)
    target_link_libraries(${name}_test PRIVATE shop)
    file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/checks/${name}/data")
    add_test(NAME ${name} COMMAND ${name}_test
             WORKING_DIRECTORY "${CMAKE_BINARY_DIR}/checks/${name}")
  endforeach()
  find_package(Python3 COMPONENTS Interpreter)
  if(Python3_Interpreter_FOUND)
    add_test(NAME reports COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_SOURCE_DIR}/tests/reports_test.py" "$<TARGET_FILE:smartbiz>")
  endif()
endif()
