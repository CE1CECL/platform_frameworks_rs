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

import javax.lang.model.element.AnnotationMirror;
import javax.lang.model.element.AnnotationValue;
import javax.lang.model.element.Element;
import javax.lang.model.element.ExecutableElement;
import java.util.Map;

/**
 * A collection of static utility functions for dealing with APT's mirror types.
 */
public class AnnotationHelper {
    /**
     * Get the String value of the Annotation (matching 'annotationName') for the given element.
     *
     * @param element         The element we wish to query.
     * @param annotationName  the mParameterName of the annotation.
     * @param typeElementName the mParameterName of the type element we wish to query
     * @return a String representation of the named type element of the the named annotation.
     */
    static String getAnnotationValue(Element element, String annotationName, String typeElementName) {
        for (AnnotationMirror annotationMirror : element.getAnnotationMirrors()) {
            if (annotationMirror.getAnnotationType().toString().equals(annotationName)) {
                for (Map.Entry<? extends ExecutableElement, ? extends AnnotationValue> entry : annotationMirror.getElementValues().entrySet()) {
                    if (entry.getKey().getSimpleName().toString().equals(typeElementName)) {
                        return entry.getValue().toString();
                    }
                }
            }
        }
        return null;
    }

    /**
     * Get the String representation of the 'value' type element of the Annotation (matching 'annotationName') for the given element.
     *
     * @param element        The element we wish to query.
     * @param annotationName the mParameterName of the annotation.
     * @return a String representation of the 'value' type element of the the named annotation.
     */
    static String getAnnotationValue(Element element, String annotationName) {
        return getAnnotationValue(element, annotationName, "value");
    }

}
