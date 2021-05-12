/*
 * Copyright (C) 2011-2014 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/*
 * This file is auto-generated. DO NOT MODIFY!
 * The source Renderscript file: ./KernelVariables/src/rs/simple.rscript
 */

package com.android.rs.kernelvariables;

import android.os.Build;
import android.os.Process;
import java.lang.reflect.Field;
import android.renderscript.*;
import com.android.rs.kernelvariables.simpleBitCode;

/**
 * @hide
 */
public class ScriptC_simple extends ScriptC {
    private static final String __rs_resource_name = "simple";
    // Constructor
    public  ScriptC_simple(RenderScript rs) {
        super(rs,
              __rs_resource_name,
              simpleBitCode.getBitCode32(),
              simpleBitCode.getBitCode64());
        mExportVar_char_global = 12;
        __I8 = Element.I8(rs);
        mExportVar_uchar_global = -22;
        __U8 = Element.U8(rs);
        mExportVar_short_global = -321;
        __I16 = Element.I16(rs);
        mExportVar_ushort_global = 432;
        __U16 = Element.U16(rs);
        mExportVar_int_global = 1234;
        __I32 = Element.I32(rs);
        mExportVar_uint_global = 2345;
        __U32 = Element.U32(rs);
        mExportVar_float_global = 4.5f;
        __F32 = Element.F32(rs);
        mExportVar_long_global = -77777L;
        __I64 = Element.I64(rs);
        mExportVar_ulong_global = 8888L;
        __U64 = Element.U64(rs);
        mExportVar_double_global = -456.5;
        __F64 = Element.F64(rs);
        mExportVar_char2_global = new Byte2();
        mExportVar_char2_global.x = 11;
        mExportVar_char2_global.y = -22;
        __I8_2 = Element.I8_2(rs);
        mExportVar_uchar2_global = new Short2();
        mExportVar_uchar2_global.x = 33;
        mExportVar_uchar2_global.y = 44;
        __U8_2 = Element.U8_2(rs);
        mExportVar_short2_global = new Short2();
        mExportVar_short2_global.x = -555;
        mExportVar_short2_global.y = 666;
        __I16_2 = Element.I16_2(rs);
        mExportVar_ushort2_global = new Int2();
        mExportVar_ushort2_global.x = 777;
        mExportVar_ushort2_global.y = 888;
        __U16_2 = Element.U16_2(rs);
        mExportVar_int2_global = new Int2();
        mExportVar_int2_global.x = 999;
        mExportVar_int2_global.y = -1111;
        __I32_2 = Element.I32_2(rs);
        mExportVar_uint2_global = new Long2();
        mExportVar_uint2_global.x = 2222;
        mExportVar_uint2_global.y = 3333;
        __U32_2 = Element.U32_2(rs);
        mExportVar_float2_global = new Float2();
        mExportVar_float2_global.x = 4.5f;
        mExportVar_float2_global.y = -5.f;
        __F32_2 = Element.F32_2(rs);
        mExportVar_long2_global = new Long2();
        mExportVar_long2_global.x = -4444L;
        mExportVar_long2_global.y = 5555L;
        __I64_2 = Element.I64_2(rs);
        mExportVar_ulong2_global = new Long2();
        mExportVar_ulong2_global.x = 6666L;
        mExportVar_ulong2_global.y = 7777L;
        __U64_2 = Element.U64_2(rs);
        mExportVar_double2_global = new Double2();
        mExportVar_double2_global.x = 88.5;
        mExportVar_double2_global.y = -99;
        __F64_2 = Element.F64_2(rs);
        mExportVar_char3_global = new Byte3();
        mExportVar_char3_global.x = 11;
        mExportVar_char3_global.y = -22;
        mExportVar_char3_global.z = -33;
        __I8_3 = Element.I8_3(rs);
        mExportVar_uchar3_global = new Short3();
        mExportVar_uchar3_global.x = 33;
        mExportVar_uchar3_global.y = 44;
        mExportVar_uchar3_global.z = 55;
        __U8_3 = Element.U8_3(rs);
        mExportVar_short3_global = new Short3();
        mExportVar_short3_global.x = -555;
        mExportVar_short3_global.y = 666;
        mExportVar_short3_global.z = 777;
        __I16_3 = Element.I16_3(rs);
        mExportVar_ushort3_global = new Int3();
        mExportVar_ushort3_global.x = 777;
        mExportVar_ushort3_global.y = 888;
        mExportVar_ushort3_global.z = 999;
        __U16_3 = Element.U16_3(rs);
        mExportVar_int3_global = new Int3();
        mExportVar_int3_global.x = 999;
        mExportVar_int3_global.y = -1111;
        mExportVar_int3_global.z = 2222;
        __I32_3 = Element.I32_3(rs);
        mExportVar_uint3_global = new Long3();
        mExportVar_uint3_global.x = 2222;
        mExportVar_uint3_global.y = 3333;
        mExportVar_uint3_global.z = 4444;
        __U32_3 = Element.U32_3(rs);
        mExportVar_float3_global = new Float3();
        mExportVar_float3_global.x = 4.5f;
        mExportVar_float3_global.y = -5.f;
        mExportVar_float3_global.z = -6.5f;
        __F32_3 = Element.F32_3(rs);
        mExportVar_long3_global = new Long3();
        mExportVar_long3_global.x = -4444L;
        mExportVar_long3_global.y = 5555L;
        mExportVar_long3_global.z = 6666L;
        __I64_3 = Element.I64_3(rs);
        mExportVar_ulong3_global = new Long3();
        mExportVar_ulong3_global.x = 6666L;
        mExportVar_ulong3_global.y = 7777L;
        mExportVar_ulong3_global.z = 8888L;
        __U64_3 = Element.U64_3(rs);
        mExportVar_double3_global = new Double3();
        mExportVar_double3_global.x = 88.5;
        mExportVar_double3_global.y = -99;
        mExportVar_double3_global.z = 111.5;
        __F64_3 = Element.F64_3(rs);
        mExportVar_char4_global = new Byte4();
        mExportVar_char4_global.x = 55;
        mExportVar_char4_global.y = 11;
        mExportVar_char4_global.z = -22;
        mExportVar_char4_global.w = -33;
        __I8_4 = Element.I8_4(rs);
        mExportVar_uchar4_global = new Short4();
        mExportVar_uchar4_global.x = -34;
        mExportVar_uchar4_global.y = 33;
        mExportVar_uchar4_global.z = 44;
        mExportVar_uchar4_global.w = 55;
        __U8_4 = Element.U8_4(rs);
        mExportVar_short4_global = new Short4();
        mExportVar_short4_global.x = -444;
        mExportVar_short4_global.y = -555;
        mExportVar_short4_global.z = 666;
        mExportVar_short4_global.w = 777;
        __I16_4 = Element.I16_4(rs);
        mExportVar_ushort4_global = new Int4();
        mExportVar_ushort4_global.x = 666;
        mExportVar_ushort4_global.y = 777;
        mExportVar_ushort4_global.z = 888;
        mExportVar_ushort4_global.w = 999;
        __U16_4 = Element.U16_4(rs);
        mExportVar_int4_global = new Int4();
        mExportVar_int4_global.x = 888;
        mExportVar_int4_global.y = 999;
        mExportVar_int4_global.z = -1111;
        mExportVar_int4_global.w = 2222;
        __I32_4 = Element.I32_4(rs);
        mExportVar_uint4_global = new Long4();
        mExportVar_uint4_global.x = 1111;
        mExportVar_uint4_global.y = 2222;
        mExportVar_uint4_global.z = 3333;
        mExportVar_uint4_global.w = 4444;
        __U32_4 = Element.U32_4(rs);
        mExportVar_float4_global = new Float4();
        mExportVar_float4_global.x = 3.f;
        mExportVar_float4_global.y = 4.5f;
        mExportVar_float4_global.z = -5.f;
        mExportVar_float4_global.w = -6.5f;
        __F32_4 = Element.F32_4(rs);
        mExportVar_long4_global = new Long4();
        mExportVar_long4_global.x = -3333L;
        mExportVar_long4_global.y = -4444L;
        mExportVar_long4_global.z = 5555L;
        mExportVar_long4_global.w = 6666L;
        __I64_4 = Element.I64_4(rs);
        mExportVar_ulong4_global = new Long4();
        mExportVar_ulong4_global.x = 5555L;
        mExportVar_ulong4_global.y = 6666L;
        mExportVar_ulong4_global.z = 7777L;
        mExportVar_ulong4_global.w = 8888L;
        __U64_4 = Element.U64_4(rs);
        mExportVar_double4_global = new Double4();
        mExportVar_double4_global.x = -77;
        mExportVar_double4_global.y = 88.5;
        mExportVar_double4_global.z = -99;
        mExportVar_double4_global.w = 111.5;
        __F64_4 = Element.F64_4(rs);
        __ALLOCATION = Element.ALLOCATION(rs);
        __SAMPLER = Element.SAMPLER(rs);
    }

    private Element __ALLOCATION;
    private Element __F32;
    private Element __F32_2;
    private Element __F32_3;
    private Element __F32_4;
    private Element __F64;
    private Element __F64_2;
    private Element __F64_3;
    private Element __F64_4;
    private Element __I16;
    private Element __I16_2;
    private Element __I16_3;
    private Element __I16_4;
    private Element __I32;
    private Element __I32_2;
    private Element __I32_3;
    private Element __I32_4;
    private Element __I64;
    private Element __I64_2;
    private Element __I64_3;
    private Element __I64_4;
    private Element __I8;
    private Element __I8_2;
    private Element __I8_3;
    private Element __I8_4;
    private Element __SAMPLER;
    private Element __U16;
    private Element __U16_2;
    private Element __U16_3;
    private Element __U16_4;
    private Element __U32;
    private Element __U32_2;
    private Element __U32_3;
    private Element __U32_4;
    private Element __U64;
    private Element __U64_2;
    private Element __U64_3;
    private Element __U64_4;
    private Element __U8;
    private Element __U8_2;
    private Element __U8_3;
    private Element __U8_4;
    private FieldPacker __rs_fp_ALLOCATION;
    private FieldPacker __rs_fp_F32;
    private FieldPacker __rs_fp_F32_2;
    private FieldPacker __rs_fp_F32_3;
    private FieldPacker __rs_fp_F32_4;
    private FieldPacker __rs_fp_F64;
    private FieldPacker __rs_fp_F64_2;
    private FieldPacker __rs_fp_F64_3;
    private FieldPacker __rs_fp_F64_4;
    private FieldPacker __rs_fp_I16;
    private FieldPacker __rs_fp_I16_2;
    private FieldPacker __rs_fp_I16_3;
    private FieldPacker __rs_fp_I16_4;
    private FieldPacker __rs_fp_I32;
    private FieldPacker __rs_fp_I32_2;
    private FieldPacker __rs_fp_I32_3;
    private FieldPacker __rs_fp_I32_4;
    private FieldPacker __rs_fp_I64;
    private FieldPacker __rs_fp_I64_2;
    private FieldPacker __rs_fp_I64_3;
    private FieldPacker __rs_fp_I64_4;
    private FieldPacker __rs_fp_I8;
    private FieldPacker __rs_fp_I8_2;
    private FieldPacker __rs_fp_I8_3;
    private FieldPacker __rs_fp_I8_4;
    private FieldPacker __rs_fp_SAMPLER;
    private FieldPacker __rs_fp_U16;
    private FieldPacker __rs_fp_U16_2;
    private FieldPacker __rs_fp_U16_3;
    private FieldPacker __rs_fp_U16_4;
    private FieldPacker __rs_fp_U32;
    private FieldPacker __rs_fp_U32_2;
    private FieldPacker __rs_fp_U32_3;
    private FieldPacker __rs_fp_U32_4;
    private FieldPacker __rs_fp_U64;
    private FieldPacker __rs_fp_U64_2;
    private FieldPacker __rs_fp_U64_3;
    private FieldPacker __rs_fp_U64_4;
    private FieldPacker __rs_fp_U8;
    private FieldPacker __rs_fp_U8_2;
    private FieldPacker __rs_fp_U8_3;
    private FieldPacker __rs_fp_U8_4;
    private final static int mExportVarIdx_char_global = 0;
    private byte mExportVar_char_global;
    public synchronized void set_char_global(byte v) {
        if (__rs_fp_I8!= null) {
            __rs_fp_I8.reset();
        } else {
            __rs_fp_I8 = new FieldPacker(1);
        }
        __rs_fp_I8.addI8(v);
        setVar(mExportVarIdx_char_global, __rs_fp_I8);
        mExportVar_char_global = v;
    }

    public byte get_char_global() {
        return mExportVar_char_global;
    }

    public Script.FieldID getFieldID_char_global() {
        return createFieldID(mExportVarIdx_char_global, null);
    }

    private final static int mExportVarIdx_uchar_global = 1;
    private short mExportVar_uchar_global;
    public synchronized void set_uchar_global(short v) {
        if (__rs_fp_U8!= null) {
            __rs_fp_U8.reset();
        } else {
            __rs_fp_U8 = new FieldPacker(1);
        }
        __rs_fp_U8.addU8(v);
        setVar(mExportVarIdx_uchar_global, __rs_fp_U8);
        mExportVar_uchar_global = v;
    }

    public short get_uchar_global() {
        return mExportVar_uchar_global;
    }

    public Script.FieldID getFieldID_uchar_global() {
        return createFieldID(mExportVarIdx_uchar_global, null);
    }

    private final static int mExportVarIdx_short_global = 2;
    private short mExportVar_short_global;
    public synchronized void set_short_global(short v) {
        if (__rs_fp_I16!= null) {
            __rs_fp_I16.reset();
        } else {
            __rs_fp_I16 = new FieldPacker(2);
        }
        __rs_fp_I16.addI16(v);
        setVar(mExportVarIdx_short_global, __rs_fp_I16);
        mExportVar_short_global = v;
    }

    public short get_short_global() {
        return mExportVar_short_global;
    }

    public Script.FieldID getFieldID_short_global() {
        return createFieldID(mExportVarIdx_short_global, null);
    }

    private final static int mExportVarIdx_ushort_global = 3;
    private int mExportVar_ushort_global;
    public synchronized void set_ushort_global(int v) {
        if (__rs_fp_U16!= null) {
            __rs_fp_U16.reset();
        } else {
            __rs_fp_U16 = new FieldPacker(2);
        }
        __rs_fp_U16.addU16(v);
        setVar(mExportVarIdx_ushort_global, __rs_fp_U16);
        mExportVar_ushort_global = v;
    }

    public int get_ushort_global() {
        return mExportVar_ushort_global;
    }

    public Script.FieldID getFieldID_ushort_global() {
        return createFieldID(mExportVarIdx_ushort_global, null);
    }

    private final static int mExportVarIdx_int_global = 4;
    private int mExportVar_int_global;
    public synchronized void set_int_global(int v) {
        setVar(mExportVarIdx_int_global, v);
        mExportVar_int_global = v;
    }

    public int get_int_global() {
        return mExportVar_int_global;
    }

    public Script.FieldID getFieldID_int_global() {
        return createFieldID(mExportVarIdx_int_global, null);
    }

    private final static int mExportVarIdx_uint_global = 5;
    private long mExportVar_uint_global;
    public synchronized void set_uint_global(long v) {
        if (__rs_fp_U32!= null) {
            __rs_fp_U32.reset();
        } else {
            __rs_fp_U32 = new FieldPacker(4);
        }
        __rs_fp_U32.addU32(v);
        setVar(mExportVarIdx_uint_global, __rs_fp_U32);
        mExportVar_uint_global = v;
    }

    public long get_uint_global() {
        return mExportVar_uint_global;
    }

    public Script.FieldID getFieldID_uint_global() {
        return createFieldID(mExportVarIdx_uint_global, null);
    }

    private final static int mExportVarIdx_float_global = 6;
    private float mExportVar_float_global;
    public synchronized void set_float_global(float v) {
        setVar(mExportVarIdx_float_global, v);
        mExportVar_float_global = v;
    }

    public float get_float_global() {
        return mExportVar_float_global;
    }

    public Script.FieldID getFieldID_float_global() {
        return createFieldID(mExportVarIdx_float_global, null);
    }

    private final static int mExportVarIdx_long_global = 7;
    private long mExportVar_long_global;
    public synchronized void set_long_global(long v) {
        setVar(mExportVarIdx_long_global, v);
        mExportVar_long_global = v;
    }

    public long get_long_global() {
        return mExportVar_long_global;
    }

    public Script.FieldID getFieldID_long_global() {
        return createFieldID(mExportVarIdx_long_global, null);
    }

    private final static int mExportVarIdx_ulong_global = 8;
    private long mExportVar_ulong_global;
    public synchronized void set_ulong_global(long v) {
        if (__rs_fp_U64!= null) {
            __rs_fp_U64.reset();
        } else {
            __rs_fp_U64 = new FieldPacker(8);
        }
        __rs_fp_U64.addU64(v);
        setVar(mExportVarIdx_ulong_global, __rs_fp_U64);
        mExportVar_ulong_global = v;
    }

    public long get_ulong_global() {
        return mExportVar_ulong_global;
    }

    public Script.FieldID getFieldID_ulong_global() {
        return createFieldID(mExportVarIdx_ulong_global, null);
    }

    private final static int mExportVarIdx_double_global = 9;
    private double mExportVar_double_global;
    public synchronized void set_double_global(double v) {
        setVar(mExportVarIdx_double_global, v);
        mExportVar_double_global = v;
    }

    public double get_double_global() {
        return mExportVar_double_global;
    }

    public Script.FieldID getFieldID_double_global() {
        return createFieldID(mExportVarIdx_double_global, null);
    }

    private final static int mExportVarIdx_char2_global = 10;
    private Byte2 mExportVar_char2_global;
    public synchronized void set_char2_global(Byte2 v) {
        mExportVar_char2_global = v;
        FieldPacker fp = new FieldPacker(2);
        fp.addI8(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_char2_global, fp, __I8_2, __dimArr);
    }

    public Byte2 get_char2_global() {
        return mExportVar_char2_global;
    }

    public Script.FieldID getFieldID_char2_global() {
        return createFieldID(mExportVarIdx_char2_global, null);
    }

    private final static int mExportVarIdx_uchar2_global = 11;
    private Short2 mExportVar_uchar2_global;
    public synchronized void set_uchar2_global(Short2 v) {
        mExportVar_uchar2_global = v;
        FieldPacker fp = new FieldPacker(2);
        fp.addU8(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_uchar2_global, fp, __U8_2, __dimArr);
    }

    public Short2 get_uchar2_global() {
        return mExportVar_uchar2_global;
    }

    public Script.FieldID getFieldID_uchar2_global() {
        return createFieldID(mExportVarIdx_uchar2_global, null);
    }

    private final static int mExportVarIdx_short2_global = 12;
    private Short2 mExportVar_short2_global;
    public synchronized void set_short2_global(Short2 v) {
        mExportVar_short2_global = v;
        FieldPacker fp = new FieldPacker(4);
        fp.addI16(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_short2_global, fp, __I16_2, __dimArr);
    }

    public Short2 get_short2_global() {
        return mExportVar_short2_global;
    }

    public Script.FieldID getFieldID_short2_global() {
        return createFieldID(mExportVarIdx_short2_global, null);
    }

    private final static int mExportVarIdx_ushort2_global = 13;
    private Int2 mExportVar_ushort2_global;
    public synchronized void set_ushort2_global(Int2 v) {
        mExportVar_ushort2_global = v;
        FieldPacker fp = new FieldPacker(4);
        fp.addU16(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_ushort2_global, fp, __U16_2, __dimArr);
    }

    public Int2 get_ushort2_global() {
        return mExportVar_ushort2_global;
    }

    public Script.FieldID getFieldID_ushort2_global() {
        return createFieldID(mExportVarIdx_ushort2_global, null);
    }

    private final static int mExportVarIdx_int2_global = 14;
    private Int2 mExportVar_int2_global;
    public synchronized void set_int2_global(Int2 v) {
        mExportVar_int2_global = v;
        FieldPacker fp = new FieldPacker(8);
        fp.addI32(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_int2_global, fp, __I32_2, __dimArr);
    }

    public Int2 get_int2_global() {
        return mExportVar_int2_global;
    }

    public Script.FieldID getFieldID_int2_global() {
        return createFieldID(mExportVarIdx_int2_global, null);
    }

    private final static int mExportVarIdx_uint2_global = 15;
    private Long2 mExportVar_uint2_global;
    public synchronized void set_uint2_global(Long2 v) {
        mExportVar_uint2_global = v;
        FieldPacker fp = new FieldPacker(8);
        fp.addU32(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_uint2_global, fp, __U32_2, __dimArr);
    }

    public Long2 get_uint2_global() {
        return mExportVar_uint2_global;
    }

    public Script.FieldID getFieldID_uint2_global() {
        return createFieldID(mExportVarIdx_uint2_global, null);
    }

    private final static int mExportVarIdx_float2_global = 16;
    private Float2 mExportVar_float2_global;
    public synchronized void set_float2_global(Float2 v) {
        mExportVar_float2_global = v;
        FieldPacker fp = new FieldPacker(8);
        fp.addF32(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_float2_global, fp, __F32_2, __dimArr);
    }

    public Float2 get_float2_global() {
        return mExportVar_float2_global;
    }

    public Script.FieldID getFieldID_float2_global() {
        return createFieldID(mExportVarIdx_float2_global, null);
    }

    private final static int mExportVarIdx_long2_global = 17;
    private Long2 mExportVar_long2_global;
    public synchronized void set_long2_global(Long2 v) {
        mExportVar_long2_global = v;
        FieldPacker fp = new FieldPacker(16);
        fp.addI64(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_long2_global, fp, __I64_2, __dimArr);
    }

    public Long2 get_long2_global() {
        return mExportVar_long2_global;
    }

    public Script.FieldID getFieldID_long2_global() {
        return createFieldID(mExportVarIdx_long2_global, null);
    }

    private final static int mExportVarIdx_ulong2_global = 18;
    private Long2 mExportVar_ulong2_global;
    public synchronized void set_ulong2_global(Long2 v) {
        mExportVar_ulong2_global = v;
        FieldPacker fp = new FieldPacker(16);
        fp.addU64(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_ulong2_global, fp, __U64_2, __dimArr);
    }

    public Long2 get_ulong2_global() {
        return mExportVar_ulong2_global;
    }

    public Script.FieldID getFieldID_ulong2_global() {
        return createFieldID(mExportVarIdx_ulong2_global, null);
    }

    private final static int mExportVarIdx_double2_global = 19;
    private Double2 mExportVar_double2_global;
    public synchronized void set_double2_global(Double2 v) {
        mExportVar_double2_global = v;
        FieldPacker fp = new FieldPacker(16);
        fp.addF64(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_double2_global, fp, __F64_2, __dimArr);
    }

    public Double2 get_double2_global() {
        return mExportVar_double2_global;
    }

    public Script.FieldID getFieldID_double2_global() {
        return createFieldID(mExportVarIdx_double2_global, null);
    }

    private final static int mExportVarIdx_char3_global = 20;
    private Byte3 mExportVar_char3_global;
    public synchronized void set_char3_global(Byte3 v) {
        mExportVar_char3_global = v;
        FieldPacker fp = new FieldPacker(4);
        fp.addI8(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_char3_global, fp, __I8_3, __dimArr);
    }

    public Byte3 get_char3_global() {
        return mExportVar_char3_global;
    }

    public Script.FieldID getFieldID_char3_global() {
        return createFieldID(mExportVarIdx_char3_global, null);
    }

    private final static int mExportVarIdx_uchar3_global = 21;
    private Short3 mExportVar_uchar3_global;
    public synchronized void set_uchar3_global(Short3 v) {
        mExportVar_uchar3_global = v;
        FieldPacker fp = new FieldPacker(4);
        fp.addU8(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_uchar3_global, fp, __U8_3, __dimArr);
    }

    public Short3 get_uchar3_global() {
        return mExportVar_uchar3_global;
    }

    public Script.FieldID getFieldID_uchar3_global() {
        return createFieldID(mExportVarIdx_uchar3_global, null);
    }

    private final static int mExportVarIdx_short3_global = 22;
    private Short3 mExportVar_short3_global;
    public synchronized void set_short3_global(Short3 v) {
        mExportVar_short3_global = v;
        FieldPacker fp = new FieldPacker(8);
        fp.addI16(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_short3_global, fp, __I16_3, __dimArr);
    }

    public Short3 get_short3_global() {
        return mExportVar_short3_global;
    }

    public Script.FieldID getFieldID_short3_global() {
        return createFieldID(mExportVarIdx_short3_global, null);
    }

    private final static int mExportVarIdx_ushort3_global = 23;
    private Int3 mExportVar_ushort3_global;
    public synchronized void set_ushort3_global(Int3 v) {
        mExportVar_ushort3_global = v;
        FieldPacker fp = new FieldPacker(8);
        fp.addU16(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_ushort3_global, fp, __U16_3, __dimArr);
    }

    public Int3 get_ushort3_global() {
        return mExportVar_ushort3_global;
    }

    public Script.FieldID getFieldID_ushort3_global() {
        return createFieldID(mExportVarIdx_ushort3_global, null);
    }

    private final static int mExportVarIdx_int3_global = 24;
    private Int3 mExportVar_int3_global;
    public synchronized void set_int3_global(Int3 v) {
        mExportVar_int3_global = v;
        FieldPacker fp = new FieldPacker(16);
        fp.addI32(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_int3_global, fp, __I32_3, __dimArr);
    }

    public Int3 get_int3_global() {
        return mExportVar_int3_global;
    }

    public Script.FieldID getFieldID_int3_global() {
        return createFieldID(mExportVarIdx_int3_global, null);
    }

    private final static int mExportVarIdx_uint3_global = 25;
    private Long3 mExportVar_uint3_global;
    public synchronized void set_uint3_global(Long3 v) {
        mExportVar_uint3_global = v;
        FieldPacker fp = new FieldPacker(16);
        fp.addU32(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_uint3_global, fp, __U32_3, __dimArr);
    }

    public Long3 get_uint3_global() {
        return mExportVar_uint3_global;
    }

    public Script.FieldID getFieldID_uint3_global() {
        return createFieldID(mExportVarIdx_uint3_global, null);
    }

    private final static int mExportVarIdx_float3_global = 26;
    private Float3 mExportVar_float3_global;
    public synchronized void set_float3_global(Float3 v) {
        mExportVar_float3_global = v;
        FieldPacker fp = new FieldPacker(16);
        fp.addF32(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_float3_global, fp, __F32_3, __dimArr);
    }

    public Float3 get_float3_global() {
        return mExportVar_float3_global;
    }

    public Script.FieldID getFieldID_float3_global() {
        return createFieldID(mExportVarIdx_float3_global, null);
    }

    private final static int mExportVarIdx_long3_global = 27;
    private Long3 mExportVar_long3_global;
    public synchronized void set_long3_global(Long3 v) {
        mExportVar_long3_global = v;
        FieldPacker fp = new FieldPacker(32);
        fp.addI64(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_long3_global, fp, __I64_3, __dimArr);
    }

    public Long3 get_long3_global() {
        return mExportVar_long3_global;
    }

    public Script.FieldID getFieldID_long3_global() {
        return createFieldID(mExportVarIdx_long3_global, null);
    }

    private final static int mExportVarIdx_ulong3_global = 28;
    private Long3 mExportVar_ulong3_global;
    public synchronized void set_ulong3_global(Long3 v) {
        mExportVar_ulong3_global = v;
        FieldPacker fp = new FieldPacker(32);
        fp.addU64(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_ulong3_global, fp, __U64_3, __dimArr);
    }

    public Long3 get_ulong3_global() {
        return mExportVar_ulong3_global;
    }

    public Script.FieldID getFieldID_ulong3_global() {
        return createFieldID(mExportVarIdx_ulong3_global, null);
    }

    private final static int mExportVarIdx_double3_global = 29;
    private Double3 mExportVar_double3_global;
    public synchronized void set_double3_global(Double3 v) {
        mExportVar_double3_global = v;
        FieldPacker fp = new FieldPacker(32);
        fp.addF64(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_double3_global, fp, __F64_3, __dimArr);
    }

    public Double3 get_double3_global() {
        return mExportVar_double3_global;
    }

    public Script.FieldID getFieldID_double3_global() {
        return createFieldID(mExportVarIdx_double3_global, null);
    }

    private final static int mExportVarIdx_char4_global = 30;
    private Byte4 mExportVar_char4_global;
    public synchronized void set_char4_global(Byte4 v) {
        mExportVar_char4_global = v;
        FieldPacker fp = new FieldPacker(4);
        fp.addI8(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_char4_global, fp, __I8_4, __dimArr);
    }

    public Byte4 get_char4_global() {
        return mExportVar_char4_global;
    }

    public Script.FieldID getFieldID_char4_global() {
        return createFieldID(mExportVarIdx_char4_global, null);
    }

    private final static int mExportVarIdx_uchar4_global = 31;
    private Short4 mExportVar_uchar4_global;
    public synchronized void set_uchar4_global(Short4 v) {
        mExportVar_uchar4_global = v;
        FieldPacker fp = new FieldPacker(4);
        fp.addU8(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_uchar4_global, fp, __U8_4, __dimArr);
    }

    public Short4 get_uchar4_global() {
        return mExportVar_uchar4_global;
    }

    public Script.FieldID getFieldID_uchar4_global() {
        return createFieldID(mExportVarIdx_uchar4_global, null);
    }

    private final static int mExportVarIdx_short4_global = 32;
    private Short4 mExportVar_short4_global;
    public synchronized void set_short4_global(Short4 v) {
        mExportVar_short4_global = v;
        FieldPacker fp = new FieldPacker(8);
        fp.addI16(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_short4_global, fp, __I16_4, __dimArr);
    }

    public Short4 get_short4_global() {
        return mExportVar_short4_global;
    }

    public Script.FieldID getFieldID_short4_global() {
        return createFieldID(mExportVarIdx_short4_global, null);
    }

    private final static int mExportVarIdx_ushort4_global = 33;
    private Int4 mExportVar_ushort4_global;
    public synchronized void set_ushort4_global(Int4 v) {
        mExportVar_ushort4_global = v;
        FieldPacker fp = new FieldPacker(8);
        fp.addU16(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_ushort4_global, fp, __U16_4, __dimArr);
    }

    public Int4 get_ushort4_global() {
        return mExportVar_ushort4_global;
    }

    public Script.FieldID getFieldID_ushort4_global() {
        return createFieldID(mExportVarIdx_ushort4_global, null);
    }

    private final static int mExportVarIdx_int4_global = 34;
    private Int4 mExportVar_int4_global;
    public synchronized void set_int4_global(Int4 v) {
        mExportVar_int4_global = v;
        FieldPacker fp = new FieldPacker(16);
        fp.addI32(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_int4_global, fp, __I32_4, __dimArr);
    }

    public Int4 get_int4_global() {
        return mExportVar_int4_global;
    }

    public Script.FieldID getFieldID_int4_global() {
        return createFieldID(mExportVarIdx_int4_global, null);
    }

    private final static int mExportVarIdx_uint4_global = 35;
    private Long4 mExportVar_uint4_global;
    public synchronized void set_uint4_global(Long4 v) {
        mExportVar_uint4_global = v;
        FieldPacker fp = new FieldPacker(16);
        fp.addU32(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_uint4_global, fp, __U32_4, __dimArr);
    }

    public Long4 get_uint4_global() {
        return mExportVar_uint4_global;
    }

    public Script.FieldID getFieldID_uint4_global() {
        return createFieldID(mExportVarIdx_uint4_global, null);
    }

    private final static int mExportVarIdx_float4_global = 36;
    private Float4 mExportVar_float4_global;
    public synchronized void set_float4_global(Float4 v) {
        mExportVar_float4_global = v;
        FieldPacker fp = new FieldPacker(16);
        fp.addF32(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_float4_global, fp, __F32_4, __dimArr);
    }

    public Float4 get_float4_global() {
        return mExportVar_float4_global;
    }

    public Script.FieldID getFieldID_float4_global() {
        return createFieldID(mExportVarIdx_float4_global, null);
    }

    private final static int mExportVarIdx_long4_global = 37;
    private Long4 mExportVar_long4_global;
    public synchronized void set_long4_global(Long4 v) {
        mExportVar_long4_global = v;
        FieldPacker fp = new FieldPacker(32);
        fp.addI64(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_long4_global, fp, __I64_4, __dimArr);
    }

    public Long4 get_long4_global() {
        return mExportVar_long4_global;
    }

    public Script.FieldID getFieldID_long4_global() {
        return createFieldID(mExportVarIdx_long4_global, null);
    }

    private final static int mExportVarIdx_ulong4_global = 38;
    private Long4 mExportVar_ulong4_global;
    public synchronized void set_ulong4_global(Long4 v) {
        mExportVar_ulong4_global = v;
        FieldPacker fp = new FieldPacker(32);
        fp.addU64(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_ulong4_global, fp, __U64_4, __dimArr);
    }

    public Long4 get_ulong4_global() {
        return mExportVar_ulong4_global;
    }

    public Script.FieldID getFieldID_ulong4_global() {
        return createFieldID(mExportVarIdx_ulong4_global, null);
    }

    private final static int mExportVarIdx_double4_global = 39;
    private Double4 mExportVar_double4_global;
    public synchronized void set_double4_global(Double4 v) {
        mExportVar_double4_global = v;
        FieldPacker fp = new FieldPacker(32);
        fp.addF64(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_double4_global, fp, __F64_4, __dimArr);
    }

    public Double4 get_double4_global() {
        return mExportVar_double4_global;
    }

    public Script.FieldID getFieldID_double4_global() {
        return createFieldID(mExportVarIdx_double4_global, null);
    }

    private final static int mExportVarIdx_matrix2x2_global = 40;
    private Matrix2f mExportVar_matrix2x2_global;
    public synchronized void set_matrix2x2_global(Matrix2f v) {
        mExportVar_matrix2x2_global = v;
        FieldPacker fp = new FieldPacker(16);
        fp.addMatrix(v);
        setVar(mExportVarIdx_matrix2x2_global, fp);
    }

    public Matrix2f get_matrix2x2_global() {
        return mExportVar_matrix2x2_global;
    }

    public Script.FieldID getFieldID_matrix2x2_global() {
        return createFieldID(mExportVarIdx_matrix2x2_global, null);
    }

    private final static int mExportVarIdx_matrix3x3_global = 41;
    private Matrix3f mExportVar_matrix3x3_global;
    public synchronized void set_matrix3x3_global(Matrix3f v) {
        mExportVar_matrix3x3_global = v;
        FieldPacker fp = new FieldPacker(36);
        fp.addMatrix(v);
        setVar(mExportVarIdx_matrix3x3_global, fp);
    }

    public Matrix3f get_matrix3x3_global() {
        return mExportVar_matrix3x3_global;
    }

    public Script.FieldID getFieldID_matrix3x3_global() {
        return createFieldID(mExportVarIdx_matrix3x3_global, null);
    }

    private final static int mExportVarIdx_matrix4x4_global = 42;
    private Matrix4f mExportVar_matrix4x4_global;
    public synchronized void set_matrix4x4_global(Matrix4f v) {
        mExportVar_matrix4x4_global = v;
        FieldPacker fp = new FieldPacker(64);
        fp.addMatrix(v);
        setVar(mExportVarIdx_matrix4x4_global, fp);
    }

    public Matrix4f get_matrix4x4_global() {
        return mExportVar_matrix4x4_global;
    }

    public Script.FieldID getFieldID_matrix4x4_global() {
        return createFieldID(mExportVarIdx_matrix4x4_global, null);
    }

    private final static int mExportVarIdx_quaternion_global = 43;
    private Float4 mExportVar_quaternion_global;
    public synchronized void set_quaternion_global(Float4 v) {
        mExportVar_quaternion_global = v;
        FieldPacker fp = new FieldPacker(16);
        fp.addF32(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_quaternion_global, fp, __F32_4, __dimArr);
    }

    public Float4 get_quaternion_global() {
        return mExportVar_quaternion_global;
    }

    public Script.FieldID getFieldID_quaternion_global() {
        return createFieldID(mExportVarIdx_quaternion_global, null);
    }

    private final static int mExportVarIdx_allocation_1D_global = 44;
    private Allocation mExportVar_allocation_1D_global;
    public synchronized void set_allocation_1D_global(Allocation v) {
        setVar(mExportVarIdx_allocation_1D_global, v);
        mExportVar_allocation_1D_global = v;
    }

    public Allocation get_allocation_1D_global() {
        return mExportVar_allocation_1D_global;
    }

    public Script.FieldID getFieldID_allocation_1D_global() {
        return createFieldID(mExportVarIdx_allocation_1D_global, null);
    }

    private final static int mExportVarIdx_allocation_1D_global2 = 45;
    private Allocation mExportVar_allocation_1D_global2;
    public synchronized void set_allocation_1D_global2(Allocation v) {
        setVar(mExportVarIdx_allocation_1D_global2, v);
        mExportVar_allocation_1D_global2 = v;
    }

    public Allocation get_allocation_1D_global2() {
        return mExportVar_allocation_1D_global2;
    }

    public Script.FieldID getFieldID_allocation_1D_global2() {
        return createFieldID(mExportVarIdx_allocation_1D_global2, null);
    }

    private final static int mExportVarIdx_allocation_2D_global = 46;
    private Allocation mExportVar_allocation_2D_global;
    public synchronized void set_allocation_2D_global(Allocation v) {
        setVar(mExportVarIdx_allocation_2D_global, v);
        mExportVar_allocation_2D_global = v;
    }

    public Allocation get_allocation_2D_global() {
        return mExportVar_allocation_2D_global;
    }

    public Script.FieldID getFieldID_allocation_2D_global() {
        return createFieldID(mExportVarIdx_allocation_2D_global, null);
    }

    private final static int mExportVarIdx_allocation_2D_global2 = 47;
    private Allocation mExportVar_allocation_2D_global2;
    public synchronized void set_allocation_2D_global2(Allocation v) {
        setVar(mExportVarIdx_allocation_2D_global2, v);
        mExportVar_allocation_2D_global2 = v;
    }

    public Allocation get_allocation_2D_global2() {
        return mExportVar_allocation_2D_global2;
    }

    public Script.FieldID getFieldID_allocation_2D_global2() {
        return createFieldID(mExportVarIdx_allocation_2D_global2, null);
    }

    private final static int mExportVarIdx_allocation_3D_global = 48;
    private Allocation mExportVar_allocation_3D_global;
    public synchronized void set_allocation_3D_global(Allocation v) {
        setVar(mExportVarIdx_allocation_3D_global, v);
        mExportVar_allocation_3D_global = v;
    }

    public Allocation get_allocation_3D_global() {
        return mExportVar_allocation_3D_global;
    }

    public Script.FieldID getFieldID_allocation_3D_global() {
        return createFieldID(mExportVarIdx_allocation_3D_global, null);
    }

    private final static int mExportVarIdx_allocation_YUV_2D_global = 49;
    private Allocation mExportVar_allocation_YUV_2D_global;
    public synchronized void set_allocation_YUV_2D_global(Allocation v) {
        setVar(mExportVarIdx_allocation_YUV_2D_global, v);
        mExportVar_allocation_YUV_2D_global = v;
    }

    public Allocation get_allocation_YUV_2D_global() {
        return mExportVar_allocation_YUV_2D_global;
    }

    public Script.FieldID getFieldID_allocation_YUV_2D_global() {
        return createFieldID(mExportVarIdx_allocation_YUV_2D_global, null);
    }

    private final static int mExportVarIdx_cubemap_face_global = 50;
    private int mExportVar_cubemap_face_global;
    public synchronized void set_cubemap_face_global(int v) {
        if (__rs_fp_I32!= null) {
            __rs_fp_I32.reset();
        } else {
            __rs_fp_I32 = new FieldPacker(4);
        }
        __rs_fp_I32.addI32(v);
        setVar(mExportVarIdx_cubemap_face_global, __rs_fp_I32);
        mExportVar_cubemap_face_global = v;
    }

    public int get_cubemap_face_global() {
        return mExportVar_cubemap_face_global;
    }

    public Script.FieldID getFieldID_cubemap_face_global() {
        return createFieldID(mExportVarIdx_cubemap_face_global, null);
    }

    private final static int mExportVarIdx_sampler_global = 51;
    private Sampler mExportVar_sampler_global;
    public synchronized void set_sampler_global(Sampler v) {
        setVar(mExportVarIdx_sampler_global, v);
        mExportVar_sampler_global = v;
    }

    public Sampler get_sampler_global() {
        return mExportVar_sampler_global;
    }

    public Script.FieldID getFieldID_sampler_global() {
        return createFieldID(mExportVarIdx_sampler_global, null);
    }

    private final static int mExportVarIdx_use_constants_global = 52;
    private float mExportVar_use_constants_global;
    public synchronized void set_use_constants_global(float v) {
        setVar(mExportVarIdx_use_constants_global, v);
        mExportVar_use_constants_global = v;
    }

    public float get_use_constants_global() {
        return mExportVar_use_constants_global;
    }

    public Script.FieldID getFieldID_use_constants_global() {
        return createFieldID(mExportVarIdx_use_constants_global, null);
    }

    //private final static int mExportForEachIdx_root = 0;
    private final static int mExportForEachIdx_kernel = 1;
    public Script.KernelID getKernelID_kernel() {
        return createKernelID(mExportForEachIdx_kernel, 35, null, null);
    }

    public void forEach_kernel(Allocation ain, Allocation aout) {
        forEach_kernel(ain, aout, null);
    }

    public void forEach_kernel(Allocation ain, Allocation aout, Script.LaunchOptions sc) {
        // check ain
        if (!ain.getType().getElement().isCompatible(__U8_4)) {
            throw new RSRuntimeException("Type mismatch with U8_4!");
        }
        // check aout
        if (!aout.getType().getElement().isCompatible(__U8_4)) {
            throw new RSRuntimeException("Type mismatch with U8_4!");
        }
        Type t0, t1;        // Verify dimensions
        t0 = ain.getType();
        t1 = aout.getType();
        if ((t0.getCount() != t1.getCount()) ||
            (t0.getX() != t1.getX()) ||
            (t0.getY() != t1.getY()) ||
            (t0.getZ() != t1.getZ()) ||
            (t0.hasFaces()   != t1.hasFaces()) ||
            (t0.hasMipmaps() != t1.hasMipmaps())) {
            throw new RSRuntimeException("Dimension mismatch between parameters ain and aout!");
        }

        forEach(mExportForEachIdx_kernel, ain, aout, null, sc);
    }

    private final static int mExportFuncIdx_setup = 0;
    public Script.InvokeID getInvokeID_setup() {
        return createInvokeID(mExportFuncIdx_setup);
    }

    public void invoke_setup() {
        invoke(mExportFuncIdx_setup);
    }

}

