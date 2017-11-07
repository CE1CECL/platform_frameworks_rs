target datalayout = "e-m:e-i8:8:32-i16:16:32-i64:64-i128:128-n32:64-S128"
target triple = "aarch64-none-linux-gnueabi"

declare <3 x i32> @_Z12__rsov_clampDv3_iii(<3 x i32> %_value, i32 %low, i32 %high)
declare <3 x float> @_Z12__rsov_clampDv3_fff(<3 x float> %_value, float %low, float %high)
declare <3 x i32> @_Z19__rsov_convert_int3Dv3_f(<3 x float>)
declare <3 x i8> @_Z21__rsov_convert_uchar3Dv3_f(<3 x float>)
declare <3 x i8> @_Z21__rsov_convert_uchar3Dv3_i(<3 x i32>)
declare <3 x float> @_Z21__rsov_convert_float3Dv3_h(<3 x i8>)
declare <4 x float> @_Z21__rsov_convert_float4Dv4_h(<4 x i8>)
declare float @_Z10__rsov_dotDv3_fS_(<3 x float> %v1, <3 x float> %v2)
declare <4 x i8> @_Z24__rsov_rsPackColorTo8888Dv3_f(<3 x float>)
declare <4 x float> @_Z24__rsov_rsUnpackColor8888Dv4_h(<4 x i8>)

define <3 x i32> @_Z5clampDv3_iii(<4 x i32> %value, i32 %low, i32 %high) {
  %_value = shufflevector <4 x i32> %value, <4 x i32> undef, <3 x i32> <i32 0, i32 1, i32 2>
  %1 = tail call <3 x i32> @_Z12__rsov_clampDv3_iii(<3 x i32> %_value, i32 %low, i32 %high)
  ret <3 x i32> %1
}

define <3 x float> @_Z5clampDv3_fff(<4 x i32> %value, float %low, float %high) {
  %1 = bitcast <4 x i32> %value to <4 x float>
  %2 = shufflevector <4 x float> %1, <4 x float> undef, <3 x i32> <i32 0, i32 1, i32 2>
  %3 = tail call <3 x float> @_Z12__rsov_clampDv3_fff(<3 x float> %2, float %low, float %high)
  ret <3 x float> %3
}

%struct.rs_allocation.0 = type { i64*, i64*, i64*, i64* }

%struct.__rsov_allocation = type { i32 }

declare i32 @_Z21rsovAllocationGetDimX17__rsov_allocation(%struct.__rsov_allocation*)

define <3 x i32> @_Z12convert_int3Dv3_f(<4 x i32> %value) {
  %1 = bitcast <4 x i32> %value to <4 x float>
  %2 = shufflevector <4 x float> %1, <4 x float> undef, <3 x i32> <i32 0, i32 1, i32 2>
  %3 = tail call <3 x i32> @_Z19__rsov_convert_int3Dv3_f(<3 x float> %2)
  ret <3 x i32> %3
}

define <3 x i8> @_Z14convert_uchar3Dv3_f(<4 x i32> %value) {
  %1 = bitcast <4 x i32> %value to <4 x float>
  %2 = shufflevector <4 x float> %1, <4 x float> undef, <3 x i32> <i32 0, i32 1, i32 2>
  %3 = tail call <3 x i8> @_Z21__rsov_convert_uchar3Dv3_f(<3 x float> %2)
  ret <3 x i8> %3
}

define <3 x i8> @_Z14convert_uchar3Dv3_i(<4 x i32>) {
  %2 = shufflevector <4 x i32> %0, <4 x i32> undef, <3 x i32> <i32 0, i32 1, i32 2>
  %3 = tail call <3 x i8> @_Z21__rsov_convert_uchar3Dv3_i(<3 x i32> %2)
  ret <3 x i8> %3
}

define <3 x float> @_Z14convert_float3Dv3_h(i32 %value) {
  %1 = bitcast i32 %value to <4 x i8>
  %2 = shufflevector <4 x i8> %1, <4 x i8> undef, <3 x i32> <i32 0, i32 1, i32 2>
  %3 = tail call <3 x float> @_Z21__rsov_convert_float3Dv3_h(<3 x i8> %2)
  ret <3 x float> %3
}

define <4 x float> @_Z14convert_float4Dv4_h(i32 %value) {
  %1 = bitcast i32 %value to <4 x i8>
  %2 = tail call <4 x float> @_Z21__rsov_convert_float4Dv4_h(<4 x i8> %1)
  ret <4 x float> %2
}

define float @_Z3dotDv3_fS_(<4 x i32> %v1, <4 x i32> %v2) {
  %1 = bitcast <4 x i32> %v1 to <4 x float>
  %2 = bitcast <4 x i32> %v2 to <4 x float>
  %3 = shufflevector <4 x float> %1, <4 x float> undef, <3 x i32> <i32 0, i32 1, i32 2>
  %4 = shufflevector <4 x float> %2, <4 x float> undef, <3 x i32> <i32 0, i32 1, i32 2>
  %5 = tail call float @_Z10__rsov_dotDv3_fS_(<3 x float> %3, <3 x float> %4)
  ret float %5
}

define <4 x float> @rsUnpackColor8888(i32 %value) {
  %1 = bitcast i32 %value to <4 x i8>
  %2 = tail call <4 x float> @_Z24__rsov_rsUnpackColor8888Dv4_h(<4 x i8> %1)
  ret <4 x float> %2
}

define <4 x i8> @_Z17rsPackColorTo8888Dv3_f(<4 x i32> %value) {
  %1 = bitcast <4 x i32> %value to <4 x float>
  %2 = shufflevector <4 x float> %1, <4 x float> undef, <3 x i32> <i32 0, i32 1, i32 2>
  %3 = tail call <4 x i8> @_Z24__rsov_rsPackColorTo8888Dv3_f(<3 x float> %2)
  ret <4 x i8> %3
}
