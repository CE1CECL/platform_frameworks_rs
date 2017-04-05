/*
 * Copyright (C) 2016 The Android Open Source Project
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

package com.android.rs.test_backward;

import com.android.rs.unit_test.*;

import android.content.Context;
import android.support.test.InstrumentationRegistry;
import android.support.test.filters.MediumTest;
import android.util.Log;

import org.junit.Assert;
import org.junit.Before;
import org.junit.Test;
import org.junit.runner.RunWith;
import org.junit.runners.Parameterized;
import org.junit.runners.Parameterized.Parameter;
import org.junit.runners.Parameterized.Parameters;
import org.junit.runners.Parameterized.UseParametersRunnerFactory;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.Map;


/**
 * RsTest, functional test for platform RenderScript APIs.
 * To run the test, please use command
 *
 * adb shell am instrument -w com.android.rs.test_backward/android.support.test.runner.AndroidJUnitRunner
 *
 */
@RunWith(Parameterized.class)
public class RSContinuousTest {
    private static final String TAG = "RSContinuousTest";

    private static Map<Class<? extends UnitTest>, Integer> getUnitTestClasses() {
        Map<Class<? extends UnitTest>, Integer> ret = new HashMap<>();

        ret.put(UT_alloc.class, 19);
        ret.put(UT_array_alloc.class, 19);
        ret.put(UT_array_init.class, 19);
        ret.put(UT_atomic.class, 19);
        ret.put(UT_bitfield.class, 19);
        ret.put(UT_bug_char.class, 19);
        ret.put(UT_check_dims.class, 21);
        ret.put(UT_clamp.class, 21);
        ret.put(UT_clamp_relaxed.class, 21);
        ret.put(UT_constant.class, 21);
        ret.put(UT_convert.class, 21);
        ret.put(UT_convert_relaxed.class, 21);
        ret.put(UT_copy_test.class, 21);
        ret.put(UT_ctxt_default.class, 21);
        ret.put(UT_element.class, 21);
        ret.put(UT_foreach_bounds.class, 21);
        ret.put(UT_foreach.class, 22);
        ret.put(UT_foreach_multi.class, 22);
        ret.put(UT_fp16_globals.class, 22);
        ret.put(UT_fp16.class, 22);
        ret.put(UT_fp_mad.class, 22);
        ret.put(UT_int4.class, 22);
        ret.put(UT_kernel2d.class, 22);
        ret.put(UT_kernel2d_oldstyle.class, 22);
        ret.put(UT_kernel3d.class, 22);
        ret.put(UT_kernel.class, 22);
        ret.put(UT_kernel_struct.class, 22);
        ret.put(UT_math_agree.class, 23);
        ret.put(UT_math_conformance.class, 23);
        ret.put(UT_math_fp16.class, 23);
        ret.put(UT_math.class, 23);
        ret.put(UT_min.class, 23);
        ret.put(UT_noroot.class, 23);
        ret.put(UT_primitives.class, 23);
        ret.put(UT_reduce_backward.class, 23);
        ret.put(UT_reduce.class, 23);
        ret.put(UT_refcount.class, 23);
        ret.put(UT_rsdebug.class, 23);
        ret.put(UT_rstime.class, 23);
        ret.put(UT_rstypes.class, 23);
        ret.put(UT_sampler.class, 24);
        ret.put(UT_script_group2_float.class, 24);
        ret.put(UT_script_group2_gatherscatter.class, 24);
        ret.put(UT_script_group2_nochain.class, 24);
        ret.put(UT_script_group2_pointwise.class, 24);
        ret.put(UT_single_source_alloc.class, 24);
        ret.put(UT_single_source_ref_count.class, 24);
        ret.put(UT_single_source_script.class, 24);
        ret.put(UT_small_struct_2.class, 24);
        ret.put(UT_small_struct.class, 25);
        ret.put(UT_static_globals.class, 25);
        ret.put(UT_struct_field.class, 25);
        ret.put(UT_struct_field_simple.class, 25);
        ret.put(UT_struct.class, 25);
        ret.put(UT_unsigned.class, 25);
        ret.put(UT_vector.class, 25);

        return ret;
    }

    @Parameters(name = "{0}")
    public static Iterable<?> getParams() throws Exception {
        int thisApiVersion = android.os.Build.VERSION.SDK_INT;

        ArrayList<Class<? extends UnitTest>> unitTests = new ArrayList<>();

        for (Map.Entry<Class<? extends UnitTest>, Integer> entry : getUnitTestClasses().entrySet()) {
            int testApiVersion = entry.getValue();
            // Add all tests with an API version less than the build's API version
            if (testApiVersion <= thisApiVersion) {
                unitTests.add(entry.getKey());
            }
        }

        return unitTests;
    }

    @Parameter(0)
    public Class<? extends com.android.rs.unit_test.UnitTest> mTestClass;

    @Test
    @MediumTest
    public void testRSUnitTest() throws Exception {
        Context ctx = InstrumentationRegistry.getTargetContext();
        UnitTest test = mTestClass.getDeclaredConstructor(Context.class)
            .newInstance(ctx);
        test.runTest();
        Assert.assertTrue(test.getSuccess());
    }
}
