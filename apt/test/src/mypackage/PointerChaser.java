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
import android.graphics.Bitmap;
import android.renderscript.Allocation;
import android.renderscript.C99RenderScript;
import android.renderscript.RedirectTo;

interface PointerChaser{
   public abstract int[] getRanks(int[] in);
   public abstract void getRanks(Allocation in, Allocation out);
}

/**
     Here is the algorithm comment.
*/
@C99RenderScript(ScriptC_PointerChaser.class)
abstract class PointerChaser1 implements PointerChaser{
   /**
     Here is a comment for trivially mappable getRanks.
   */
   @RedirectTo("getRanks1")
   public abstract int[] getRanks(int[] in);
   /**
     Here is a comment for delegateable getRanks.
   */
   @RedirectTo("getRanks1")
   public abstract void getRanks(Allocation in, Allocation out);
}

/**
     Here is the algorithm comment.
*/
@C99RenderScript(ScriptC_PointerChaser.class)
abstract class PointerChaser2 implements PointerChaser{
   /**
     Here is a comment for trivially mappable getRanks.
   */
   @RedirectTo("getRanks2")
   public abstract int[] getRanks(int[] in);
   /**
     Here is a comment for delegateable getRanks.
   */
   @RedirectTo("getRanks2")
   public abstract void getRanks(Allocation in, Allocation out);
}
