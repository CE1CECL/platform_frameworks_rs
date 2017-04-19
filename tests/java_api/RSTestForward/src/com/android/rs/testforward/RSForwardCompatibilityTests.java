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

package com.android.rs.testforward;

import com.android.rs.unittest.UnitTest;

import android.content.Context;
import android.support.test.InstrumentationRegistry;
import android.support.test.filters.MediumTest;
import android.util.Log;

import org.junit.Assert;
import org.junit.Test;
import org.junit.runner.RunWith;
import org.junit.runners.Parameterized;
import org.junit.runners.Parameterized.Parameter;
import org.junit.runners.Parameterized.Parameters;


/**
 * RSTestForward, functional test for platform RenderScript APIs.
 * To run the test, please use command
 *
 * adb shell am instrument -w com.android.rs.testforward/android.support.test.runner.AndroidJUnitRunner
 *
 */
@RunWith(Parameterized.class)
public class RSForwardCompatibilityTests {
    private static final String TAG = "RSForwardCompatibilityTests";

    /**
      * Returns the list of subclasses of UnitTest to run.
      */
    @Parameters(name = "{0}")
    public static Iterable<?> getParams() throws Exception {
        return RSUtils.getProperSubclasses(UnitTest.class);
    }

    @Parameter(0)
    public Class<? extends UnitTest> mTestClass;

    @Test
    @MediumTest
    public void testRSUnitTest() throws Exception {
        Context ctx = InstrumentationRegistry.getTargetContext();
        UnitTest test = mTestClass.getDeclaredConstructor(Context.class).newInstance(ctx);
        test.runTest();
        switch (test.getResult()) {
            case UT_NOT_STARTED:
            case UT_RUNNING:
                Log.w(TAG, "unexpected unit test result: " + test.getResult().toString());
                break;
        }
        Assert.assertTrue(test.getSuccess());
    }
}
