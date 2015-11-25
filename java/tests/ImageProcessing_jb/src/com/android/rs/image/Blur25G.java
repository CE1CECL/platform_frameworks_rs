/*
 * Copyright (C) 2012 The Android Open Source Project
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

package com.android.rs.imagejb;

import java.lang.Math;

import android.graphics.Bitmap;
import android.os.Parcel;
import android.renderscript.Allocation;
import android.renderscript.Element;
import android.renderscript.RenderScript;
import android.renderscript.ScriptIntrinsicBlur;
import android.renderscript.ScriptIntrinsicColorMatrix;
import android.renderscript.Type;
import android.renderscript.Matrix4f;
import android.util.Log;
import android.widget.SeekBar;
import android.widget.TextView;

import android.graphics.BitmapFactory;

public class Blur25G extends TestBase {
    private final String TAG = "Blur25G";
    private final int MAX_RADIUS = 25;
    private float mRadius = MAX_RADIUS;

    private ScriptIntrinsicBlur mIntrinsic;

    private ScriptC_greyscale mScript;
    private Allocation mScratchPixelsAllocation1;
    private Allocation mScratchPixelsAllocation2;


    public Blur25G() {
    }

    public boolean onBar1Setup(SeekBar b, TextView t) {
        t.setText("Radius");
        b.setProgress(100);
        return true;
    }


    public void onBar1Changed(int progress) {
        mRadius = ((float)progress) / 100.0f * MAX_RADIUS;
        if (mRadius <= 0.10f) {
            mRadius = 0.10f;
        }
        mIntrinsic.setRadius(mRadius);
    }

    private Bitmap createBlurredBackground(Bitmap originalBitmap, int radius, int scaledToHeight) {
        float ratio = (float) originalBitmap.getWidth() / originalBitmap.getHeight();

        int scaledToWidth = Math.round(ratio * scaledToHeight);

        // sizedBitmap is used both as the input and output of the renderscript operation;
        // renderscript reads it, renders into its own buffer, then when the render is complete, we
        // copy it from renderscript's output buffer back into sizedBitmap and return it. this
        // prevents an extra bitmap allocation.
        Bitmap sizedBitmap;
        if (scaledToWidth == originalBitmap.getWidth()) {
            // sizedBitmap = Bitmap.createBitmap(originalBitmap); // crashes
            sizedBitmap = originalBitmap.copy(originalBitmap.getConfig(), true); // no crash
        } else {
            sizedBitmap = Bitmap.createScaledBitmap(originalBitmap, scaledToWidth,
                scaledToHeight, true);
        }

        if (radius > 0) {
            // TODO(yulingliang): Re-visit whether we have to user other ways (such as BlurMaskFilter)
            // to blur images besides renderscript when we have real hardware.
            Allocation input = Allocation.createFromBitmap(mRS, sizedBitmap,
                    Allocation.MipmapControl.MIPMAP_NONE, Allocation.USAGE_SCRIPT);
            Allocation output = Allocation.createTyped(mRS, input.getType());

            ScriptIntrinsicBlur script = ScriptIntrinsicBlur.create(mRS, Element.U8_4(mRS));
            script.setInput(input);
            script.setRadius(radius);
            script.forEach(output);

            output.copyTo(sizedBitmap);
        }
        return sizedBitmap;
    }


    public void createTest(android.content.res.Resources res) {
    }

    static Bitmap passThroughParcel(Bitmap in) {
        Parcel p = Parcel.obtain();
        in.writeToParcel(p, 0);
        p.setDataPosition(0);
        return Bitmap.CREATOR.createFromParcel(p);

    }

    public void runTest() {
        Bitmap b = BitmapFactory.decodeResource(mRS.getApplicationContext().getResources(),
                                                R.drawable.img1920x1080b);
        Log.v(TAG, "Input bitmap mutable? " + Boolean.toString(b.isMutable()));
        Bitmap c = passThroughParcel(b);
        Bitmap sized = createBlurredBackground(c, 25, b.getHeight());
    }

    public void updateBitmap(Bitmap b) {
        mOutPixelsAllocation.copyTo(b);
    }

}

