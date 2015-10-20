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

package android.renderscript.rsapt;

import javax.annotation.processing.Messager;
import java.util.ArrayList;
import java.util.List;

/**
 * Represents an Implementation of a given abstract class.
 *
 * For a specific abstract class Foo this class represents the implementation FooImpl.
 *
 * Created by gfrost on 9/29/15.
 */
class Implementation {
    private static final String IMPLEMENTATION_SUFFIX = "Impl";
    private String packageName;
    private String docComment;
    private String abstractName;
    private String implementationName;
    private String fullAbstractName;
    private String fullImplementationName;
    private List<Method> methods = new ArrayList<Method>();
    private String scriptCName;

    public Implementation(String docComment, String packageName, String abstractName, String scriptCName) {
        this.docComment = docComment;
        this.packageName = packageName;
        this.abstractName = abstractName;
        this.implementationName = abstractName + IMPLEMENTATION_SUFFIX;
        this.fullAbstractName = packageName + "." + abstractName;
        this.fullImplementationName = packageName + "." + implementationName;
        this.scriptCName = scriptCName;
    }

    public boolean validate(Messager messager) {
        for (Method method : methods) {
            if (!method.validate(messager)) {
                return false;
            }
        }
        return true;
    }

    public void add(Method method) {
        methods.add(method);
    }

    String getFullImplementationName() {
        return fullImplementationName;
    }

    String getFullAbstractName() {
        return fullAbstractName;
    }

    String getScriptCName() {
        return scriptCName;
    }

    /**
     * Build the source for this Implementation.
     *
     * So given an abstract class 'Foo' and a reflected ScriptC_Foo the generated implementation would look like
     *
     * <code>
          package mypackage;
          import android.renderscript.Allocation;
          import android.renderscript.Element;
          import android.renderscript.RenderScript;
          import android.graphics.Bitmap;

          class FooImpl extends Foo{
             private final mypackage.ScriptC_Foo mInstance;
             private final RenderScript mRs;
             public PointerChaser2Impl(RenderScript rs){
                mRs=rs;
                mInstance=new mypackage.ScriptC_Foo(mRs);
            }

          // Wrapped methods will appear here

          }
     * </code>
     * @param codeBuilder
     * @return
     */

    public CodeBuilder add(CodeBuilder codeBuilder) {
        // Only write the package if we are NOT in the default package.
        if (packageName != null && !packageName.equals("")) {
            codeBuilder.packageKeyword().packageName(packageName).semicolon().nl();
        }

        codeBuilder.importKeyword().renderscriptPackageName().dot().allocationType().semicolon().nl();
        codeBuilder.importKeyword().renderscriptPackageName().dot().elementType().semicolon().nl();
        codeBuilder.importKeyword().renderscriptPackageName().dot().renderScriptType().semicolon().nl();
        codeBuilder.importKeyword().graphicsPackageName().dot().bitmapType().semicolon().nl();

        codeBuilder.javadoc(docComment);

        codeBuilder.publicKeyword().classKeyword().append(implementationName).space().extendsKeyword().append(abstractName).obrace().in().nl();
        codeBuilder.privateKeyword().finalKeyword().append(getScriptCName()).space().instanceField().semicolon().nl();
        codeBuilder.privateKeyword().finalKeyword().renderScriptType().space().rsField().semicolon().nl();
        codeBuilder.publicKeyword().append(implementationName).oparen().renderScriptType().space().rsParameter().cparen().obrace().in().nl();
        codeBuilder.rsField().equal().rsParameter().semicolon().nl();
        codeBuilder.instanceField().equal().newKeyword().append(getScriptCName()).oparen().rsField().cparen().semicolon().nl();
        codeBuilder.out().cbrace().nl();
        for (Method method : methods) {
            codeBuilder.method(method).nl();
        }
        codeBuilder.out().cbrace().nl();
        return codeBuilder;
    }
}
