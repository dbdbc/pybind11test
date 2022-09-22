import pybind11test as pb

s = pb.Scene()

d = pb.ComponentDetector("detector", 1024, 2048)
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
print()

l.refractive_index = 1.3
print("s.getComponent(1).refractive_index")
print(s.getComponent(1).refractive_index)
print()

