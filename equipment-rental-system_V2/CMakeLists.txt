# CMakeLists.txt
#
# Inspiration: https://keasigmadelta.com/blog/cmake-tutorial-getting-started/#writing-your
#
# Def Cmake version
cmake_minimum_required(VERSION 3.24)

# Set project's name
project(equipment-rental-system)

# Compiles using C++17 standard (-std=C++17)
# needed for insert_or_assign and "for (const auto &[id, item] : ...)"
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Our Project files
set(SOURCE_FILES
    src/main.cpp
    src/controller/menus.cpp
    src/model/Date.cpp
    src/model/Item.cpp
    src/model/Order.cpp
    src/model/Price.cpp
    src/service/ItemCSVDatabase.cpp
    src/service/OrderCSVDatabase.cpp
    src/util/InputUtils.cpp
    src/util/TableUtils.cpp
  )

add_executable(${PROJECT_NAME} ${SOURCE_FILES})
