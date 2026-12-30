#ifndef PYTHON_CASACORE_SCALAR_CONVERTERS_H
#define PYTHON_CASACORE_SCALAR_CONVERTERS_H

#include <boost/python.hpp>

#include <sys/types.h>

#include <cstdint>
#include <new>
#include <type_traits>

namespace casacore { namespace python {

  // Convert everything that can be converted to From also to To.
  template<typename To, typename From>
  struct scalar_from_python_via
  {
    static void* convertible(PyObject* obj)
    {
      return boost::python::extract<From>(obj).check() ? obj : nullptr;
    }

    static void construct(
      PyObject* obj,
      boost::python::converter::rvalue_from_python_stage1_data* data)
    {
      using boost::python::converter::rvalue_from_python_storage;
      const From value = boost::python::extract<From>(obj)();
      void* storage =
        reinterpret_cast<rvalue_from_python_storage<To>*>(data)->storage.bytes;
      new (storage) To(value);
      data->convertible = storage;
    }
  };

  // Register the conversion of numpy integer scalars to ssize_t, which is
  // also the element type of IPosition.
  // Casacore registers it for int64_t. That is the same type on Linux, but not
  // on macOS, where int64_t is a long long and ssize_t a long.
  inline void register_convert_ssize_scalar()
  {
    if constexpr (!std::is_same_v<::ssize_t, std::int64_t>) {
      using converter = scalar_from_python_via<::ssize_t, std::int64_t>;
      boost::python::converter::registry::push_back(
        &converter::convertible, &converter::construct,
        boost::python::type_id<::ssize_t>());
    }
  }

}}

#endif
