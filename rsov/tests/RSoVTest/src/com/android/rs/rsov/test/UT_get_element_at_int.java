/*
 * Copyright (C) 2017 The Android Open Source Project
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

package com.android.rs.rsov.test;

import android.content.Context;
import android.renderscript.Allocation;
import android.renderscript.Element;
import android.renderscript.RenderScript;
import android.renderscript.Type;
import android.util.Log;

public class UT_get_element_at_int extends UnitTest {
    protected UT_get_element_at_int(RSoVTestCore rstc, Context ctx) {
        super(rstc, "get_element_at_int", ctx);
    }

    private boolean Test(int width, int height, int depth) {
        RenderScript pRS = RenderScript.create(mCtx);
        ScriptC_get_element_at_int s = new ScriptC_get_element_at_int(pRS);

        //Type.Builder typeBuilder = new Type.Builder(pRS, Element.U8_4(pRS));
        Type.Builder typeBuilder = new Type.Builder(pRS, Element.I32(pRS));
        int dim = 1;
        typeBuilder.setX(width);
        if (height > 0) {
            typeBuilder.setY(height);
            if (depth > 0) {
                typeBuilder.setZ(depth);
            }
        }

        if (depth < 1) {
            depth = 1;
        } else {
            dim++;
        }

        if (height < 1) {
            height = 1;
        } else {
            dim++;
        }

        Allocation G = Allocation.createTyped(pRS, typeBuilder.create());
        // Allocation dummy = Allocation.createTyped(pRS, typeBuilder.create());
        Allocation R = Allocation.createTyped(pRS, typeBuilder.create());

        //byte g[] = new byte[width * height * depth * 4];
        int g[] = new int[width * height * depth];
        // int d[] = new int[width * height * depth];
        //byte r[] = new byte[width * height * depth * 4];
        int r[] = new int[width * height * depth];

        java.util.Random rand = new java.util.Random();

        //for (int i = 0; i < width * height * depth * 4; i++) {
        for (int i = 0; i < width * height * depth; i++) {
            // g[i] = (byte)rand.nextInt(123456);
	    g[i] = (i+1);
            // d[i] = rand.nextInt(123456);
        }

        G.copyFrom(g);
        // dummy.copyFrom(d);

        s.set_g(G);

        Log.v(name, "dim=" + dim);
        switch(dim) {
        case 1:
            s.forEach_test_get_element(R);
            break;
        case 2:
            s.forEach_test_get_element_2D(R);
            break;
        case 3:
            s.forEach_test_get_element_3D(R);
            break;
        }

        R.copyTo(r);

        pRS.finish();
        pRS.destroy();

        //R.destroy();
        // dummy.destroy();
        // G.destroy();

        boolean failed = false;
        //        for (int i = 0; i < width * height * depth * 4; i+=4) {
        for (int i = 0; i < width * height * depth; i++) {
	    //for (int j = 0; j < 4; j++) {
            for (int j = 0; j < 1; j++) {
		//int expected = g[(i+4+j) % (width * 4)];
		//byte expected = g[i + j];
                int expected = g[i + j];
                // int expected = i;
		if (r[i + j] != expected) {
		    Log.e(name, "expects " + expected + " for element " + (i + j) +
			  ". got " + r[i + j]);
		    failed = true;
		    // break;
		}
	    }
        }

        return !failed;
    }

    public void run() {
        final int X = 96;
        final int Y = 1;
        final int Z = 2;

        if (!Test(X, 0, 0)) {
            failTest();
            return;
        }

        if (!Test(X, Y, 0)) {
            failTest();
            return;
        }

        if (!Test(X, Y, Z)) {
            failTest();
            return;
        }

        passTest();
    }
}
