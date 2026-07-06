cmake_minimum_required(VERSION 4.2)
project(infra_interface VERSION 1.0.0 LANGUAGES CXX)
add_library(infra_interface INTERFACE)
target_include_directories(infra_interface INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

set(INFRA_INTERFACE_SDK_INCLUDE_DIR
    "${WALI_INFRA_IMPL_ROOT}/infra_interface/include"
    CACHE PATH "infra_interface sdk include directory"
)

add_custom_target(infra_interface_sdk_headers ALL
    COMMAND ${CMAKE_COMMAND} -E rm -rf "${INFRA_INTERFACE_SDK_INCLUDE_DIR}"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${INFRA_INTERFACE_SDK_INCLUDE_DIR}"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/include/wali/infra_interface"
            "${INFRA_INTERFACE_SDK_INCLUDE_DIR}/wali/infra_interface"
    VERBATIM
)

