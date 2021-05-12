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
 * The source Renderscript file: ./Reduction/src/com/android/rs/lldbreductiontest/reduce_auto_comb.rscript
 */

package com.android.rs.lldbreductiontest;

import android.os.Build;
import android.os.Process;
import java.lang.reflect.Field;
import android.renderscript.*;
import com.android.rs.lldbreductiontest.reduce_auto_combBitCode;

/**
 * @hide
 */
public class ScriptC_reduce_auto_comb extends ScriptC {
    private static final String __rs_resource_name = "reduce_auto_comb";
    // Constructor
    public  ScriptC_reduce_auto_comb(RenderScript rs) {
        super(rs,
              __rs_resource_name,
              reduce_auto_combBitCode.getBitCode32(),
              reduce_auto_combBitCode.getBitCode64());
        __I32 = Element.I32(rs);
        __F32 = Element.F32(rs);
        mRSLocal = rs;
        __ScriptField_MinUserType = ScriptField_MinUserType.createElement(rs);
    }

    private Element __F32;
    private Element __I32;
    private Element __ScriptField_MinUserType;
    private FieldPacker __rs_fp_F32;
    private FieldPacker __rs_fp_I32;
    private RenderScript mRSLocal;
    private final static int mExportVarIdx_b_startval = 0;
    private int mExportVar_b_startval;
    public synchronized void set_b_startval(int v) {
        setVar(mExportVarIdx_b_startval, v);
        mExportVar_b_startval = v;
    }

    public int get_b_startval() {
        return mExportVar_b_startval;
    }

    public Script.FieldID getFieldID_b_startval() {
        return createFieldID(mExportVarIdx_b_startval, null);
    }

    private final static int mExportVarIdx_a_startval = 1;
    private int mExportVar_a_startval;
    public synchronized void set_a_startval(int v) {
        setVar(mExportVarIdx_a_startval, v);
        mExportVar_a_startval = v;
    }

    public int get_a_startval() {
        return mExportVar_a_startval;
    }

    public Script.FieldID getFieldID_a_startval() {
        return createFieldID(mExportVarIdx_a_startval, null);
    }

    private final static int mExportVarIdx_multiplier = 2;
    private float mExportVar_multiplier;
    public synchronized void set_multiplier(float v) {
        setVar(mExportVarIdx_multiplier, v);
        mExportVar_multiplier = v;
    }

    public float get_multiplier() {
        return mExportVar_multiplier;
    }

    public Script.FieldID getFieldID_multiplier() {
        return createFieldID(mExportVarIdx_multiplier, null);
    }

    //private final static int mExportForEachIdx_root = 0;
    private final static int mExportForEachIdx_my_foreach_kernel = 1;
    public Script.KernelID getKernelID_my_foreach_kernel() {
        return createKernelID(mExportForEachIdx_my_foreach_kernel, 35, null, null);
    }

    public void forEach_my_foreach_kernel(Allocation ain, Allocation aout) {
        forEach_my_foreach_kernel(ain, aout, null);
    }

    public void forEach_my_foreach_kernel(Allocation ain, Allocation aout, Script.LaunchOptions sc) {
        // check ain
        if (!ain.getType().getElement().isCompatible(__I32)) {
            throw new RSRuntimeException("Type mismatch with I32!");
        }
        // check aout
        if (!aout.getType().getElement().isCompatible(__I32)) {
            throw new RSRuntimeException("Type mismatch with I32!");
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

        forEach(mExportForEachIdx_my_foreach_kernel, ain, aout, null, sc);
    }

    // To obtain the result, invoke get(), which blocks
    // until the asynchronously-launched operation has completed.
    public static class result_float {
        public float get() {
            if (!mGotResult) {
                float[] outArray = new float[1];
                mOut.copyTo(outArray);
                mResult = outArray[0];
                mOut.destroy();
                mOut = null;  // make Java object eligible for garbage collection
                if (mTempIns != null) {
                    for (Allocation tempIn : mTempIns) {
                        tempIn.destroy();
                    }

                    mTempIns = null;  // make Java objects eligible for garbage collection
                }

                mGotResult = true;
            }

            return mResult;
        }

        private  result_float(Allocation out) {
            mTempIns = null;
            mOut = out;
            mGotResult = false;
        }

        private Allocation[] mTempIns;
        private Allocation mOut;
        private boolean mGotResult;
        private float mResult;
    }

    private final static int mExportReduceIdx_find_min_user_type_auto_comb = 0;
    // ain1 = "/* struct <> */ val"
    public result_float reduce_find_min_user_type_auto_comb(Allocation ain1) {
        return reduce_find_min_user_type_auto_comb(ain1, null);
    }

    // ain1 = "/* struct <> */ val"
    public result_float reduce_find_min_user_type_auto_comb(Allocation ain1, Script.LaunchOptions sc) {
        // check ain1
        if (!ain1.getType().getElement().isCompatible(__ScriptField_MinUserType)) {
            throw new RSRuntimeException("Type mismatch with ScriptField_MinUserType!");
        }
        Allocation aout = Allocation.createSized(mRSLocal, __F32, 1);
        aout.setAutoPadding(true);
        reduce(mExportReduceIdx_find_min_user_type_auto_comb, new Allocation[]{ain1}, aout, sc);
        return new result_float(aout);
    }

}

