# pybind11test

testing python bindings for c++ code

## steps:
install pybind11 (only required to create a new repo)
```
git submodule add -b stable https://github.com/pybind/pybind11.git  extern/pybind11
git submodule update --init
```

test pybind11 installation (you may skip this step)
```
cmake -S extern/pybind11 -S extern/pybind11/build
cmake --build extern/pybind11/build --config Release --target check
```

build project
```
cmake -B build -S .
cmake --build build
```

move/copy built python module (build/???/pybind11test.???.pyd) to current directory
```
mv .\build\Release\pybind11test.cp39-win_amd64.pyd .
```

run test.py
```
python test.py
```
