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

/**
 * A fluent style builder for generating Java source.
 *
 * CodeBuilder uses fluent API's so that code can be built efficiently.
 *
 * For example
 * <code>
 *     CodeBuilder cb = new CodeBuilder();
 *     cb.publicKeyword().classKeyword().append("foo").obrace().in().nl();
 *     cb.out().cbrace().nl();
 * </code>
 *
 * Will create
 * <code>
 *     public class Foo{
 *
 *     }
 * </code>
 */
public class CodeBuilder {
    private final StringBuilder sb = new StringBuilder();
    private int indent = 0;
    private boolean needIndent = false;

    @Override
    public String toString() {
        return sb.toString();
    }

    public CodeBuilder append(String s) {
        if (needIndent) {
            for (int i = 0; i < indent; i++) {
                sb.append("   ");
            }
            needIndent = false;
        }
        sb.append(s);
        return this;
    }

    public CodeBuilder nl() {
        sb.append("\n");
        needIndent = true;
        return this;
    }

    public CodeBuilder modifier(String m) {
        return append(m).space();
    }

    public CodeBuilder method(Method m) {
        return m.add(this);
    }

    public CodeBuilder add(Implementation i) {
        return i.add(this);
    }

    public CodeBuilder type(Type type) {
        return type.add(this);
    }

    public CodeBuilder name(String name) {
        return append(name);
    }

    public CodeBuilder allocName(String name) {
        return append(name + "Alloc");
    }

    public CodeBuilder parameter(Parameter parameter) {
        return parameter.add(this);
    }


    public CodeBuilder packageKeyword() {
        return append("package").space();
    }

    public CodeBuilder importKeyword() {
        return append("import").space();
    }

    public CodeBuilder packageName(String packageName) {
        return append(packageName);
    }

    public CodeBuilder renderscriptPackageName() {
        return packageName("android.renderscript");
    }

    public CodeBuilder graphicsPackageName() {
        return packageName("android.graphics");
    }

    public CodeBuilder classKeyword() {
        return append("class").space();
    }

    public CodeBuilder extendsKeyword() {
        return append("extends").space();
    }

    public CodeBuilder overrideAnnotation() {
        return append("@Override").nl();
    }

    public CodeBuilder publicKeyword() {
        return modifier("public");
    }

    public CodeBuilder abstractKeyword() {
        return modifier("abstract");
    }

    public CodeBuilder privateKeyword() {
        return modifier("private");
    }

    public CodeBuilder finalKeyword() {
        return modifier("final");
    }

    public CodeBuilder newKeyword() {
        return append("new").space();
    }

    public CodeBuilder returnKeyword() {
        return append("return").space();
    }

    public CodeBuilder equal() {
        return append("=");
    }

    public CodeBuilder space() {
        return append(" ");
    }

    public CodeBuilder oparen() {
        return append("(");
    }

    public CodeBuilder cparen() {
        return append(")");
    }

    public CodeBuilder obrace() {
        return append("{");
    }

    public CodeBuilder cbrace() {
        return append("}");
    }

    public CodeBuilder osbrace() {
        return append("[");
    }

    public CodeBuilder csbrace() {
        return append("]");
    }

    public CodeBuilder semicolon() {
        return append(";");
    }

    public CodeBuilder dot() {
        return append(".");
    }

    public CodeBuilder in() {
        indent++;
        return this;
    }

    public CodeBuilder out() {
        indent--;
        return this;
    }

    public CodeBuilder javadoc(String comment) {
        if (comment != null && !comment.equals("")) {
            nl().nl();
            int oindent = indent;
            indent = 0;
            append("/**").nl().append(comment).append("*/");
            indent = oindent;
        }
        return nl();
    }

    public CodeBuilder comma() {
        return append(",").space();
    }

    public boolean comma(boolean value) {
        if (value) {
            append(",").space();
        }
        return true;
    }

    public CodeBuilder returnAlloc() {
        return append("returnAlloc");
    }

    public CodeBuilder returnValue() {
        return append("returnValue");
    }


    public CodeBuilder allocationType() {
        return append("Allocation");
    }

    public CodeBuilder renderScriptType() {
        return append("RenderScript");
    }

    public CodeBuilder rsField() {
        return append("mRs");
    }

    public CodeBuilder rsParameter() {
        return append("rs");
    }

    public CodeBuilder instanceField() {
        return append("mInstance");
    }

    public CodeBuilder allocationType(String fieldOrMethod) {
        return allocationType().dot().append(fieldOrMethod);
    }

    public CodeBuilder bitmapType() {
        return append("Bitmap");
    }

    public CodeBuilder bitmapType(String fieldOrMethod) {
        return bitmapType().dot().append(fieldOrMethod);
    }

    public CodeBuilder elementType() {
        return append("Element");
    }

    public CodeBuilder arrayLen(String arrayName) {
        return name(arrayName).append(".").append("length");
    }

    public CodeBuilder elementMnemonic(Type type) {
        return append(type.getElementMnemonic());
    }

    public CodeBuilder arrayElementType(Type type) {
        return type(type.getArrayElementType());
    }


}
