set(CYBER_APP_COMMON_LIBS ${Boost_LIBRARIES} ${OpenCV_LIBRARIES} cyber glog gflags tools_base ${PROTOBUF_LIBRARIES} protocol fastcdr fastrtps)

SET(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/bin)

add_executable(offline_viz_node foxglove_subscribe.cpp perception_viz_node.cpp)
target_link_libraries(offline_viz_node ${CYBER_APP_COMMON_LIBS} foxglove_websocket crypto ssl)
