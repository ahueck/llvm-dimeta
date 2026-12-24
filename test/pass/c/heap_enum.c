// RUN: %c-to-llvm %s | %apply-verifier 2>&1 | %filecheck --check-prefix=VERIFY %s
// RUN: %c-to-llvm %s | %apply-verifier | %filecheck %s

// VERIFY: @malloc{{.*}}Yaml Verifier: 1

#include <stdlib.h>

enum Color { RED, GREEN, BLUE };

enum Color* foo(void) {
  return (enum Color*)malloc(sizeof(enum Color));
}

// clang-format off
// CHECK:     Name:            Color
// CHECK-NEXT:     Type:            enum
// CHECK-NEXT:     Extent:          4
// CHECK-NEXT:     Enum:
// CHECK-NEXT:       Underlying:      { Name: unsigned int, Extent: 4, Encoding: unsigned_int }
// CHECK-NEXT:       Enumerators:
// CHECK-NEXT:         - { Name: RED, Value: 0 }
// CHECK-NEXT:         - { Name: GREEN, Value: 1 }
// CHECK-NEXT:         - { Name: BLUE, Value: 2 }
// CHECK-NEXT:   Qualifiers:      [ ptr ]
// clang-format on
