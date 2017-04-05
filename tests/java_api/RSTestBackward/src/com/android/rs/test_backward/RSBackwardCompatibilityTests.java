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

import org.junit.Assert;
import org.junit.Test;
import org.junit.runner.RunWith;
import org.junit.runners.Parameterized;
import org.junit.runners.Parameterized.Parameter;
import org.junit.runners.Parameterized.Parameters;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.Map;


/**
 * RSTestBackward, functional test for platform RenderScript APIs.
 * To run the test, please use command
 *
 * adb shell am instrument -w com.android.rs.test_backward/android.support.test.runner.AndroidJUnitRunner
 *
 */
@RunWith(Parameterized.class)
public class RSBackwardCompatibilityTests {
    private static final String TAG = "RSBackwardCompatibilityTests";

    /**
      * Returns a list of all subclasses of UnitTest and the corresponding API version
      */
    private static Map<Class<? extends UnitTest>, Integer> getUnitTestClasses() {
        Map<Class<? extends UnitTest>, Integer> ret = new HashMap<>();

        // The following were determined by looking at klp-release, mnc-release, etc.
        // and looking at files in the RsTest directory

        ret.put(UT_alloc.class, 19);
        ret.put(UT_array_alloc.class, 19);
        ret.put(UT_array_init.class, 19);
        ret.put(UT_atomic.class, 19);
        ret.put(UT_bug_char.class, 19);
        ret.put(UT_check_dims.class, 19);
        ret.put(UT_clamp.class, 19);
        ret.put(UT_clamp_relaxed.class, 19);
        ret.put(UT_constant.class, 19);
        ret.put(UT_convert.class, 19);
        ret.put(UT_convert_relaxed.class, 19);
        ret.put(UT_copy_test.class, 19);
        ret.put(UT_element.class, 19);
        ret.put(UT_foreach_bounds.class, 19);
        ret.put(UT_foreach.class, 19);
        ret.put(UT_fp_mad.class, 19);
        ret.put(UT_int4.class, 19);
        ret.put(UT_kernel.class, 19);
        ret.put(UT_kernel_struct.class, 19);
        ret.put(UT_math_agree.class, 19);
        ret.put(UT_math_conformance.class, 19);
        ret.put(UT_math.class, 19);
        // ret.put(UT_mesh.class, 19); // removed in 21
        ret.put(UT_min.class, 19);
        ret.put(UT_noroot.class, 19);
        ret.put(UT_primitives.class, 19);
        // ret.put(UT_program_raster.class, 19); // removed in 21
        // ret.put(UT_program_store.class, 19); // removed in 21
        ret.put(UT_refcount.class, 19);
        ret.put(UT_rsdebug.class, 19);
        ret.put(UT_rstime.class, 19);
        ret.put(UT_rstypes.class, 19);
        ret.put(UT_sampler.class, 19);
        ret.put(UT_static_globals.class, 19);
        ret.put(UT_struct.class, 19);
        ret.put(UT_unsigned.class, 19);
        ret.put(UT_vector.class, 19);

        ret.put(UT_ctxt_default.class, 23);
        ret.put(UT_foreach_multi.class, 23);
        ret.put(UT_kernel2d.class, 23);
        ret.put(UT_kernel2d_oldstyle.class, 23);
        ret.put(UT_kernel3d.class, 23);
        ret.put(UT_script_group2_gatherscatter.class, 23);
        ret.put(UT_script_group2_nochain.class, 23);
        ret.put(UT_script_group2_pointwise.class, 23);

        ret.put(UT_fp16_globals.class, 24);
        ret.put(UT_fp16.class, 24);
        ret.put(UT_math_fp16.class, 24);
        ret.put(UT_reduce_backward.class, 24);
        ret.put(UT_reduce.class, 24);
        ret.put(UT_script_group2_float.class, 24);
        ret.put(UT_single_source_alloc.class, 24);
        ret.put(UT_single_source_ref_count.class, 24);
        ret.put(UT_single_source_script.class, 24);
        ret.put(UT_small_struct.class, 24);

        ret.put(UT_bitfield.class, 26);
        ret.put(UT_small_struct_2.class, 26);
        ret.put(UT_struct_field.class, 26);
        ret.put(UT_struct_field_simple.class, 26);

        return ret;
    }

    /**
      * Returns the list of subclasses of UnitTest to run.
      *
      * Filters out any tests with API version greater than current API version.
      */
    @Parameters(name = "{0}")
    public static Iterable<?> getParams() throws Exception {
        int thisApiVersion = android.os.Build.VERSION.SDK_INT;

        ArrayList<Class<? extends UnitTest>> validUnitTests = new ArrayList<>();

        Map<Class<? extends UnitTest>, Integer> allUnitTests = getUnitTestClasses();
        for (Map.Entry<Class<? extends UnitTest>, Integer> entry : allUnitTests.entrySet()) {
            int testApiVersion = entry.getValue();
            // Only add test if test API version is not greater than build API version.
            if (testApiVersion <= thisApiVersion) {
                validUnitTests.add(entry.getKey());
            }
        }

        return validUnitTests;
    }

    @Parameter(0)
    public Class<? extends com.android.rs.unit_test.UnitTest> mTestClass;

    @Test
    @MediumTest
    public void testRSUnitTest() throws Exception {
        Context ctx = InstrumentationRegistry.getTargetContext();
        UnitTest test = mTestClass.getDeclaredConstructor(Context.class).newInstance(ctx);
        test.runTest();
        Assert.assertTrue(test.getSuccess());
    }
}
