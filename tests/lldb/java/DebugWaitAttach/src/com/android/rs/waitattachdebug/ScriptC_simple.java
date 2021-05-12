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
 * The source Renderscript file: ./DebugWaitAttach/src/rs/simple.rscript
 */

package com.android.rs.waitattachdebug;

import android.os.Build;
import android.os.Process;
import java.lang.reflect.Field;
import android.renderscript.*;
import com.android.rs.waitattachdebug.simpleBitCode;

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
        mExportVar_gColor = new Float4();
        mExportVar_gColor.x = 0.298999995f;
        mExportVar_gColor.y = 0.587000012f;
        mExportVar_gColor.z = 0.114f;
        mExportVar_gColor.w = 1.f;
        __F32_4 = Element.F32_4(rs);
        __U8_4 = Element.U8_4(rs);
    }

    private Element __F32_4;
    private Element __U8_4;
    private FieldPacker __rs_fp_F32_4;
    private final static int mExportVarIdx_gColor = 0;
    private Float4 mExportVar_gColor;
    public synchronized void set_gColor(Float4 v) {
        mExportVar_gColor = v;
        FieldPacker fp = new FieldPacker(16);
        fp.addF32(v);
        int []__dimArr = new int[1];
        __dimArr[0] = 1;
        setVar(mExportVarIdx_gColor, fp, __F32_4, __dimArr);
    }

    public Float4 get_gColor() {
        return mExportVar_gColor;
    }

    public Script.FieldID getFieldID_gColor() {
        return createFieldID(mExportVarIdx_gColor, null);
    }

    //private final static int mExportForEachIdx_root = 0;
    private final static int mExportForEachIdx_simple_kernel = 1;
    public Script.KernelID getKernelID_simple_kernel() {
        return createKernelID(mExportForEachIdx_simple_kernel, 35, null, null);
    }

    public void forEach_simple_kernel(Allocation ain, Allocation aout) {
        forEach_simple_kernel(ain, aout, null);
    }

    public void forEach_simple_kernel(Allocation ain, Allocation aout, Script.LaunchOptions sc) {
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

        forEach(mExportForEachIdx_simple_kernel, ain, aout, null, sc);
    }

    private final static int mExportForEachIdx_other_kernel = 2;
    public Script.KernelID getKernelID_other_kernel() {
        return createKernelID(mExportForEachIdx_other_kernel, 35, null, null);
    }

    public void forEach_other_kernel(Allocation ain, Allocation aout) {
        forEach_other_kernel(ain, aout, null);
    }

    public void forEach_other_kernel(Allocation ain, Allocation aout, Script.LaunchOptions sc) {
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

        forEach(mExportForEachIdx_other_kernel, ain, aout, null, sc);
    }

}

