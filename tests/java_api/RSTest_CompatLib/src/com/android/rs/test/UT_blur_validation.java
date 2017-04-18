/*
 * Copyright (C) 2017 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License"); you may not use this file except
 * in compliance with the License. You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software distributed under the License
 * is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express
 * or implied. See the License for the specific language governing permissions and limitations under
 * the License.
 */

package com.android.rs.test_compat;

import android.content.Context;
import android.content.res.Resources;
import android.support.v8.renderscript.Allocation;
import android.support.v8.renderscript.Element;
import android.support.v8.renderscript.RenderScript;
import android.support.v8.renderscript.RSIllegalArgumentException;
import android.support.v8.renderscript.ScriptIntrinsicBlur;
import android.support.v8.renderscript.Type;
import android.util.Log;

public class UT_blur_validation extends UnitTest {
    private static final int ARRAY_SIZE = 256;

    private static final String TAG = "ScriptIntrinsicBlur validation";

    protected UT_blur_validation(RSTestCore rstc, Resources res, Context ctx) {
        super(rstc, TAG, ctx);
    }

    public void run() {
        RenderScript pRS = RenderScript.create(mCtx);

        final int width  = 100;
        final int height = 100;

        Allocation input1D = Allocation.createSized(pRS,
                                                    Element.U8(pRS),
                                                    width * height,
                                                    Allocation.USAGE_SCRIPT);

        final Allocation output1D = Allocation.createTyped(pRS, input1D.getType());

        Type.Builder typeBuilder = new Type.Builder(pRS, Element.U8(pRS));
        typeBuilder.setX(width);
        typeBuilder.setY(height);
        Type ty = typeBuilder.create();

        final Allocation input2D  = Allocation.createTyped(pRS, ty);
        final Allocation output2D = Allocation.createTyped(pRS, ty);

        ScriptIntrinsicBlur scriptBlur = ScriptIntrinsicBlur.create(pRS, Element.U8(pRS));

        scriptBlur.setRadius(25f);
        boolean failed = false;
        try {
            scriptBlur.setInput(input1D);
        } catch (RSIllegalArgumentException e) {
            scriptBlur.setInput(input2D);
            try {
                scriptBlur.forEach(output1D);
            } catch (RSIllegalArgumentException e1) {
                scriptBlur.forEach(output2D);
                pRS.finish();
                input1D.destroy();
                input2D.destroy();
                output1D.destroy();
                output2D.destroy();
                scriptBlur.destroy();
                pRS.destroy();
                passTest();
                return;
            }
            Log.e(TAG, "setting 1d output does not trigger exception");
            failTest();
            pRS.finish();
            input1D.destroy();
            input2D.destroy();
            output1D.destroy();
            output2D.destroy();
            scriptBlur.destroy();
            pRS.destroy();
            return;
        }

        Log.e(TAG, "setting 1d input does not trigger exception");
        failTest();

        pRS.finish();
        input1D.destroy();
        input2D.destroy();
        output1D.destroy();
        output2D.destroy();
        scriptBlur.destroy();
        pRS.destroy();
    }
}
