file(GLOB SRCS *.cpp *.cc *.h)
file(GLOB CSCONFIG_SRCS "${CMAKE_SOURCE_DIR}/src/csconfig/*.h" "${CMAKE_SOURCE_DIR}/src/csconfig/*.cc")

include_directories(
  ${CMAKE_SOURCE_DIR}/src/csmodel_base
  ${CMAKE_SOURCE_DIR}/src/csconfig
  ${CMAKE_SOURCE_DIR}/external
)

link_directories(${CMAKE_LIBRARY_OUTPUT_DIRECTORY})
link_libraries(jammer_model)

if(WIN32)
add_compile_options(/utf-8)
else(WIN32)
link_libraries(dl)
endif(WIN32)

add_executable(model_test ${SRCS} ${CSCONFIG_SRCS})
SET(OutDir ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIG>)

set_target_properties(model_test PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${OutDir}")