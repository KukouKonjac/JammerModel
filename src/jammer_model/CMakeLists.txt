set(PROJ_NAME jammer_model)

file(GLOB SRCS *.cc *.h *.cpp)
set(EXPORTED_HDR ${CMAKE_CURRENT_SOURCE_DIR}/${PROJ_NAME}_export.h)
set(SRCS ${SRCS} ${EXPORTED_HDR})

include_directories(${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/csmodel_base
)

link_directories(${CMAKE_LIBRARY_OUTPUT_DIRECTORY})

add_library(${PROJ_NAME} SHARED ${SRCS} )

if(UNIX)
target_link_libraries(${PROJ_NAME} dl)
endif(UNIX)

generate_export_header(${PROJ_NAME} EXPORT_FILE_NAME ${EXPORTED_HDR})
