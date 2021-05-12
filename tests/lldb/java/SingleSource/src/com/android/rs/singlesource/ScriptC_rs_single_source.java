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
 * The source Renderscript file: ./SingleSource/src/rs/rs_single_source.rscript
 */

package com.android.rs.singlesource;

import android.os.Build;
import android.os.Process;
import java.lang.reflect.Field;
import android.renderscript.*;
import com.android.rs.singlesource.rs_single_sourceBitCode;

/**
 * @hide
 */
public class ScriptC_rs_single_source extends ScriptC {
    private static final String __rs_resource_name = "rs_single_source";
    // Constructor
    public  ScriptC_rs_single_source(RenderScript rs) {
        super(rs,
              __rs_resource_name,
              rs_single_sourceBitCode.getBitCode32(),
              rs_single_sourceBitCode.getBitCode64());
        __ALLOCATION = Element.ALLOCATION(rs);
        __F32 = Element.F32(rs);
    }

    private Element __ALLOCATION;
    private Element __F32;
    private FieldPacker __rs_fp_ALLOCATION;
    private final static int mExportVarIdx_global_alloc = 0;
    private Allocation mExportVar_global_alloc;
    public synchronized void set_global_alloc(Allocation v) {
        setVar(mExportVarIdx_global_alloc, v);
        mExportVar_global_alloc = v;
    }

    public Allocation get_global_alloc() {
        return mExportVar_global_alloc;
    }

    public Script.FieldID getFieldID_global_alloc() {
        return createFieldID(mExportVarIdx_global_alloc, null);
    }

    //private final static int mExportForEachIdx_root = 0;
    private final static int mExportForEachIdx_kernel_1 = 1;
    public Script.KernelID getKernelID_kernel_1() {
        return createKernelID(mExportForEachIdx_kernel_1, 35, null, null);
    }

    public void forEach_kernel_1(Allocation ain, Allocation aout) {
        forEach_kernel_1(ain, aout, null);
    }

    public void forEach_kernel_1(Allocation ain, Allocation aout, Script.LaunchOptions sc) {
        // check ain
        if (!ain.getType().getElement().isCompatible(__F32)) {
            throw new RSRuntimeException("Type mismatch with F32!");
        }
        // check aout
        if (!aout.getType().getElement().isCompatible(__F32)) {
            throw new RSRuntimeException("Type mismatch with F32!");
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

        forEach(mExportForEachIdx_kernel_1, ain, aout, null, sc);
    }

    private final static int mExportForEachIdx_kernel_2 = 2;
    public Script.KernelID getKernelID_kernel_2() {
        return createKernelID(mExportForEachIdx_kernel_2, 35, null, null);
    }

    public void forEach_kernel_2(Allocation ain_a, Allocation ain_b, Allocation aout) {
        forEach_kernel_2(ain_a, ain_b, aout, null);
    }

    public void forEach_kernel_2(Allocation ain_a, Allocation ain_b, Allocation aout, Script.LaunchOptions sc) {
        // check ain_a
        if (!ain_a.getType().getElement().isCompatible(__F32)) {
            throw new RSRuntimeException("Type mismatch with F32!");
        }
        // check ain_b
        if (!ain_b.getType().getElement().isCompatible(__F32)) {
            throw new RSRuntimeException("Type mismatch with F32!");
        }
        // check aout
        if (!aout.getType().getElement().isCompatible(__F32)) {
            throw new RSRuntimeException("Type mismatch with F32!");
        }
        Type t0, t1;        // Verify dimensions
        t0 = ain_a.getType();
        t1 = ain_b.getType();
        if ((t0.getCount() != t1.getCount()) ||
            (t0.getX() != t1.getX()) ||
            (t0.getY() != t1.getY()) ||
            (t0.getZ() != t1.getZ()) ||
            (t0.hasFaces()   != t1.hasFaces()) ||
            (t0.hasMipmaps() != t1.hasMipmaps())) {
            throw new RSRuntimeException("Dimension mismatch between parameters ain_a and ain_b!");
        }

        // Verify dimensions
        t0 = ain_a.getType();
        t1 = aout.getType();
        if ((t0.getCount() != t1.getCount()) ||
            (t0.getX() != t1.getX()) ||
            (t0.getY() != t1.getY()) ||
            (t0.getZ() != t1.getZ()) ||
            (t0.hasFaces()   != t1.hasFaces()) ||
            (t0.hasMipmaps() != t1.hasMipmaps())) {
            throw new RSRuntimeException("Dimension mismatch between parameters ain_a and aout!");
        }

        forEach(mExportForEachIdx_kernel_2, new Allocation[]{ain_a, ain_b}, aout, null, sc);
    }

    private final static int mExportForEachIdx_void_kernel_1 = 3;
    public Script.KernelID getKernelID_void_kernel_1() {
        return createKernelID(mExportForEachIdx_void_kernel_1, 40, null, null);
    }

    public void forEach_void_kernel_1(Script.LaunchOptions sc) {
        forEach(mExportForEachIdx_void_kernel_1, (Allocation) null, null, null, sc);
    }

    private final static int mExportFuncIdx_script_invoke_1 = 0;
    public Script.InvokeID getInvokeID_script_invoke_1() {
        return createInvokeID(mExportFuncIdx_script_invoke_1);
    }

    public void invoke_script_invoke_1(Allocation out, Allocation in1, Allocation in2) {
        FieldPacker script_invoke_1_fp = new FieldPacker(sIs64Bit ? 96 : 12);
        script_invoke_1_fp.addObj(out);
        script_invoke_1_fp.addObj(in1);
        script_invoke_1_fp.addObj(in2);
        invoke(mExportFuncIdx_script_invoke_1, script_invoke_1_fp);
    }

    private final static int mExportFuncIdx_script_invoke_2 = 1;
    public Script.InvokeID getInvokeID_script_invoke_2() {
        return createInvokeID(mExportFuncIdx_script_invoke_2);
    }

    public void invoke_script_invoke_2() {
        invoke(mExportFuncIdx_script_invoke_2);
    }

    private static boolean sIs64Bit;

    static {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
            sIs64Bit = Process.is64Bit();
        }

        else {
            try {
                Field f = RenderScript.class.getDeclaredField("sPointerSize");
                f.setAccessible(true);
                sIs64Bit = (f.getInt(null) == 8);
            }

            catch (Throwable e) {
                sIs64Bit = false;
            }

        }

    }

}

