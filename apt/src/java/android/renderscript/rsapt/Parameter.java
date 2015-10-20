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
 * A representation of a Parameter used when creating an implementation method.
 *
 * Parameter extends Type but adds the parameter name.
 */
class Parameter extends Type {
    String mParameterName;

    public Parameter(String typeName, String parameterName) {
        super(typeName);
        this.mParameterName = parameterName;
    }

    public String getParameterName() {
        return mParameterName;
    }

    public CodeBuilder add(CodeBuilder codeBuilder) {
        codeBuilder.name(getTypeName()).space().append(getParameterName());
        return codeBuilder;
    }
}
