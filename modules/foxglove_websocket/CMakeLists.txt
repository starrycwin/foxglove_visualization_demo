

set(MODULE_NAME "foxglove_websocket")

add_library(${MODULE_NAME} SHARED src/base64.cpp src/parameter.cpp src/serialization.cpp src/server_factory.cpp)
target_include_directories(${MODULE_NAME} PUBLIC include)
target_link_libraries(${MODULE_NAME} nlohmann_json::nlohmann_json)
set_target_properties(${MODULE_NAME} PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
install(TARGETS ${MODULE_NAME} LIBRARY DESTINATION ${PROJECT_BINARY_DIR}/lib )

# install(TARGETS foxglove_websocket)
# INSTALL (DIRECTORY ${CMAKE_SOURCE_DIR}/include/
#          DESTINATION include)
# install(FILES ${CMAKE_SOURCE_DIR}/LICENSE DESTINATION ${CMAKE_INSTALL_PREFIX}/licenses/)
