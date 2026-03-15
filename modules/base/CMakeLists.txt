add_library(tools_base SHARED config_manager.cc duration.cc node_time.cc i_log.cpp)
target_compile_definitions(
    tools_base 
    PRIVATE 
    WORK_ROOT_PATH="${PROJECT_SOURCE_DIR}"
)
target_link_libraries(tools_base ${PROTOBUF_LIBRARIES} )
install(TARGETS tools_base LIBRARY DESTINATION ${PROJECT_BINARY_DIR}/lib )