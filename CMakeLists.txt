cmake_minimum_required(VERSION 3.10)
project(ubus-esp-module)

add_compile_options( -g )

add_executable(uespm
    ${CMAKE_SOURCE_DIR}/src/devices.c 
    ${CMAKE_SOURCE_DIR}/src/onoff_pin.c
    ${CMAKE_SOURCE_DIR}/src/get.c
    ${CMAKE_SOURCE_DIR}/src/ports.c
    ${CMAKE_SOURCE_DIR}/src/io.c
    ${CMAKE_SOURCE_DIR}/src/ubus_paths.c 
    ${CMAKE_SOURCE_DIR}/src/main.c 
)

target_link_libraries(uespm
    ubus
    ubox
    blobmsg_json
    serialport
)

install(TARGETS uespm
    RUNTIME DESTINATION bin
)