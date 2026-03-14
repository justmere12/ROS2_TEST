cmake_minimum_required(VERSION 3.8)
project(hello_world_pkg)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)


find_package(rmw REQUIRED)
find_package(rosidl_typesupport_interface REQUIRED)
find_package(rcl_interfaces REQUIRED)
find_package(rosidl_runtime_c REQUIRED)
find_package(rosidl_runtime_cpp REQUIRED)

add_executable(hello_publisher src/hello_publisher.cpp)
add_executable(hello_subscriber src/hello_subscriber.cpp)

target_include_directories(hello_publisher PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
  ${rclcpp_INCLUDE_DIRS}
  ${std_msgs_INCLUDE_DIRS}
  ${rmw_INCLUDE_DIRS}
  ${rosidl_typesupport_interface_INCLUDE_DIRS}
  ${rcl_interfaces_INCLUDE_DIRS}
  ${rosidl_runtime_c_INCLUDE_DIRS}
  ${rosidl_runtime_cpp_INCLUDE_DIRS}
)

target_include_directories(hello_subscriber PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
  ${rclcpp_INCLUDE_DIRS}
  ${std_msgs_INCLUDE_DIRS}
  ${rmw_INCLUDE_DIRS}
  ${rosidl_typesupport_interface_INCLUDE_DIRS}
  ${rcl_interfaces_INCLUDE_DIRS}
  ${rosidl_runtime_c_INCLUDE_DIRS}
  ${rosidl_runtime_cpp_INCLUDE_DIRS}
)

ament_target_dependencies(hello_publisher 
  rclcpp
  std_msgs
  rmw
  rosidl_typesupport_interface
  rcl_interfaces
  rosidl_runtime_c
  rosidl_runtime_cpp
)

ament_target_dependencies(hello_subscriber
  rclcpp
  std_msgs
  rmw
  rosidl_typesupport_interface
  rcl_interfaces
  rosidl_runtime_c
  rosidl_runtime_cpp
)

target_compile_features(hello_publisher PUBLIC cxx_std_17)  # Require C99 and C++17
target_compile_features(hello_subscriber PUBLIC cxx_std_17)

install(TARGETS hello_publisher hello_subscriber
  DESTINATION lib/${PROJECT_NAME})


if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()

