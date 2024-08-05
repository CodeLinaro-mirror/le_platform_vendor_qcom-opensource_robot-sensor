cmake_minimum_required(VERSION 3.8)
project(sensor_client VERSION 1.0.0)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(PkgConfig REQUIRED)
pkg_search_module(SENSORSSEE REQUIRED sensors-see)
pkg_search_module(QMIFramwork REQUIRED qmi-framework)

include_directories(${PROJECT_SOURCE_DIR}/inc)

add_library(${PROJECT_NAME} SHARED
  src/sensor_client.cpp
)

add_executable(${PROJECT_NAME}_test
  src/sensor_client_test.cpp
)


set_target_properties(${PROJECT_NAME} PROPERTIES VERSION ${PROJECT_VERSION} SOVERSION 1)

if(SUPPORT_SNS_DIRECT_CHANNEL)
  add_definitions(-DSNS_SUPPORT_DIRECT_CHANNEL)
endif()

target_link_libraries(${PROJECT_NAME}
  ${QMIFramwork_LIBRARIES}
  ${SENSORSSEE_LIBRARIES}
)

target_link_libraries(${PROJECT_NAME}_test
  ${PROJECT_NAME}
)

install(TARGETS ${PROJECT_NAME}
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib
)

install(TARGETS ${PROJECT_NAME}_test
  RUNTIME DESTINATION bin
)

install(DIRECTORY inc/
  DESTINATION include
)