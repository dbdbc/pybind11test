#include "test.h"

#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

namespace py = pybind11;

PYBIND11_MODULE(pybind11test, m) {
    m.doc() = "pybind11 example plugin"; // optional module docstring

    m.def("add", &add, "A function that adds two numbers", py::arg("i") = 0, py::arg("j") = 0);

    m.def("get_np_array", [](double a, double b) -> py::array_t<double, 2> {
        auto np_arr =  py::array_t<double>(2);
        py::buffer_info buf = np_arr.request();
        double *ptr = static_cast<double *>(buf.ptr);
        ptr[0] = a;
        ptr[1] = b;
        return np_arr;
    }, py::arg("a"), py::arg("b"));

    py::class_<Component, std::shared_ptr<Component>> component(m, "Component");
    component.def(py::init<const std::string&>())
        .def("setName", &Component::setName)
        .def("getName", &Component::getName)
        .def("__repr__",
            [](const Component& c)
            {
                return "<pybind11test.Component named '" + c.getName() + "'>";
            });
    
    py::class_<ComponentDetector, std::shared_ptr<ComponentDetector>>(m, "ComponentDetector", component)
        .def(py::init<const std::string&, std::size_t, std::size_t>())
        .def_readwrite("width", &ComponentDetector::width)
        .def_readwrite("height", &ComponentDetector::height)
        .def("setPixel", &ComponentDetector::setPixel)
        .def("getImage", &ComponentDetector::getImage)
        .def("setImage", &ComponentDetector::setImage)
        .def("__repr__",
            [](const ComponentDetector& c)
            {
                return "<pybind11test.ComponentDetector named '" + c.getName() + "'>";
            });
    
    py::class_<ComponentLens, std::shared_ptr<ComponentLens>>(m, "ComponentLens", component)
        .def(py::init<const std::string&, double>())
        .def_readwrite("refractive_index", &ComponentLens::refractive_index)
        .def("__repr__",
            [](const ComponentDetector& c)
            {
                return "<pybind11test.ComponentLens named '" + c.getName() + "'>";
            });
    
    py::class_<Scene>(m, "Scene")
        .def(py::init<>())
        .def("addComponent", &Scene::addComponent)
        .def("getComponent", &Scene::getComponent)
        .def("componentCount", &Scene::componentCount)
        .def("buildAndRun", &Scene::buildAndRun)
        .def("__repr__", &Scene::to_string);
    
    py::class_<Image<unsigned char>>(m, "Image_unsigned_char", py::buffer_protocol())
        .def_buffer([](Image<unsigned char>& i) -> py::buffer_info {
            return py::buffer_info(
                i.data.data(),
                sizeof(unsigned char),
                py::format_descriptor<unsigned char>::format(),
                2,
                { i.getWidth(), i.getHeight() },
                { sizeof(unsigned char) * i.getHeight(), sizeof(unsigned char) }
            );
        })
        .def(py::init([](py::buffer b) {
            py::buffer_info info = b.request();

            if (info.format != py::format_descriptor<unsigned char>::format())
                throw std::runtime_error("Incompatible format: expected a uint8 array");
            
            if (info.ndim != 2)
                throw std::runtime_error("Incompatible buffer dimension");
            
            auto img = Image<unsigned char> (info.shape[0], info.shape[1]);
            auto bptr = reinterpret_cast<unsigned char*>(info.ptr);
            img.data = std::vector<unsigned char>(bptr, bptr + info.size);
            return img;
        }));
}