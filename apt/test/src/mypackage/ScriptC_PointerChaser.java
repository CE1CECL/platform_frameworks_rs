/*
 * Copyright (C) 2015 The Android Open Source Project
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

package mypackage;
import android.renderscript.RenderScript;
import android.renderscript.Allocation;

public class ScriptC_PointerChaser{
   public ScriptC_PointerChaser(RenderScript rs){
       System.out.println("inside constructor of ScriptC_PointerChaser()");
   }
   public void invoke_getRanks1(Allocation in, Allocation out){
       System.out.println("inside ScriptC_PointerChaser::getRanks1()");
   }
   public void invoke_getRanks2(Allocation in, Allocation out){
       System.out.println("inside ScriptC_PointerChaser::getRanks2()");
   }
   public void invoke_blur(Allocation in, Allocation out){
   }
}
