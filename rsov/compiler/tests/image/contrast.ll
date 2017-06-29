; RUN: rs2spirv_lit_driver.sh %s | FileCheck %s

target datalayout = "e-p:32:32-i64:64-v128:64:128-n32-S64"
target triple = "armv7-none-linux-gnueabi"

; CHECK: [[GLSL_EXT_INS:%.*]] = OpExtInstImport "GLSL.std.450"
; CHECK: OpEntryPoint GLCompute [[WrapperId:%[a-zA-Z_0-9]*]] "entry_contrast"

; CHECK-NOT: OpFunctionCall %v3float %_Z14convert_float3Dv3_h
; CHECK-NOT: OpFunctionCall %v3float %_Z5clampDv3_fff
; CHECK-NOT: OpFunctionCall %v3uchar %_Z14convert_uchar3Dv3_f

; CHECK: OpConvertUToF %v3float
; CHECK: OpExtInst %v3float [[GLSL_EXT_INS]] FClamp
; CHECK: OpConvertFToU %v3uchar

; ModuleID = 'contrast.bc'
source_filename = "contrast.bc"
target datalayout = "e-m:e-i8:8:32-i16:16:32-i64:64-i128:128-n32:64-S128"
target triple = "aarch64-none-linux-gnueabi"

@brightM = internal unnamed_addr global float 0.000000e+00, align 4
@brightC = internal unnamed_addr global float 0.000000e+00, align 4

; Function Attrs: nounwind
define void @setBright(float %v) unnamed_addr #0 {
entry:
  %div = fdiv float %v, 1.000000e+02
  %call = tail call float @_Z3powff(float 2.000000e+00, float %div) #1
  store float %call, float* @brightM, align 4, !tbaa !9
  %mul = fmul float %call, 1.270000e+02
  %sub = fsub float 1.270000e+02, %mul
  store float %sub, float* @brightC, align 4, !tbaa !9
  ret void
}

; Function Attrs: nounwind readnone
declare float @_Z3powff(float, float) unnamed_addr #1

; Function Attrs: nounwind readonly
define <4 x i8> @contrast(i32 %in.coerce) unnamed_addr #2 {
entry:
  %call = tail call <3 x float> @_Z14convert_float3Dv3_h(i32 %in.coerce) #1
  %0 = load float, float* @brightM, align 4, !tbaa !9
  %splat.splatinsert = insertelement <3 x float> undef, float %0, i32 0
  %splat.splat = shufflevector <3 x float> %splat.splatinsert, <3 x float> undef, <3 x i32> zeroinitializer
  %mul = fmul <3 x float> %call, %splat.splat
  %1 = load float, float* @brightC, align 4, !tbaa !9
  %splat.splatinsert2 = insertelement <3 x float> undef, float %1, i32 0
  %splat.splat3 = shufflevector <3 x float> %splat.splatinsert2, <3 x float> undef, <3 x i32> zeroinitializer
  %add = fadd <3 x float> %mul, %splat.splat3
  %extractVec8 = shufflevector <3 x float> %add, <3 x float> undef, <4 x i32> <i32 0, i32 1, i32 2, i32 undef>
  %2 = bitcast <4 x float> %extractVec8 to <4 x i32>
  %call10 = tail call <3 x float> @_Z5clampDv3_fff(<4 x i32> %2, float 0.000000e+00, float 2.550000e+02) #1
  %extractVec12 = shufflevector <3 x float> %call10, <3 x float> undef, <4 x i32> <i32 0, i32 1, i32 2, i32 undef>
  %3 = bitcast <4 x float> %extractVec12 to <4 x i32>
  %call14 = tail call <3 x i8> @_Z14convert_uchar3Dv3_f(<4 x i32> %3) #1
  %4 = shufflevector <3 x i8> %call14, <3 x i8> undef, <4 x i32> <i32 0, i32 1, i32 2, i32 undef>
  %5 = insertelement <4 x i8> %4, i8 -1, i64 3
  ret <4 x i8> %5
}

; Function Attrs: nounwind readnone
declare <3 x float> @_Z14convert_float3Dv3_h(i32) unnamed_addr #1

; Function Attrs: nounwind readnone
declare <3 x i8> @_Z14convert_uchar3Dv3_f(<4 x i32>) unnamed_addr #1

; Function Attrs: nounwind readnone
declare <3 x float> @_Z5clampDv3_fff(<4 x i32>, float, float) unnamed_addr #1

; Function Attrs: noinline nounwind
define void @.helper_setBright({ float }* nocapture) unnamed_addr #3 {
entry:
  %1 = getelementptr inbounds { float }, { float }* %0, i64 0, i32 0
  %2 = load float, float* %1, align 4
  tail call void @setBright(float %2)
  ret void
}

attributes #0 = { nounwind }
attributes #1 = { nounwind readnone }
attributes #2 = { nounwind readonly }
attributes #3 = { noinline nounwind }

!llvm.ident = !{!0}
!\23pragma = !{!1, !2, !3}
!\23rs_export_func = !{!4}
!\23rs_export_foreach_name = !{!5, !6}
!\23rs_export_foreach = !{!7, !8}

!0 = !{!"Android clang version 3.8.275480  (based on LLVM 3.8.275480)"}
!1 = !{!"version", !"1"}
!2 = !{!"java_package_name", !"com.android.rs.imagejb"}
!3 = !{!"rs_fp_relaxed", !""}
!4 = !{!".helper_setBright"}
!5 = !{!"root"}
!6 = !{!"contrast"}
!7 = !{!"0"}
!8 = !{!"35"}
!9 = !{!10, !10, i64 0}
!10 = !{!"float", !11, i64 0}
!11 = !{!"omnipotent char", !12, i64 0}
!12 = !{!"Simple C/C++ TBAA"}
