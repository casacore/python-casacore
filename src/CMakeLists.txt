set(_fitting_sources fit.cc fitting.cc)
set(_functionals_sources functional.cc functionals.cc)
set(_images_sources images.cc pyimages.cc)
set(_measures_sources pymeas.cc pymeasures.cc)
set(_quanta_sources quanta.cc quantamath.cc quantity.cc quantvec.cc)
set(_tables_sources pytable.cc pytableindex.cc pytableiter.cc pytablerow.cc
                    tables.cc pyms.cc)

foreach(_module ${PYTHON_CASACORE_MODULES})
  python_add_library(_${_module} MODULE WITH_SOABI ${_${_module}_sources})
endforeach()

get_directory_property(_targets BUILDSYSTEM_TARGETS)
foreach(_target ${_targets})
  string(REGEX REPLACE "^_" "casacore/" _destination "${_target}")
  target_include_directories(${_target} PRIVATE ${Boost_INCLUDE_DIRS}
                                                ${CASACORE_INCLUDE_DIRS})
  target_link_directories(${_target} PRIVATE ${CASACORE_LIBRARY_DIRS})
  target_link_libraries(${_target} PRIVATE ${CASACORE_LIBRARIES})
  if(NOT ${CMAKE_SYSTEM_NAME} MATCHES "Darwin")
    target_link_options(${_target} PRIVATE "LINKER:--as-needed")
  endif()
  install(TARGETS ${_target} LIBRARY DESTINATION ${_destination}
                                     COMPONENT libraries)
endforeach()
