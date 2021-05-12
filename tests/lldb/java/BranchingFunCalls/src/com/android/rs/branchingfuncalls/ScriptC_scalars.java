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
 * The source Renderscript file: ./BranchingFunCalls/src/rs/scalars.rscript
 */

package com.android.rs.branchingfuncalls;

import android.os.Build;
import android.os.Process;
import java.lang.reflect.Field;
import android.renderscript.*;
import com.android.rs.branchingfuncalls.scalarsBitCode;

/**
 * @hide
 */
public class ScriptC_scalars extends ScriptC {
    private static final String __rs_resource_name = "scalars";
    // Constructor
    public  ScriptC_scalars(RenderScript rs) {
        super(rs,
              __rs_resource_name,
              scalarsBitCode.getBitCode32(),
              scalarsBitCode.getBitCode64());
        mExportVar_glob = 123;
        __I32 = Element.I32(rs);
    }

    private Element __I32;
    private FieldPacker __rs_fp_I32;
    private final static int mExportVarIdx_glob = 0;
    private int mExportVar_glob;
    public synchronized void set_glob(int v) {
        setVar(mExportVarIdx_glob, v);
        mExportVar_glob = v;
    }

    public int get_glob() {
        return mExportVar_glob;
    }

    public Script.FieldID getFieldID_glob() {
        return createFieldID(mExportVarIdx_glob, null);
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

        forEach(mExportForEachIdx_simple_kernel, ain, aout, null, sc);
    }

    private final static int mExportFuncIdx_addToGlobal = 0;
    public Script.InvokeID getInvokeID_addToGlobal() {
        return createInvokeID(mExportFuncIdx_addToGlobal);
    }

    public void invoke_addToGlobal(int arg) {
        FieldPacker addToGlobal_fp = new FieldPacker(4);
        addToGlobal_fp.addI32(arg);
        invoke(mExportFuncIdx_addToGlobal, addToGlobal_fp);
    }

}

