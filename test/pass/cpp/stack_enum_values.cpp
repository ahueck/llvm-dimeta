// RUN: %cpp-to-llvm %s | %apply-verifier 2>&1 | %filecheck --check-prefix=VERIFY %s
// RUN: %cpp-to-llvm %s | %apply-verifier | %filecheck %s

// VERIFY: Yaml Verifier: 1
// VERIFY: Yaml Verifier: 1
// VERIFY: Yaml Verifier: 1
// VERIFY: Yaml Verifier: 1
// VERIFY: Yaml Verifier: 1

#include <cstdint>

enum class Empty {};

enum class Opaque : short;

enum SignedValues { Negative = -5, Zero = 0 };

enum class Small : std::uint8_t { Max = 255 };

enum class Big : unsigned long { Biggest = 18446744073709551615UL };

Empty foo_empty() {
  Empty e{};
  return e;
}

Opaque* foo_opaque() {
  Opaque* p = nullptr;
  return p;
}

SignedValues foo_negative() {
  SignedValues s = Negative;
  return s;
}

Small foo_small() {
  Small s = Small::Max;
  return s;
}

Big foo_big() {
  Big b = Big::Biggest;
  return b;
}

// clang-format off
// CHECK:     Name:            Empty
// CHECK-NEXT:     Identifier:      _ZTS5Empty
// CHECK-NEXT:     Type:            enum_class
// CHECK-NEXT:     Extent:          4
// CHECK-NEXT:     Enum:
// CHECK-NEXT:       Underlying:      { Name: int, Extent: 4, Encoding: signed_int }
// CHECK-NEXT: ...
// CHECK:     Name:            Opaque
// CHECK-NEXT:     Identifier:      _ZTS6Opaque
// CHECK-NEXT:     Type:            {{(enum|enum_class)}}
// CHECK-NEXT:     Extent:          2
// CHECK-NEXT:   Qualifiers:      [ ptr ]
// CHECK-NEXT:   ForwardDecl:     true
// CHECK:     Name:            SignedValues
// CHECK-NEXT:     Identifier:      _ZTS12SignedValues
// CHECK-NEXT:     Type:            enum
// CHECK-NEXT:     Extent:          4
// CHECK-NEXT:     Enum:
// CHECK-NEXT:       Underlying:      { Name: int, Extent: 4, Encoding: signed_int }
// CHECK-NEXT:       Enumerators:
// CHECK-NEXT:         - { Name: Negative, Value: -5 }
// CHECK-NEXT:         - { Name: Zero, Value: 0 }
// CHECK:     Name:            Small
// CHECK-NEXT:     Identifier:      _ZTS5Small
// CHECK-NEXT:     Type:            enum_class
// CHECK-NEXT:     Extent:          1
// CHECK-NEXT:     Enum:
// CHECK-NEXT:       Underlying:      { Name: unsigned char, Extent: 1, Encoding: unsigned_char }
// CHECK-NEXT:       Enumerators:
// CHECK-NEXT:         - { Name: Max, Value: 255 }
// CHECK:     Name:            Big
// CHECK-NEXT:     Identifier:      _ZTS3Big
// CHECK-NEXT:     Type:            enum_class
// CHECK-NEXT:     Extent:          8
// CHECK-NEXT:     Enum:
// CHECK-NEXT:       Underlying:      { Name: {{(unsigned long|long unsigned int)}}, Extent: 8, Encoding: unsigned_int }
// CHECK-NEXT:       Enumerators:
// CHECK-NEXT:         - { Name: Biggest, Value: -1 }
// clang-format on
