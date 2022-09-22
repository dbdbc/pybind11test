#include "test.h"

#include <pybind11/pybind11.h>

namespace py = pybind11;

PYBIND11_MODULE(pybind11test, m) {
    m.doc() = "pybind11 example plugin"; // optional module docstring

    m.def("add", &add, "A function that adds two numbers", py::arg("i") = 0, py::arg("j") = 0);
}