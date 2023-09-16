import build.pybind11test as pb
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

# arr does infact create a copy although it should not
print(d.getImage())
arr[2, 3] = 99  # does not replace c++ values
d.setPixel(2, 1, 100)
print(numpy.array(d.getImage(), copy=False))
print(arr)

print("\n\nsetImage test")
x = numpy.ones((5, 6), dtype=numpy.uint8)
img = pb.Image_unsigned_char(x)
d.setImage(img)
print(numpy.array(d.getImage()))

pb.optional_arg(d)
pb.optional_arg(None)
