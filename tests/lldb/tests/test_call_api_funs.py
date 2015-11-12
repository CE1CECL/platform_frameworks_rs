'''Module that contains the test TestCallApiFuns'''

from harness.test_base_remote import TestBaseRemote

class TestCallApiFuns(TestBaseRemote):
    '''Tests calling of some RS API functions. This tests that JITing works.'''

    def __init__(self, device_port, device):
        TestBaseRemote.__init__(self, device_port, device)

    def get_bundle_target(self):
        '''return string with name of bundle executable to run

        Returns:
            A string containing the name of the binary that this test
            can be run with.
        '''
        return "KernelVariables"

    def test_case(self):
        '''Run the lldb commands that are being tested.

        Raises:
            TestFail: One of the lldb commands did not provide the expected
            output.
        '''

        self.try_command('language renderscript status',
                         ['Runtime Library discovered',
                          'Runtime Driver discovered'])

        self.try_command('language renderscript kernel breakpoint set kernel', [])

        self.try_command('process continue',
                         ['resuming',
                          'stopped',
                          'stop reason = breakpoint'])

        # functions
        self.try_command('expr convert_char2(double2_global)',
                         ['(char2)'])

        self.try_command('expr rsPackColorTo8888(float4_global)',
                         ['(uchar4)'])

        self.try_command('expr rsUnpackColor8888(uchar4_global)',
                         ['(float4)'])

        self.try_command('expr rsYuvToRGBA_uchar4(uchar_global, 2, 3)',
                         ['(uchar4)'])

        self.try_command('expr abs(char_global)',
                          ['(uchar)'])

        self.try_command('expr acos(float_global)',
                          ['(float)'])

        self.try_command('expr acos(float2_global)',
                          ['(float2)'])

        self.try_command('expr acosh(float_global)',
                          ['(float)'])

        self.try_command('expr acosh(float3_global)',
                          ['(float3)'])

        self.try_command('expr acospi(float_global)',
                          ['(float)'])

        self.try_command('expr acospi(float4_global)',
                          ['(float4)'])

        self.try_command('expr asin(float_global)',
                          ['(float)'])

        self.try_command('expr asinh(float_global)',
                          ['(float)'])

        self.try_command('expr asinh(float2_global)',
                          ['(float2)'])

        self.try_command('expr asinpi(float_global)',
                          ['(float)'])

        self.try_command('expr asinpi(float3_global)',
                          ['(float3)'])

        self.try_command('expr atan(float_global)',
                          ['(float)'])

        self.try_command('expr atan(float4_global)',
                          ['(float4)'])

        self.try_command('expr atan2(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr atan2pi(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr atan2pi(float2_global, float2_global)',
                          ['(float2)'])

        self.try_command('expr atanh(float_global)',
                          ['(float)'])

        self.try_command('expr atanh(float3_global)',
                          ['(float3)'])

        self.try_command('expr atanpi(float_global)',
                          ['(float)'])

        self.try_command('expr atanpi(float4_global)',
                          ['(float4)'])

        self.try_command('expr cbrt(float_global)',
                          ['(float)'])

        self.try_command('expr ceil(float_global)',
                          ['(float)'])

        self.try_command('expr ceil(float2_global)',
                          ['(float2)'])

        self.try_command('expr clamp(int_global, 4, 5)',
                          ['(int)'])

        self.try_command('expr clamp(int3_global, 4, 5)',
                          ['(int3)'])

        self.try_command('expr clz(short_global)',
                          ['(short)'])

        self.try_command('expr clz(short4_global)',
                          ['(short4)'])

        self.try_command('expr copysign(float_global, 6.6)',
                          ['(float)'])

        self.try_command('expr cos(float_global)',
                          ['(float)'])

        self.try_command('expr cos(float2_global)',
                          ['(float2)'])

        self.try_command('expr cosh(float_global)',
                          ['(float)'])

        self.try_command('expr cosh(float3_global)',
                          ['(float3)'])

        self.try_command('expr cospi(float_global)',
                          ['(float)'])

        self.try_command('expr cospi(float4_global)',
                          ['(float4)'])

        #self.try_command('expr degrees(float_global)',
        #                  ['(float)'])

        #self.try_command('expr degrees(float2_global)',
        #                  ['(float2)'])

        self.try_command('expr erf(float_global)',
                          ['(float)'])

        self.try_command('expr erf(float2_global)',
                          ['(float2)'])

        self.try_command('expr erfc(float_global)',
                          ['(float)'])

        self.try_command('expr erfc(float3_global)',
                          ['(float3)'])

        self.try_command('expr exp(float_global)',
                          ['(float)'])

        self.try_command('expr exp(float3_global)',
                          ['(float3)'])

        self.try_command('expr exp10(float_global)',
                          ['(float)'])

        self.try_command('expr exp10(float4_global)',
                          ['(float4)'])

        self.try_command('expr exp2(float_global)',
                          ['(float)'])

        self.try_command('expr expm1(float_global)',
                          ['(float)'])

        self.try_command('expr expm1(float2_global)',
                          ['(float2)'])

        self.try_command('expr fabs(float_global)',
                          ['(float)'])

        self.try_command('expr fabs(float3_global)',
                          ['(float3)'])

        self.try_command('expr fdim(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr fdim(float4_global, float4_global)',
                          ['(float4)'])

        self.try_command('expr floor(float_global)',
                          ['(float)'])

        self.try_command('expr floor(float2_global)',
                          ['(float2)'])

        self.try_command('expr fma(float_global, float_global, float_global)',
                          ['(float)'])

        self.try_command('expr fma(float3_global, float3_global, float3_global)',
                          ['(float3)'])

        self.try_command('expr fmax(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr fmax(float4_global, float4_global)',
                          ['(float4)'])

        self.try_command('expr fmin(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr fmod(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr fmod(float2_global, float2_global)',
                          ['(float2)'])

        self.try_command('expr fract(float_global, &float_global)',
                          ['(float)'])

        #self.try_command('expr fract(float3_global, &float3_global)',
         #                 ['(float3)'])

        self.try_command('expr frexp(float_global, &int_global)',
                          ['(float)'])

        self.try_command('expr frexp(float4_global, &int4_global)',
                          ['(float4)'])

        self.try_command('expr half_recip(float_global)',
                         ['(float)'])

        self.try_command('expr half_rsqrt(float_global)',
                          ['(float)'])

        self.try_command('expr half_rsqrt(float2_global)',
                          ['(float2)'])

        self.try_command('expr half_sqrt(float_global)',
                          ['(float)'])

        self.try_command('expr half_sqrt(float3_global)',
                          ['(float3)'])

        self.try_command('expr hypot(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr hypot(float4_global, float4_global)',
                          ['(float4)'])

        self.try_command('expr ilogb(float_global)',
                          ['(int)'])

        self.try_command('expr ldexp(float_global, int_global)',
                          ['(float)'])

        self.try_command('expr ldexp(float2_global, int2_global)',
                          ['(float2)'])

        self.try_command('expr lgamma(float_global)',
                          ['(float)'])

        self.try_command('expr lgamma(float3_global)',
                          ['(float3)'])

        self.try_command('expr log(float_global)',
                          ['(float)'])

        self.try_command('expr log(float4_global)',
                          ['(float4)'])

        self.try_command('expr log10(float_global)',
                          ['(float)'])

        self.try_command('expr log1p(float_global)',
                          ['(float)'])

        self.try_command('expr log1p(float2_global)',
                          ['(float2)'])

        self.try_command('expr log2(float_global)',
                          ['(float)'])

        self.try_command('expr log2(float3_global)',
                          ['(float3)'])

        self.try_command('expr logb(float_global)',
                          ['(float)'])

        self.try_command('expr logb(float4_global)',
                          ['(float4)'])

        self.try_command('expr mad(float_global, float_global, float_global)',
                          ['(float)'])

        self.try_command('expr max(long_global, long_global)',
                          [''],
                          ['\((long )?long\)'])

        self.try_command('expr max(long2_global, long2_global)',
                          ['(long2)'])

        self.try_command('expr min(uchar_global, uchar_global)',
                          ['(uchar)'])

        self.try_command('expr min(uchar3_global, uchar3_global)',
                          ['(uchar3)'])

        self.try_command('expr mix(float_global, float_global, float_global)',
                          ['(float)'])

        self.try_command('expr mix(float4_global, float4_global, float4_global)',
                          ['(float4)'])

        self.try_command('expr modf(float_global, &float_global)',
                         ['(float)'])

        self.try_command('expr nan(uint_global)',
                         ['NaN'])

        self.try_command('expr native_acos(float_global)',
                          ['(float)'])

        self.try_command('expr native_acos(float2_global)',
                          ['(float2)'])

        self.try_command('expr native_acosh(float_global)',
                          ['(float)'])

        self.try_command('expr native_acosh(float3_global)',
                          ['(float3)'])

        self.try_command('expr native_acospi(float_global)',
                          ['(float)'])

        self.try_command('expr native_acospi(float4_global)',
                          ['(float4)'])

        self.try_command('expr native_asin(float_global)',
                          ['(float)'])

        self.try_command('expr native_sinh(float_global)',
                          ['(float)'])

        self.try_command('expr native_sinh(float2_global)',
                          ['(float2)'])

        self.try_command('expr native_asinpi(float_global)',
                          ['(float)'])

        self.try_command('expr native_asinpi(float3_global)',
                          ['(float3)'])

        self.try_command('expr native_atan(float_global)',
                          ['(float)'])

        self.try_command('expr native_atan(float4_global)',
                          ['(float4)'])

        self.try_command('expr native_atan2(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr native_atan2pi(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr native_atan2pi(float2_global, float2_global)',
                          ['(float2)'])

        self.try_command('expr native_atanh(float_global)',
                          ['(float)'])

        self.try_command('expr native_atanh(float3_global)',
                          ['(float3)'])

        self.try_command('expr native_atanpi(float_global)',
                          ['(float)'])

        self.try_command('expr native_atanpi(float4_global)',
                          ['(float4)'])

        self.try_command('expr native_cbrt(float_global)',
                          ['(float)'])

        self.try_command('expr native_cbrt(float4_global)',
                          ['(float4)'])

        self.try_command('expr native_cos(float_global)',
                          ['(float)'])

        self.try_command('expr native_cosh(float_global)',
                          ['(float)'])

        self.try_command('expr native_cosh(float2_global)',
                          ['(float2)'])

        self.try_command('expr native_cospi(float_global)',
                          ['(float)'])

        self.try_command('expr native_cospi(float3_global)',
                          ['(float3)'])

        self.try_command('expr native_divide(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr native_divide(float4_global, float4_global)',
                          ['(float4)'])

        self.try_command('expr native_exp(float_global)',
                          ['(float)'])

        self.try_command('expr native_exp10(float_global)',
                          ['(float)'])

        self.try_command('expr native_exp10(float2_global)',
                          ['(float2)'])

        self.try_command('expr native_expm1(float_global)',
                          ['(float)'])

        self.try_command('expr native_expm1(float3_global)',
                          ['(float3)'])

        self.try_command('expr native_hypot(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr native_hypot(float4_global, float4_global)',
                          ['(float4)'])

        self.try_command('expr native_log(float_global)',
                          ['(float)'])

        self.try_command('expr native_log10(float_global)',
                          ['(float)'])

        self.try_command('expr native_log10(float2_global)',
                          ['(float2)'])

        self.try_command('expr native_log1p(float_global)',
                          ['(float)'])

        self.try_command('expr native_log1p(float3_global)',
                          ['(float3)'])

        self.try_command('expr native_log2(float_global)',
                          ['(float)'])

        self.try_command('expr native_log2(float4_global)',
                          ['(float4)'])

        self.try_command('expr native_powr(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr native_recip(float_global)',
                          ['(float)'])

        self.try_command('expr native_recip(float2_global)',
                          ['(float2)'])

        self.try_command('expr native_rootn(float_global, int_global)',
                          ['(float)'])

        self.try_command('expr native_rootn(float3_global, int3_global)',
                          ['(float3)'])

        self.try_command('expr native_rsqrt(float_global)',
                          ['(float)'])

        self.try_command('expr native_rsqrt(float4_global)',
                          ['(float4)'])

        self.try_command('expr native_sin(float_global)',
                          ['(float)'])

        self.try_command('expr native_sincos(float_global, &float_global)',
                          ['(float)'])

        self.try_command('expr native_sincos(float2_global, &float2_global)',
                          ['(float2)'])

        self.try_command('expr native_sinh(float_global)',
                          ['(float)'])

        self.try_command('expr native_sinh(float3_global)',
                          ['(float3)'])

        self.try_command('expr native_sinpi(float_global)',
                          ['(float)'])

        self.try_command('expr native_sinpi(float4_global)',
                          ['(float4)'])

        self.try_command('expr native_sqrt(float_global)',
                          ['(float)'])

        self.try_command('expr native_tan(float_global)',
                          ['(float)'])

        self.try_command('expr native_tan(float2_global)',
                          ['(float2)'])

        self.try_command('expr native_tanh(float_global)',
                          ['(float)'])

        self.try_command('expr native_tanh(float3_global)',
                          ['(float3)'])

        self.try_command('expr native_tanpi(float_global)',
                          ['(float)'])

        self.try_command('expr native_tanpi(float4_global)',
                          ['(float4)'])

        self.try_command('expr nextafter(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr pown(float_global, int_global)',
                          ['(float)'])

        self.try_command('expr pown(float2_global, int2_global)',
                          ['(float2)'])

        self.try_command('expr powr(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr powr(float3_global, float3_global)',
                          ['(float3)'])

        self.try_command('expr radians(float_global)',
                          ['(float)'])

        self.try_command('expr remainder(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr remainder(float2_global, float2_global)',
                          ['(float2)'])

        self.try_command('expr remquo(float_global, float_global, &int_global)',
                          ['(float)'])

        #self.try_command('expr remquo(float3_global, float3_global, &int3_global)',
         #                 ['(float3)'])

        self.try_command('expr rint(float_global)',
                          ['(float)'])

        self.try_command('expr rint(float4_global)',
                          ['(float4)'])

        self.try_command('expr rootn(float_global, int_global)',
                         ['(float)'])

        self.try_command('expr round(float_global)',
                          ['(float)'])

        self.try_command('expr round(float2_global)',
                          ['(float2)'])

        self.try_command('expr rsClamp(ushort_global, ushort_global, ushort_global)',
                         ['(ushort)'])

        self.try_command('expr rsFrac(float_global)',
                         ['(float)'])

        self.try_command('expr rsRand(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr rsRand(int_global, int_global)',
                          ['(int)'])

        self.try_command('expr rsqrt(float_global)',
                          ['(float)'])

        self.try_command('expr rsqrt(float2_global)',
                          ['(float2)'])

        self.try_command('expr sign(float_global)',
                          ['(float)'])

        self.try_command('expr sign(float3_global)',
                          ['(float3)'])

        self.try_command('expr sin(float_global)',
                          ['(float)'])

        self.try_command('expr sin(float4_global)',
                          ['(float4)'])

        self.try_command('expr sincos(float_global, &float_global)',
                          ['(float)'])

        self.try_command('expr sinh(float_global)',
                          ['(float)'])

        self.try_command('expr sinh(float2_global)',
                          ['(float2)'])

        self.try_command('expr sinpi(float_global)',
                          ['(float)'])

        self.try_command('expr sinpi(float3_global)',
                          ['(float3)'])

        self.try_command('expr sqrt(float_global)',
                          ['(float)'])

        self.try_command('expr sqrt(float4_global)',
                          ['(float4)'])

        self.try_command('expr step(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr step(float_global, float3_global)',
                          ['(float3)'])

        self.try_command('expr tan(float_global)',
                          ['(float)'])

        self.try_command('expr tan(float2_global)',
                          ['(float2)'])

        self.try_command('expr tanh(float_global)',
                          ['(float)'])

        self.try_command('expr tanh(float3_global)',
                          ['(float3)'])

        self.try_command('expr tanpi(float_global)',
                          ['(float)'])

        self.try_command('expr tanpi(float4_global)',
                          ['(float4)'])

        self.try_command('expr tgamma(float_global)',
                          ['(float)'])

        self.try_command('expr trunc(float_global)',
                          ['(float)'])

        self.try_command('expr trunc(float2_global)',
                          ['(float2)'])

        self.try_command('expr cross(float3_global, float3_global)',
                          ['(float3)'])

        self.try_command('expr distance(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr distance(float4_global, float4_global)',
                          ['(float)'])

        self.try_command('expr dot(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr fast_distance(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr fast_distance(float2_global, float2_global)',
                          ['(float)'])

        self.try_command('expr fast_length(float_global)',
                          ['(float)'])

        self.try_command('expr fast_length(float3_global)',
                          ['(float)'])

        self.try_command('expr fast_normalize(float_global)',
                          ['(float)'])

        self.try_command('expr fast_normalize(float4_global)',
                          ['(float4)'])

        self.try_command('expr length(float_global)',
                          ['(float)'])

        self.try_command('expr length(float2_global)',
                          ['(float)'])

        self.try_command('expr native_distance(float_global, float_global)',
                          ['(float)'])

        self.try_command('expr native_distance(float3_global, float3_global)',
                          ['(float)'])

        self.try_command('expr native_length(float_global)',
                          ['(float)'])

        self.try_command('expr native_length(float4_global)',
                          ['(float)'])

        self.try_command('expr native_normalize(float_global)',
                          ['(float)'])

        self.try_command('expr normalize(float_global)',
                          ['(float)'])

        self.try_command('expr normalize(float2_global)',
                          ['(float2)'])

        self.try_command('expr int_global = 1234',
                         ['1234'],
                         ['\(int(32_t)?\)'])
        self.try_command('expr uint_global = 2345',
                         ['2345',
                          'uint'])

        # AtomicAdd(1234, 2)
        self.try_command('expr rsAtomicAdd(&int_global, 2)',
                         ['1234'],
                         ['\(int(32_t)?\)'])

        self.try_command('expr int_global',
                         ['(int)',
                          '1236'])

        # AtomicAnd(2345, 333)
        self.try_command('expr rsAtomicAnd(&uint_global, 333)',
                         ['2345'],
                         ['\(int(32_t)?\)'])

        self.try_command('expr uint_global',
                         ['(uint)',
                          '265'])

        # AtomicCas(1236, 1236, 2345)
        self.try_command('expr rsAtomicCas(&int_global, 1236, 2345)',
                         ['1236'],
                         ['\(int(32_t)?\)'])

        self.try_command('expr int_global',
                         ['(int)',
                          '2345'])

        # AtomicDec(265)
        self.try_command('expr rsAtomicDec(&uint_global)',
                         ['265'],
                         ['\(int(32_t)?\)'])

        self.try_command('expr uint_global',
                         ['(uint)',
                          '264'])

        # AtomicInc(2345)
        self.try_command('expr rsAtomicInc(&int_global)',
                         ['2345'],
                         ['\(int(32_t)?\)'])

        self.try_command('expr int_global',
                         ['(int)',
                          '2346'])

        # AtomicMax(264, 3456)
        self.try_command('expr rsAtomicMax(&uint_global, 3456)',
                         ['264'],
                         ['\(uint(32_t)?\)'])


        self.try_command('expr uint_global',
                         ['(uint)',
                          '3456'])

        # AtomicMin(2346, 3)
        self.try_command('expr rsAtomicMin(&int_global, 3)',
                         ['2346'],
                         ['\(int(32_t)?\)'])

        self.try_command('expr int_global',
                         ['(int)',
                          '3'])

        # AtomicOr(3, 456)
        self.try_command('expr rsAtomicOr(&int_global, 456)',
                         ['3'],
                         ['\(int(32_t)?\)'])

        self.try_command('expr int_global',
                         ['(int)',
                          '459'])

        # AtomicSub(3456, 7)
        self.try_command('expr rsAtomicSub(&uint_global, 7)',
                         ['3456'],
                         ['\(int(32_t)?\)'])

        self.try_command('expr uint_global',
                         ['(uint)',
                          '3449'])

        # AtomicXor(459, 89)
        self.try_command('expr rsAtomicXor(&int_global, 89)',
                         ['459'],
                         ['\(int(32_t)?\)'])

        self.try_command('expr int_global',
                         ['(int)',
                          '402'])

        #self.try_command('expr rsGetDt()',
        #                 ['(float)'],
        #                 ['[0-9]*'])

        #self.try_command('expr rsUptimeMillis()',
        #                 ['(long)'],
        #                 ['[0-9]*'])

        #self.try_command('expr rsUptimeNanos()',
        #                 ['(long)'],
        #                 ['[0-9]*'])

        # Matrix builtins
        self.try_command('expr rsExtractFrustumPlanes(&matrix4x4_global, &float4_global, &float4_global, &float4_global, &float4_global, &float4_global, &float4_global)',
                         [])

        self.try_command('expr rsIsSphereInFrustum(&float4_global, &float4_global, &float4_global, &float4_global, &float4_global, &float4_global, &float4_global)',
                         ['(bool)'])

        self.try_command('expr rsMatrixGet(&matrix2x2_global, 0, 1)',
                         ['(float)'])

        #self.try_command('expr rsMatrixInverse(&matrix4x4_global)',
        #                 ['(bool)'])

        #self.try_command('expr rsMatrixInverseTranspose(&matrix4x4_global)',
        #                 ['(bool)'])

        #self.try_command('expr rsMatrixLoad(&matrix3x3_global, &matrix3x3_global)',
        #                 [])

        #self.try_command('expr rsMatrixLoadFrustum(&matrix4x4_global, 1, 2.5, -3, 4.5, 5, -6.5)',
        #                 [])

        #self.try_command('expr rsMatrixLoadIdentity(&matrix2x2_global)',
        #                 [])

        #self.try_command('expr rsMatrixLoadMultiply(&matrix3x3_global, &matrix3x3_global, &matrix3x3_global)',
        #                 [])

        #self.try_command('expr rsMatrixLoadOrtho(&matrix4x4_global, 7.5, -8, -9, 0.5)',
        #                 [])

        #self.try_command('expr rsMatrixLoadPerspective(&matrix4x4_global, -1, -2.5, 3.5, 4)',
        #                 [])

        #self.try_command('expr rsMatrixLoadRotate(&matrix4x4_global, 5, 6.5, -7, -8.5)',
        #                 [])

        #self.try_command('expr rsMatrixLoadScale(&matrix4x4_global, -9, 0, 1.5)',
        #                 [])

        #self.try_command('expr rsMatrixLoadTranslate(&matrix4x4_global, 2, -3.5, 4)',
        #                 [])

        self.try_command('expr rsMatrixMultiply(&matrix2x2_global, float2_global)',
                         ['(float2)'])

        #self.try_command('expr rsMatrixRotate(&matrix4x4_global, 5.5, 6.5, -7, -8)',
        #                 ['(float2)'])

        #self.try_command('expr rsMatrixScale(&matrix4x4_global, 9, -0.5, 1)',
        #                 ['(float2)'])

        self.try_command('expr rsMatrixSet(&matrix3x3_global, 2, 2, 2.5)',
                         [])

        #self.try_command('expr rsMatrixTranslate(&matrix4x4_global, 3.5, 4.5, 5.5)',
        #                 [])

        #self.try_command('expr rsMatrixTranspose(&matrix2x2_global)',
        #                 [])

        # Quaternion builtins
        self.try_command('expr rsQuaternionAdd(&quaternion_global, &quaternion_global)',
                         [])

        self.try_command('expr rsQuaternionConjugate(&quaternion_global)',
                         [])

        self.try_command('expr rsQuaternionDot(&quaternion_global, &quaternion_global)',
                         ['(float)'])

        self.try_command('expr rsQuaternionGetMatrixUnit(&matrix4x4_global, &quaternion_global)',
                         [])

        self.try_command('expr rsQuaternionGetMatrixUnit(&matrix4x4_global, &quaternion_global)',
                         [])

        self.try_command('expr rsQuaternionLoadRotate(&quaternion_global, 1, -2.5, 3, -4.5)',
                         [])

        self.try_command('expr rsQuaternionLoadRotateUnit(&quaternion_global, 5.5, -6, 7.5, -8)',
                         [])

        self.try_command('expr rsQuaternionMultiply(&quaternion_global, 9.5)',
                         [])

        self.try_command('expr rsQuaternionNormalize(&quaternion_global)',
                         [])

        self.try_command('expr rsQuaternionSet(&quaternion_global, 0, -1, 2.5, -3.5)',
                         [])

        self.try_command('expr rsQuaternionSlerp(&quaternion_global, &quaternion_global, &quaternion_global, -4)',
                         [])

        # Allocation builtins
        #self.try_command('expr rsAllocationCopy1DRange(allocation_1D_global2, 2, 0, 2, allocation_1D_global, 1, 0)',
        #                 [])

        #self.try_command('expr rsAllocationCopy2DRange(allocation_2D_global2, 8, 9, 0, cubemap_face_global, 1, 2, allocation_2D_global, 3, 4, 0, cubemap_face_global)',
        #                 [])

        self.try_command('expr rsAllocationVLoadX_int2(allocation_1D_global, 2)',
                         ['(int2)'])

        self.try_command('expr rsAllocationVStoreX_int2(allocation_2D_global, (int2){7, 8}, 11, 22)',
                         [])

        self.try_command('expr rsGetElementAt(allocation_1D_global, 3)',
                         ['(const void *)'])

        self.try_command('expr rsGetElementAt_int(allocation_2D_global, 44, 55)',
                         [])

        self.try_command('expr rsGetElementAtYuv_uchar_U(allocation_YUV_2D_global, 2, 0)',
                         ['(uchar)'])

        self.try_command('expr rsGetElementAtYuv_uchar_V(allocation_YUV_2D_global, 1, 3)',
                         ['(uchar)'])

        self.try_command('expr rsGetElementAtYuv_uchar_Y(allocation_YUV_2D_global, 0, 2)',
                         ['(uchar)'])

        self.try_command('expr rsSample(allocation_2D_global, sampler_global, (float2){2.5f, -1.0f})',
                         ['(float4)'])

        self.try_command('expr rsSetElementAt(allocation_1D_global, &int_global, 1)',
                         [])

        self.try_command('expr rsSetElementAt_int(allocation_1D_global, 55, 3)',
                         [])
