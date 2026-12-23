// RUN: %c-to-llvm %s | %apply-verifier 2>&1 | %filecheck --check-prefix=VERIFY %s
// RUN: %c-to-llvm %s | %apply-verifier | %filecheck %s

// VERIFY: Yaml Verifier: 1
// VERIFY: Yaml Verifier: 1
// VERIFY: Yaml Verifier: 1

enum Color { RED, GREEN = 5, BLUE };

enum Fwd;

struct WithEnum {
  enum Color color;
  int number;
};

void foo_forward(void) {
  enum Fwd* p = 0;
  (void)p;
}

void foo_struct(void) {
  struct WithEnum s = {GREEN, 42};
  (void)s;
}

void foo_array(void) {
  enum Color arr[3] = {RED};
  (void)arr;
}

// clang-format off
// CHECK:     Name:            Fwd
// CHECK-NEXT:     Type:            enum
// CHECK-NEXT:     Extent:          0
// CHECK-NEXT:   Qualifiers:      [ ptr ]
// CHECK-NEXT:   ForwardDecl:     true
// CHECK:     Name:            WithEnum
// CHECK-NEXT:     Type:            struct
// CHECK-NEXT:     Extent:          8
// CHECK-NEXT:     Sizes:           [ 4, 4 ]
// CHECK-NEXT:     Offsets:         [ 0, 4 ]
// CHECK-NEXT:     Members:
// CHECK-NEXT:       - Name:            color
// CHECK-NEXT:         Builtin:         false
// CHECK-NEXT:         Type:
// CHECK-NEXT:           Compound:
// CHECK-NEXT:             Name:            Color
// CHECK-NEXT:             Type:            enum
// CHECK-NEXT:             Extent:          4
// CHECK-NEXT:             Enum:
// CHECK-NEXT:               Underlying:      { Name: unsigned int, Extent: 4, Encoding: unsigned_int }
// CHECK-NEXT:               Enumerators:
// CHECK-NEXT:                 - { Name: RED, Value: 0 }
// CHECK-NEXT:                 - { Name: GREEN, Value: 5 }
// CHECK-NEXT:                 - { Name: BLUE, Value: 6 }
// CHECK-NEXT:       - Name:            number
// CHECK-NEXT:         Builtin:         true
// CHECK-NEXT:         Type:
// CHECK-NEXT:           Fundamental:     { Name: int, Extent: 4, Encoding: signed_int }
// CHECK:     Name:            Color
// CHECK-NEXT:     Type:            enum
// CHECK-NEXT:     Extent:          4
// CHECK-NEXT:     Enum:
// CHECK-NEXT:       Underlying:      { Name: unsigned int, Extent: 4, Encoding: unsigned_int }
// CHECK-NEXT:       Enumerators:
// CHECK-NEXT:         - { Name: RED, Value: 0 }
// CHECK-NEXT:         - { Name: GREEN, Value: 5 }
// CHECK-NEXT:         - { Name: BLUE, Value: 6 }
// CHECK-NEXT:   Array:           [ 3 ]
// CHECK-NEXT:   Qualifiers:      [ array ]
// clang-format on
