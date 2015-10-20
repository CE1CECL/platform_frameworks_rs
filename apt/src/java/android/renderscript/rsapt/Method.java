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
import javax.tools.Diagnostic;
import java.util.ArrayList;
import java.util.List;
import java.util.Set;

/**
 * A representation of a delegatable or trivially mappable method within an implementation.
 *
 */
class Method {
    private final String mJavaDoc;
    private final String mMethodName;
    private final String mRedirectName;
    private final List<Parameter> mParameters = new ArrayList<Parameter>();
    private final Set<String> mModifiers;
    private final Type mReturnType;

    /**
     * Create a Method representation.
     *
     * @param javaDoc The javadoc provided by the annotation processor for the 'abstract' version of this method.
     * @param methodName The name of this method
     * @param redirectName The name of the method that this methods should delegate to, provided by @RedirectTo
     * @param returnType The return type of the method
     * @param modifiers A set of String modifiers for this method.  'abstract' will have been removed.
     */

    public Method(String javaDoc, String methodName, String redirectName, Type returnType, Set<String> modifiers) {
        mJavaDoc = javaDoc;
        mMethodName = methodName;
        mRedirectName = redirectName;
        mReturnType = returnType;
        mModifiers = modifiers;

    }

    public void add(Parameter p) {
        mParameters.add(p);
    }

    public boolean validate(Messager messager) {
        if (!mReturnType.isValidReturnType()) {
            messager.printMessage(Diagnostic.Kind.NOTE, "Return returnType");
            return false;
        }
        for (Parameter parameter : mParameters) {
            if (!parameter.isValidParameterType()) {
                messager.printMessage(Diagnostic.Kind.NOTE, "Parameter " + parameter.mParameterName);
                return false;
            }
        }
        return true;
    }


    public CodeBuilder declaration(CodeBuilder codeBuilder) {
        codeBuilder.javadoc(mJavaDoc);

        codeBuilder.overrideAnnotation();
        for (String m : mModifiers) {
            codeBuilder.modifier(m);
        }
        codeBuilder.type(mReturnType).space().append(mMethodName).oparen();
        boolean comma = false;
        for (Parameter parameter : mParameters) {
            comma = codeBuilder.comma(comma);
            codeBuilder.parameter(parameter);
        }
        codeBuilder.cparen();
        return codeBuilder;
    }

    public CodeBuilder delegateBody(CodeBuilder codeBuilder) {
        codeBuilder.instanceField().dot().append("invoke_").append(mRedirectName).oparen();
        boolean comma = false;
        for (Parameter parameter : mParameters) {
            comma = codeBuilder.comma(comma);
            codeBuilder.append(parameter.mParameterName);
        }
        codeBuilder.cparen().semicolon().nl();
        return codeBuilder;
    }

    public CodeBuilder triviallyWrappableBody(CodeBuilder codeBuilder) {
        // we pass through all the args creating the Allocations for bitmaps or arrays
        String lastArrayName = null;
        String lastBitmapName = null;
        for (Parameter p : mParameters) {
            if (p.isPrimitiveArrayType()) {
                codeBuilder.allocationType().space().allocName(p.mParameterName).equal().allocationType("createSized").oparen()
                        .rsField().comma()
                        .elementType().dot().elementMnemonic(p).oparen().rsField().cparen().comma()
                        .arrayLen(p.mParameterName).comma()
                        .allocationType().dot().append("USAGE_SCRIPT").cparen()
                        .semicolon().nl();

                codeBuilder.allocName(p.mParameterName).dot().append("copyFrom").oparen().name(p.mParameterName).cparen().semicolon().nl();
                lastArrayName = p.mParameterName;
            } else if (p.isBitmap()) {
                codeBuilder.allocationType().space().allocName(p.mParameterName).equal().allocationType("createFromBitmap").oparen()
                        .rsField().comma()
                        .name(p.mParameterName).cparen()
                        .semicolon().nl();
                codeBuilder.allocName(p.mParameterName).dot().append("copyFrom").oparen().name(p.mParameterName).cparen().semicolon().nl();
                lastBitmapName = p.mParameterName;
            }
        }

        if (mReturnType.isBitmap()) {
            codeBuilder.bitmapType().space().returnValue().append("=").bitmapType("createBitmap").oparen()
                    .name(lastBitmapName).dot().append("getWidth").oparen().cparen().comma()
                    .name(lastBitmapName).dot().append("getHeight").oparen().cparen().comma()
                    .name(lastBitmapName).dot().append("getConfig").oparen().cparen().cparen().semicolon().nl();

            codeBuilder.allocationType().space().returnAlloc().append("=").allocationType("createFromBitmap").oparen()
                    .rsField().comma()
                    .returnValue().cparen()
                    .semicolon().nl();
        } else {
            codeBuilder.type(mReturnType).space().returnValue().equal().newKeyword().arrayElementType(mReturnType).osbrace().arrayLen(lastArrayName).csbrace().semicolon().nl();
            codeBuilder.allocationType().space().returnAlloc().equal().allocationType("createSized").oparen()
                    .rsField().comma()
                    .elementType().dot().elementMnemonic(mReturnType).oparen().rsField().cparen().comma()
                    .arrayLen(lastArrayName).comma()
                    .allocationType("USAGE_SCRIPT").cparen()
                    .semicolon().nl();
        }
        // Create the delegation call
        codeBuilder.instanceField().dot().append("invoke_").append(mRedirectName).oparen();
        boolean comma = false;
        for (Parameter p : mParameters) {
            comma = codeBuilder.comma(comma);
            if (p.isPrimitiveArrayType() || p.isBitmap()) {
                codeBuilder.allocName(p.mParameterName);
            } else {
                codeBuilder.name(p.mParameterName);
            }
        }
        codeBuilder.comma().returnAlloc();
        codeBuilder.cparen().semicolon().nl();


        codeBuilder.returnAlloc().dot().append("copyTo").oparen().returnValue().cparen().semicolon().nl();
        codeBuilder.returnKeyword().returnValue().semicolon().nl();

        return codeBuilder;

    }

    public CodeBuilder add(CodeBuilder codeBuilder) {
        declaration(codeBuilder).obrace().in().nl();

        if (isDelegatable()) {
            delegateBody(codeBuilder);
        } else {
            triviallyWrappableBody(codeBuilder);

        }
        codeBuilder.out().cbrace().nl();
        return codeBuilder;
    }

    /**
     * Determine if this method is Delegatable.
     *
     * A method id delegatable if it's return is void, and if none of it's args/parameters are arrays.
     *
     * @return true if delegatable.
     */

    private boolean isDelegatable() {
        boolean returnValue = false;
        if (mReturnType.isVoid()) {
            returnValue = true;
            for (Parameter p : mParameters) {
                if (p.isPrimitiveArrayType()) {
                    returnValue = false;
                    break;
                }
            }
        } else {
            returnValue = false;
        }
        return returnValue;
    }
}
