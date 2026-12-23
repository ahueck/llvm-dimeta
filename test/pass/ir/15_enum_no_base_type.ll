; RUN: %apply-verifier %s 2>&1 | %filecheck %s
; CHECK-NOT: Assertion
; CHECK: Yaml Verifier Global: 1

; A complete enum whose DICompositeType has no baseType must not crash:
; the enumerators are present and there is no underlying type.

source_filename = "enum_no_base.ll"
target datalayout = "e-m:e-i64:64-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@e = global i32 0, align 4, !dbg !10

!llvm.dbg.cu = !{!0}
!llvm.module.flags = !{!20, !21}

!0 = distinct !DICompileUnit(language: DW_LANG_C89, file: !1, emissionKind: FullDebug)
!1 = !DIFile(filename: "enum_no_base.ll", directory: "")
!10 = !DIGlobalVariableExpression(var: !11, expr: !DIExpression())
!11 = !DIGlobalVariable(name: "e", scope: !0, file: !1, line: 1, type: !12)
!12 = !DICompositeType(tag: DW_TAG_enumeration_type, name: "NoBase", file: !1, line: 1, size: 32, elements: !13)
!13 = !{!14, !15}
!14 = !DIEnumerator(name: "A", value: 0)
!15 = !DIEnumerator(name: "B", value: 42)
!20 = !{i32 7, !"Dwarf Version", i32 5}
!21 = !{i32 2, !"Debug Info Version", i32 3}

; CHECK:     Name:            NoBase
; CHECK-NEXT:     Type:            enum
; CHECK-NEXT:     Extent:          4
; CHECK-NEXT:     Enum:
; CHECK-NEXT:       Enumerators:
; CHECK-NEXT:         - { Name: A, Value: 0 }
; CHECK-NEXT:         - { Name: B, Value: 42 }
; CHECK-NEXT: ...
