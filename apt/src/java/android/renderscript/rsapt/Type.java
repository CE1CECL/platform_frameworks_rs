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

import java.util.Arrays;
import java.util.Collections;
import java.util.HashSet;
import java.util.Set;

/**
 * Class for holding type information for the types we allow in wrapable or delegatable methods.
 *
 * Only a subset of Java types are allowed when creating implementation wrappers for RenderScript reflected
 * classes.
 *
 * The following are acceptable return types for 'trivially wrapable methods'
 *      byte[], float[], int[], short[], double[], long[],
 *      android.graphics.Bitmap
 *
 * The following are acceptable parameter types for 'trivially wrapable methods'
 *      byte, float, int, short, double, long,
 *      android.renderscript.Byte[234], android.renderscript.Float[234], android.renderscript.Int[234]
 *      android.renderscript.Short[234], android.renderscript.Double[234], android.renderscript.Long[234]
 *      byte[], float[], int[], short[], double[], long[],
 *      android.graphics.Bitmap
 *
 * The following are acceptable parameter types for 'delegatable methods'
 *      byte, float, int, short, double, long,
 *      android.renderscript.Byte[234], android.renderscript.Float[234], android.renderscript.Int[234]
 *      android.renderscript.Short[234], android.renderscript.Double[234], android.renderscript.Long[234]
 *      android.renderscript.Allocation,
 *      android.graphics.Bitmap
 *
 * Delegatable methods must have a void return type
 */
class Type {
    private static final Set<String> setOfRSDeclaredTypes = Collections.unmodifiableSet(new HashSet(Arrays.asList(
            "android.renderscript.Allocation",
            "android.graphics.Bitmap"
    )));

    private static final Set<String> setOfRSPrimitiveTypes = Collections.unmodifiableSet(new HashSet(Arrays.asList(
            "byte",
            "float",
            "int",
            "short",
            "double",
            "long"
    )));

    private static final Set<String> setOfRSVectorTypes = Collections.unmodifiableSet(new HashSet(Arrays.asList(
            "android.renderscript.Byte2",
            "android.renderscript.Byte3",
            "android.renderscript.Byte4",
            "android.renderscript.Float2",
            "android.renderscript.Float3",
            "android.renderscript.Float4",
            "android.renderscript.Int2",
            "android.renderscript.Int3",
            "android.renderscript.Int4",
            "android.renderscript.Short2",
            "android.renderscript.Short3",
            "android.renderscript.Short4",
            "android.renderscript.Double2",
            "android.renderscript.Double3",
            "android.renderscript.Double4",
            "android.renderscript.Long2",
            "android.renderscript.Long3",
            "android.renderscript.Long4"
    )));
    private static final Set<String> setOfRSPrimitiveArrayTypes = Collections.unmodifiableSet(new HashSet(Arrays.asList(
            "byte[]",
            "float[]",
            "int[]",
            "short[]",
            "double[]",
            "long[]"
    )));


    private String mTypeName;

    public Type(String typeName) {
        mTypeName = typeName;
    }

    public String getTypeName() {
        return mTypeName;
    }

    public CodeBuilder add(CodeBuilder codeBuilder) {
        codeBuilder.append(mTypeName);
        return codeBuilder;
    }

    public boolean isVectorType() {
        return setOfRSVectorTypes.contains(mTypeName);
    }

    public boolean isPrimitiveType() {
        return setOfRSPrimitiveTypes.contains(mTypeName);
    }

    public boolean isPrimitiveArrayType() {
        return setOfRSPrimitiveArrayTypes.contains(mTypeName);
    }

    public boolean isDeclaredType() {
        return setOfRSDeclaredTypes.contains(mTypeName);
    }

    public boolean isValidReturnType() {
        return isPrimitiveArrayType() || isBitmap() || isVoid();
    }

    public boolean isValidParameterType() {
        return isPrimitiveType() || isPrimitiveArrayType() || isDeclaredType() || isVectorType();
    }

    public boolean isVoid() {
        return mTypeName.equals("void");
    }

    public boolean isBitmap() {
        return mTypeName.equals("android.graphics.Bitmap");
    }

    public boolean isAllocation() {
        return mTypeName.equals("android.renderscript.Allocation");
    }

    public Type getArrayElementType() {
        int braceIndex = mTypeName.indexOf('[');
        if (braceIndex > 0) {
            return new Type(mTypeName.substring(0, braceIndex));
        }
        return this;
    }

    /**
     * When creating Allocations we need the ELEMENT name mappings for given types.
     *
     * For example to create an Allocation of int[] we need to create an Element.I32.
     *
     * @return the 'Element Mnemonic' for this type or null if there is no such mnemonic.
     */

    public String getElementMnemonic() {
        if (mTypeName.equals("byte[]")) {
            return "I08";
        } else if (mTypeName.equals("char[]")) {
            return "U16";
        } else if (mTypeName.equals("short[]")) {
            return "I16";
        } else if (mTypeName.equals("int[]")) {
            return "I32";
        } else if (mTypeName.equals("float[]")) {
            return "F32";
        } else if (mTypeName.equals("double[]")) {
            return "F64";
        } else if (mTypeName.equals("long[]")) {
            return "I64";
        }
        return null;
    }
}
