#include "test.h"

#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include <vector>
#include <string>

namespace py = pybind11;

struct double3
{
    double x, y, z;
};

struct Group {
    int indices[5] = {1, 2, 3, 4, 5};
};

struct Group2 {
    std::vector<int> indices = {1, 2, 3, 4, 5};
};

struct Groups {
    Group g;
    Group2 g2;
};

py::array_t<int> vec2py(std::vector<int>& v, py::handle base)
{
    // return py::array_t<int>(v.size(), v.data(), py::cast(v));
    return py::array_t<int>(v.size(), v.data(), base);

}

py::array_t<int> get_indices2(Group2& g)
{
    return vec2py(g.indices, py::cast(g));
}

py::array_t<int> get_indices(Group& g) { 
    return py::array_t<int>{5, g.indices, py::cast(g)}; 
}

void set_indices(Group& g, py::array_t<int> inds) {
    py::buffer_info info = inds.request();
    if (info.ndim != 1)
        throw std::runtime_error("Incompatible buffer dimension");
    if (info.shape[0] != 5)
        throw std::runtime_error("Incompatible shape: expected (5,)");
    int* ptr = reinterpret_cast<int*>(info.ptr);
    for (std::size_t i = 0; i < 5; i++)
    {
        g.indices[i] = ptr[i];
    }
}

std::vector<int> py2vec(py::array_t<int> inds)
{
    py::buffer_info info = inds.request();
    if (info.ndim != 1)
        throw std::runtime_error("Incompatible buffer dimension");
    int* ptr = reinterpret_cast<int*>(info.ptr);
    std::vector<int> vec;
    vec.reserve(info.shape[0]);
    for (std::size_t i = 0; i < info.shape[0]; i++)
    {
        vec.push_back(ptr[i]);
    }
    return vec;
}

void set_indices2(Group2& g, py::array_t<int> inds)
{
    // deleting old vector this can lead to problems if it is still used in python
    g.indices = py2vec(inds);
}

py::array_t<double> double3_vec_to_py_copy(const std::vector<double3>& v)
{
    auto arr = py::array_t<double>(std::array<size_t, 2>({v.size(), 3}), std::array<size_t, 2>({24, 8}));
    py::buffer_info buf = arr.request();
    double *ptr = static_cast<double *>(buf.ptr);
    for (std::size_t i = 0; i < v.size(); i++)
    {
        ptr[3 * i + 0] = v[i].x;
        ptr[3 * i + 1] = v[i].y;
        ptr[3 * i + 2] = v[i].z;
    }
    return arr;
}

PYBIND11_MODULE(pybind11test, m) {
    m.doc() = "pybind11 example plugin"; // optional module docstring

    m.def("optional_arg", [](std::shared_ptr<Component> p){
        if (p == nullptr) {
            std::cout << "None" << std::endl;
        } else {
            std::cout << "Some" << std::endl;
        }
    }, py::arg("a") = nullptr);

    m.def("d3np", [](){
        auto vec = std::vector<double3>({
            double3 {1., 2., 3.},
            double3 {11., 12., 13.}
        });
        return double3_vec_to_py_copy(vec);
    });

    py::class_<std::vector<int>>(m, "stdvectorint");

    m.def("add", &add, "A function that adds two numbers", py::arg("i") = 0, py::arg("j") = 0);

    py::class_<Group2>(m, "Group2", "doc of the Group2 struct")
        .def(py::init<>())
        .def_property("indices", &get_indices2, &set_indices2)
        .def("print_indices",
            [](const Group2& g) {
                py::print("The indices is now: ");
                for (auto i : g.indices) py::print(i);
            },
            "print the content of indices");
    
    py::class_<Group>(m, "Group", "doc of the Group struct")
        .def(py::init<>())
        .def_property("indices", &get_indices, &set_indices)
        .def("print_indices",
            [](const Group& g) {
                py::print("The indices is now: ");
                for (auto i : g.indices) py::print(i);
            },
            "print the content of indices");
    
    py::class_<Groups>(m, "Groups")
        .def(py::init<>())
        .def_readwrite("g", &Groups::g)
        .def_readwrite("g2", &Groups::g2);

    m.def("get_np_array", [](double a, double b) -> py::array_t<double> {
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