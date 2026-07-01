cmake_minimum_required(VERSION 3.8)
project(rubiks_ros)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(visualization_msgs REQUIRED)

include_directories(
  src
  src/Model
  src/Solver
  src/PatternDatabases
)
rosidl_generate_interfaces(${PROJECT_NAME}
  "srv/SolveCube.srv"
  "msg/CubeState.msg"
)

add_executable(solver_node
  src/solver_node.cpp
  src/Model/RubiksCube.cpp
  src/Model/RubiksCube1dArray.cpp
  src/Model/RubiksCube3dArray.cpp
  src/PatternDatabases/NibbleArray.cpp
  src/PatternDatabases/PatternDatabase.cpp
  src/PatternDatabases/CornerPatternDatabase.cpp
  src/PatternDatabases/CornerDBMaker.cpp
  src/PatternDatabases/pdb_math.cpp
)

ament_target_dependencies(
  solver_node
  rclcpp
  visualization_msgs
)

rosidl_target_interfaces(
  solver_node
  ${PROJECT_NAME}
  "rosidl_typesupport_cpp"
)

install(
  TARGETS solver_node
  DESTINATION lib/${PROJECT_NAME}
)
ament_export_dependencies(
  rosidl_default_runtime
)

ament_package()