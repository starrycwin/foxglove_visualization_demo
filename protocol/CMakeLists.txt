file(GLOB_RECURSE PROTO_FILES_LIST "${PROJECT_SOURCE_DIR}/protocol/*.pb.cc" )

add_library(protocol SHARED 
    ${PROTO_FILES_LIST}
)
target_link_libraries(protocol ${PROTOBUF_LIBRARIES} )

install(TARGETS protocol LIBRARY DESTINATION ${PROJECT_BINARY_DIR}/lib )