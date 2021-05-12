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
 * The source Renderscript file: src/rs/allocs.rscript
 */

package com.android.rs.allocations;

import android.os.Build;
import android.os.Process;
import java.lang.reflect.Field;
import android.renderscript.*;
import com.android.rs.allocations.allocsBitCode;

/**
 * @hide
 */
public class ScriptC_allocs extends ScriptC {
    private static final String __rs_resource_name = "allocs";
    // Constructor
    public  ScriptC_allocs(RenderScript rs) {
        super(rs,
              __rs_resource_name,
              allocsBitCode.getBitCode32(),
              allocsBitCode.getBitCode64());
        __U8_4 = Element.U8_4(rs);
        __U16 = Element.U16(rs);
        __U32 = Element.U32(rs);
        __F64_4 = Element.F64_4(rs);
        __F64_3 = Element.F64_3(rs);
        __ScriptField_complexStruct = ScriptField_complexStruct.createElement(rs);
    }

    private Element __F64_3;
    private Element __F64_4;
    private Element __ScriptField_complexStruct;
    private Element __U16;
    private Element __U32;
    private Element __U8_4;
    private final static int mExportVarIdx_g_complexStruct_in = 0;
    private ScriptField_complexStruct mExportVar_g_complexStruct_in;
    public void bind_g_complexStruct_in(ScriptField_complexStruct v) {
        mExportVar_g_complexStruct_in = v;
        if (v == null) bindAllocation(null, mExportVarIdx_g_complexStruct_in);
        else bindAllocation(v.getAllocation(), mExportVarIdx_g_complexStruct_in);
    }

    public ScriptField_complexStruct get_g_complexStruct_in() {
        return mExportVar_g_complexStruct_in;
    }

    private final static int mExportVarIdx_g_complexStruct_out = 1;
    private ScriptField_complexStruct mExportVar_g_complexStruct_out;
    public void bind_g_complexStruct_out(ScriptField_complexStruct v) {
        mExportVar_g_complexStruct_out = v;
        if (v == null) bindAllocation(null, mExportVarIdx_g_complexStruct_out);
        else bindAllocation(v.getAllocation(), mExportVarIdx_g_complexStruct_out);
    }

    public ScriptField_complexStruct get_g_complexStruct_out() {
        return mExportVar_g_complexStruct_out;
    }

    //private final static int mExportForEachIdx_root = 0;
    private final static int mExportForEachIdx_swizzle_kernel = 1;
    public Script.KernelID getKernelID_swizzle_kernel() {
        return createKernelID(mExportForEachIdx_swizzle_kernel, 35, null, null);
    }

    public void forEach_swizzle_kernel(Allocation ain, Allocation aout) {
        forEach_swizzle_kernel(ain, aout, null);
    }

    public void forEach_swizzle_kernel(Allocation ain, Allocation aout, Script.LaunchOptions sc) {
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

        forEach(mExportForEachIdx_swizzle_kernel, ain, aout, null, sc);
    }

    private final static int mExportForEachIdx_square_kernel = 2;
    public Script.KernelID getKernelID_square_kernel() {
        return createKernelID(mExportForEachIdx_square_kernel, 35, null, null);
    }

    public void forEach_square_kernel(Allocation ain, Allocation aout) {
        forEach_square_kernel(ain, aout, null);
    }

    public void forEach_square_kernel(Allocation ain, Allocation aout, Script.LaunchOptions sc) {
        // check ain
        if (!ain.getType().getElement().isCompatible(__U16)) {
            throw new RSRuntimeException("Type mismatch with U16!");
        }
        // check aout
        if (!aout.getType().getElement().isCompatible(__U32)) {
            throw new RSRuntimeException("Type mismatch with U32!");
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

        forEach(mExportForEachIdx_square_kernel, ain, aout, null, sc);
    }

    private final static int mExportForEachIdx_add_half_kernel = 3;
    public Script.KernelID getKernelID_add_half_kernel() {
        return createKernelID(mExportForEachIdx_add_half_kernel, 35, null, null);
    }

    public void forEach_add_half_kernel(Allocation ain, Allocation aout) {
        forEach_add_half_kernel(ain, aout, null);
    }

    public void forEach_add_half_kernel(Allocation ain, Allocation aout, Script.LaunchOptions sc) {
        // check ain
        if (!ain.getType().getElement().isCompatible(__F64_4)) {
            throw new RSRuntimeException("Type mismatch with F64_4!");
        }
        // check aout
        if (!aout.getType().getElement().isCompatible(__F64_3)) {
            throw new RSRuntimeException("Type mismatch with F64_3!");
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

        forEach(mExportForEachIdx_add_half_kernel, ain, aout, null, sc);
    }

    private final static int mExportForEachIdx_struct_kernel = 4;
    public Script.KernelID getKernelID_struct_kernel() {
        return createKernelID(mExportForEachIdx_struct_kernel, 43, null, null);
    }

    public void forEach_struct_kernel(Allocation ain, Allocation aout) {
        forEach_struct_kernel(ain, aout, null);
    }

    public void forEach_struct_kernel(Allocation ain, Allocation aout, Script.LaunchOptions sc) {
        // check ain
        if (!ain.getType().getElement().isCompatible(__ScriptField_complexStruct)) {
            throw new RSRuntimeException("Type mismatch with ScriptField_complexStruct!");
        }
        // check aout
        if (!aout.getType().getElement().isCompatible(__ScriptField_complexStruct)) {
            throw new RSRuntimeException("Type mismatch with ScriptField_complexStruct!");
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

        forEach(mExportForEachIdx_struct_kernel, ain, aout, null, sc);
    }

}

