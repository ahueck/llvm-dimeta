// RUN: %c-to-llvm %s | %apply-verifier -yaml 2>&1 | %filecheck %s

// CHECK: Yaml Verifier: 1

enum Color { RED, GREEN, BLUE };

enum Color foo() {
  enum Color color = GREEN;
  return color;
}

// CHECK: SourceLoc:
// CHECK-NEXT:   File:            {{.*}}stack_enum_basic.c{{'?}}
// CHECK-NEXT:   Function:        foo
// CHECK-NEXT:   Line:            8
// CHECK-NEXT: Builtin:         false
// CHECK-NEXT: Type:
// CHECK-NEXT:   Compound:
// CHECK-NEXT:     Name:            Color
// CHECK-NEXT:     Type:            enum
// CHECK-NEXT:     Extent:          4
// CHECK-NEXT:     Enum:
// CHECK-NEXT:       Underlying:      { Name: unsigned int, Extent: 4, Encoding: unsigned_int }
// CHECK-NEXT:       Enumerators:
// CHECK-NEXT:         - { Name: RED, Value: 0 }
// CHECK-NEXT:         - { Name: GREEN, Value: 1 }
// CHECK-NEXT:         - { Name: BLUE, Value: 2 }
