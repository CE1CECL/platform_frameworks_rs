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

package com.android.rs.test;

import android.content.Context;
import android.test.suitebuilder.annotation.MediumTest;
import android.support.test.rule.ActivityTestRule;

import org.junit.Assert;
import org.junit.Rule;
import org.junit.Test;

/**
 * RsTest, functional test for platform RenderScript APIs.
 * To run the test, please use command
 *
 * adb shell am instrument -w com.android.rs.test/android.support.test.runner.AndroidJUnitRunner
 *
 */
public class RSInstrumentationTest {
    @Rule
    public ActivityTestRule<RsStubActivity> mActivityRule = new ActivityTestRule(RsStubActivity.class);


    @Test
    @MediumTest
    public void test_UT_alloc() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_alloc test = new UT_alloc(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_array_alloc() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_array_alloc test = new UT_array_alloc(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_array_init() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_array_init test = new UT_array_init(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_atomic() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_atomic test = new UT_atomic(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_bug_char() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_bug_char test = new UT_bug_char(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_check_dims() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_check_dims test = new UT_check_dims(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_clamp() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_clamp test = new UT_clamp(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_clamp_relaxed() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_clamp_relaxed test = new UT_clamp_relaxed(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_constant() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_constant test = new UT_constant(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_convert() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_convert test = new UT_convert(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_convert_relaxed() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_convert_relaxed test = new UT_convert_relaxed(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_copy_test() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_copy_test test = new UT_copy_test(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_ctxt_default() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_ctxt_default test = new UT_ctxt_default(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_element() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_element test = new UT_element(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_foreach() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_foreach test = new UT_foreach(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_foreach_bounds() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_foreach_bounds test = new UT_foreach_bounds(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_foreach_multi() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_foreach_multi test = new UT_foreach_multi(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_fp16() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_fp16 test = new UT_fp16(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_fp16_globals() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_fp16_globals test = new UT_fp16_globals(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_fp_mad() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_fp_mad test = new UT_fp_mad(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_int4() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_int4 test = new UT_int4(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_kernel() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_kernel test = new UT_kernel(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_kernel2d() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_kernel2d test = new UT_kernel2d(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_kernel2d_oldstyle() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_kernel2d_oldstyle test = new UT_kernel2d_oldstyle(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_kernel3d() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_kernel3d test = new UT_kernel3d(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_kernel_struct() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_kernel_struct test = new UT_kernel_struct(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_math() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_math test = new UT_math(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_math_agree() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_math_agree test = new UT_math_agree(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_math_conformance() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_math_conformance test = new UT_math_conformance(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_math_fp16() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_math_fp16 test = new UT_math_fp16(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_min() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_min test = new UT_min(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_noroot() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_noroot test = new UT_noroot(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_primitives() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_primitives test = new UT_primitives(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_reduce() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_reduce test = new UT_reduce(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_reduce_backward() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_reduce_backward test = new UT_reduce_backward(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_refcount() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_refcount test = new UT_refcount(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_rsdebug() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_rsdebug test = new UT_rsdebug(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_rstime() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_rstime test = new UT_rstime(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_rstypes() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_rstypes test = new UT_rstypes(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_sampler() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_sampler test = new UT_sampler(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_script_group2_float() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_script_group2_float test = new UT_script_group2_float(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_script_group2_gatherscatter() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_script_group2_gatherscatter test = new UT_script_group2_gatherscatter(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_script_group2_nochain() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_script_group2_nochain test = new UT_script_group2_nochain(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_script_group2_pointwise() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_script_group2_pointwise test = new UT_script_group2_pointwise(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_single_source_alloc() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_single_source_alloc test = new UT_single_source_alloc(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_single_source_ref_count() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_single_source_ref_count test = new UT_single_source_ref_count(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_single_source_script() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_single_source_script test = new UT_single_source_script(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_small_struct() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_small_struct test = new UT_small_struct(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_static_globals() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_static_globals test = new UT_static_globals(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_struct() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_struct test = new UT_struct(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_unsigned() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_unsigned test = new UT_unsigned(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }

    @Test
    @MediumTest
    public void test_UT_vector() {
        Context stubContext = mActivityRule.getActivity().getApplication().getApplicationContext();
        UT_vector test = new UT_vector(null, stubContext);
        test.run();
        Assert.assertTrue(test.getResult() == UnitTest.TEST_PASSED);
    }
}
