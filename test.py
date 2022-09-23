import pybind11test as pb
import numpy

s = pb.Scene()

d = pb.ComponentDetector("detector", 5, 6)
l = pb.ComponentLens("lens", 1.5)

s.addComponent(d)
s.addComponent(l)

print("s.getComponent(0).getName()")
print(s.getComponent(0).getName())
print()

print("s.getComponent(1).refractive_index")
print(s.getComponent(1).refractive_index)
print()

s.buildAndRun()
d.setPixel(2, 4, 255)
print()

l.refractive_index = 1.3
print("s.getComponent(1).refractive_index")
print(s.getComponent(1).refractive_index)
print()

arr = numpy.array(d.getImage(), copy=False)
print(arr)
print(arr[2, 4])
print(arr.dtype)
print(arr.shape)

print(d.getImage())
