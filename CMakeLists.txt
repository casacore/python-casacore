cmake_minimum_required(VERSION 3.15...3.26)
project(python-casacore)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(
  Python
  COMPONENTS Interpreter Development.Module
  REQUIRED)

# Find Casacore and its dependencies
set(CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake)

# By default all modules are built. If casacore is built with only some of its
# libraries, the modules to build can be given as a semicolon-separated list.
set(_all_modules fitting functionals images measures quanta tables)
set(PYTHON_CASACORE_MODULES
    "${_all_modules}"
    CACHE STRING "python-casacore modules to build")
# The casacore components (libraries) needed by each module; other casacore
# libraries they depend on are found automatically.
set(_fitting_components scimath)
set(_functionals_components scimath)
set(_images_components images)
set(_measures_components measures)
set(_quanta_components casa)
set(_tables_components derivedmscal meas ms tables)
set(_components python3)
foreach(_module ${PYTHON_CASACORE_MODULES})
  if(NOT _module IN_LIST _all_modules)
    message(FATAL_ERROR "Unknown module '${_module}' in "
                        "PYTHON_CASACORE_MODULES; use: ${_all_modules}")
  endif()
  list(APPEND _components ${_${_module}_components})
endforeach()
list(REMOVE_DUPLICATES _components)
find_package(Casacore 3.9.0 REQUIRED COMPONENTS ${_components})
find_package(Boost REQUIRED COMPONENTS python)

# If environment variable CASACORE_DATA is set, assume it points to a directory
# containing the cascacore data files, and install its contents.
if(DEFINED ENV{CASACORE_DATA})
  foreach(_dir ephemerides geodetic)
    if(NOT IS_DIRECTORY $ENV{CASACORE_DATA}/${_dir})
      message(
        SEND_ERROR
          "Directory $ENV{CASACORE_DATA}/${_dir} does not exist. "
          "Does environment variable CASACORE_DATA point to a valid data directory?"
      )
    endif()
  endforeach()
  install(
    DIRECTORY $ENV{CASACORE_DATA}
    DESTINATION casacore
    COMPONENT data)
else()
  message(
    WARNING
      "Environment variable CASACORE_DATA is not defined. "
      "Casacore data files will not be included in the python-casacore package."
  )
endif()

add_subdirectory(src)
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
