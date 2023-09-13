import build.pybind11test as pb
import numpy
import gc

# testing this
# https://github.com/pybind/pybind11/issues/2271

g = pb.Group()
g.print_indices()

print("\naaaa")
g.indices[0] = -1
g.print_indices()

print("\nbbbb")
g.indices = (11, 12, 13, 14, 15)
g.print_indices()

print("\ncccc")
ref_indices = g.indices
ref_indices[0] = 1
g.print_indices()

print("\ndddd")
g.indices = (21, 22, 23, 24, 25)
print(ref_indices)

print('\nafter gc.collect: ')
del g
gc.collect()
for i in range(3):
    print(f'Access #{i}: ', ref_indices)

del ref_indices
gc.collect()

print("\neeee")
gs = pb.Groups()
gs.g2.indices[0] = 9
ref = gs.g2.indices
print(ref)
gs.g2 = pb.Group2()
print(ref)
del gs
gc.collect()
print(ref)

# test for memory leaks (if memory is freed at all)
# allocating a total of 1e4 * 1e7 * sizeof(int) = 4e11 bytes = 400 GiB
# def alloc_large():
#     g = pb.Group2()
#     g.indices = numpy.zeros(int(1e7))

# for i in range(int(1e4)):
#     print(i)
#     alloc_large()