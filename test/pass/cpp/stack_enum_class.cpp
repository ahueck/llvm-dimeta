// RUN: %cpp-to-llvm %s | %apply-verifier 2>&1 | %filecheck %s

enum class Color : char { red, green, blue };

Color foo() {
  Color color = Color::blue;
  return color;
}

// clang-format off
// CHECK:     Identifier:      _ZTS5Color
// CHECK-NEXT:     Type:            enum_class
// CHECK-NEXT:     Extent:          1
// CHECK-NEXT:     Enum:
// CHECK-NEXT:       Underlying:      { Name: char, Extent: 1, Encoding: signed_char }
// CHECK-NEXT:       Enumerators:
// CHECK-NEXT:         - { Name: red, Value: 0 }
// CHECK-NEXT:         - { Name: green, Value: 1 }
// CHECK-NEXT:         - { Name: blue, Value: 2 }
