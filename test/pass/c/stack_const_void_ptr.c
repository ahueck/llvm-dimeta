// RUN: %c-to-llvm %s | %apply-verifier 2>&1 | %filecheck %s

#include <stddef.h>

struct S1 {
  const void* t;
  volatile void* v;
  void* p;
  const void** pp;
  int i;
  size_t z;
};

struct S2 {
  const void* arr[2];
  void* parr[2];
  int i;
};

void foo() {
  struct S1 s;
  struct S2 s2;
  const void* local = 0;
  (void)local;
}

// CHECK: Compound:
// CHECK:     Name:            S1
// CHECK:     Extent:          48
// CHECK:     Sizes:           [ 8, 8, 8, 8, 4, 8 ]
// CHECK:     Offsets:         [ 0, 8, 16, 24, 32, 40 ]
// CHECK:       - Name:            t
// CHECK:           Fundamental:     { Name: void, Extent: 8, Encoding: void_ptr }
// CHECK:           Qualifiers:      [ ptr, const ]
// CHECK:       - Name:            v
// CHECK:           Fundamental:     { Name: void, Extent: 8, Encoding: void_ptr }
// CHECK:           Qualifiers:      [ ptr, volatile ]
// CHECK:       - Name:            p
// CHECK:           Fundamental:     { Name: void, Extent: 8, Encoding: void_ptr }
// CHECK:           Qualifiers:      [ ptr ]
// CHECK:       - Name:            pp
// CHECK:           Fundamental:     { Name: void, Extent: 8, Encoding: void_ptr }
// CHECK:           Qualifiers:      [ ptr, ptr, const ]
// CHECK:       - Name:            i
// CHECK:           Fundamental:     { Name: int, Extent: 4, Encoding: signed_int }
// CHECK-NOT:           Qualifiers:
// CHECK:       - Name:            z
// CHECK:           Fundamental:     { Name: {{unsigned long|long unsigned int}}, Extent: 8, Encoding: unsigned_int }
// CHECK:           Typedef:         size_t
// CHECK:     Name:            S2
// CHECK:     Sizes:           [ 16, 16, 4 ]
// CHECK:     Offsets:         [ 0, 16, 32 ]
// CHECK:       - Name:            arr
// CHECK:           Fundamental:     { Name: void, Extent: 8, Encoding: void_ptr }
// CHECK:           Array:           [ 2 ]
// CHECK:           Qualifiers:      [ array, ptr, const ]
// CHECK:       - Name:            parr
// CHECK:           Fundamental:     { Name: void, Extent: 8, Encoding: void_ptr }
// CHECK:           Array:           [ 2 ]
// CHECK:           Qualifiers:      [ array, ptr ]
// CHECK:       - Name:            i
// CHECK:           Fundamental:     { Name: int, Extent: 4, Encoding: signed_int }
// CHECK:           Fundamental:     { Name: void, Extent: 8, Encoding: void_ptr }
// CHECK:           Qualifiers:      [ ptr, const ]
