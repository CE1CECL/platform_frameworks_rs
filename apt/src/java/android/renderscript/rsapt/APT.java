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


import javax.annotation.processing.AbstractProcessor;
import javax.annotation.processing.Filer;
import javax.annotation.processing.Messager;
import javax.annotation.processing.ProcessingEnvironment;
import javax.annotation.processing.RoundEnvironment;
import javax.lang.model.SourceVersion;
import javax.lang.model.element.Element;
import javax.lang.model.element.ElementKind;
import javax.lang.model.element.ExecutableElement;
import javax.lang.model.element.Modifier;
import javax.lang.model.element.TypeElement;
import javax.lang.model.element.VariableElement;
import javax.lang.model.util.Elements;
import javax.lang.model.util.Types;
import javax.tools.Diagnostic;
import javax.tools.JavaFileObject;
import java.io.Writer;
import java.util.Arrays;
import java.util.HashSet;
import java.util.LinkedHashSet;
import java.util.Set;

public class APT extends AbstractProcessor {
    private static final String C99RENDERSCRIPT_ANNOTATION_NAME = "android.renderscript.C99RenderScript";

    private static final String REDIRECT_ANNOTATION_NAME = "android.renderscript.RedirectTo";

    private Types typeUtils;
    private Elements elementUtils;
    private Filer filer;
    private Messager messager;

    /**
     * Initializes the processor with the processor environment.
     *
     * @param processingEnv the tool framework (javac) provides this to the processor
     */
    @Override
    public synchronized void init(ProcessingEnvironment processingEnv) {
        super.init(processingEnv);
        typeUtils = processingEnv.getTypeUtils();
        elementUtils = processingEnv.getElementUtils();
        filer = processingEnv.getFiler();
        messager = processingEnv.getMessager();
        System.out.println("in init()");
    }

    /**
     * This is how we register our interest in classes containing the C99RenderScript annotation.
     * @return a Set&lt;String&gr; containing the names of annotations we are interested in.
     */
    @Override
    public Set<String> getSupportedAnnotationTypes() {
        System.out.println("in getSupportedAnnotationTypes");
        return new HashSet<String>(Arrays.asList(new String[]{C99RENDERSCRIPT_ANNOTATION_NAME}));
    }

    /**
     * Returns the latest source version supported by this annotation processor.
     *
     * @return the latest source version supported by this annotation processor.
     */

    @Override
    public SourceVersion getSupportedSourceVersion() {
        return SourceVersion.latestSupported();
    }

    /**
     * Called by javac when it finds a @C99RenderScript annotation.
     *
     * @param annotations  the names of annotation types requested to be processed by this processor
     * @param roundEnv  environment for information about the current and prior round
     * @return true if annotations are claimed by this processor
     */
    @Override
    public boolean process(Set<? extends TypeElement> annotations, RoundEnvironment roundEnv) {
        boolean ok = true;
        try {
            if (!roundEnv.processingOver()) {
                // Iterate over the elements which have the C99RenderScript annotation
                for (Element rootElement : roundEnv.getRootElements()) {
                    // Make sure that this is an abstract class
                    if (rootElement.getKind().equals(ElementKind.CLASS) && rootElement.getModifiers().contains(Modifier.ABSTRACT)) {

                        String scriptCName = AnnotationHelper.getAnnotationValue(rootElement, C99RENDERSCRIPT_ANNOTATION_NAME);

                        // Because C99RenderScript annotation has a single 'value' component (and no default) we should never see null scriptCName
                        scriptCName = scriptCName.substring(0, scriptCName.length() - ".class".length()); // removes the .class suffix

                        String classJavaDoc = elementUtils.getDocComment(rootElement);
                        String packageName = elementUtils.getPackageOf(rootElement).getQualifiedName().toString();
                        String abstractClassName = rootElement.getSimpleName().toString();

                        Implementation implementation = new Implementation(classJavaDoc, packageName, abstractClassName, scriptCName);
                        for (Element enc : rootElement.getEnclosedElements()) {
                            if (enc.getKind().equals(ElementKind.METHOD) && enc.getModifiers().contains(Modifier.ABSTRACT)) {
                                ExecutableElement methodElement = (ExecutableElement) enc;

                                String methodJavaDoc = elementUtils.getDocComment(enc);
                                String methodName = methodElement.getSimpleName().toString();
                                String redirectName = methodName; // we default to this unless we have a redirect annotation
                                String annotatedRedirectName = AnnotationHelper.getAnnotationValue(methodElement, REDIRECT_ANNOTATION_NAME);
                                if (annotatedRedirectName != null) {
                                    redirectName = annotatedRedirectName.substring(1, annotatedRedirectName.length() - 1); // strip "s
                                }

                                Set<String> modifiers = new LinkedHashSet<String>();
                                for (Modifier m : methodElement.getModifiers()) {
                                    String modifierName = m.toString();
                                    if (!modifierName.equals("abstract")) {
                                        modifiers.add(modifierName);
                                    }
                                }
                                Method method = new Method(methodJavaDoc, methodName, redirectName, new Type(methodElement.getReturnType().toString()), modifiers);
                                for (VariableElement parameter : methodElement.getParameters()) {
                                    method.add(new Parameter(parameter.asType().toString(), parameter.getSimpleName().toString()));
                                }
                                implementation.add(method);
                            }
                        }

                        if (!implementation.validate(messager)) {
                            ok = false;
                        }

                        CodeBuilder cb = new CodeBuilder();
                        cb.add(implementation);
                        JavaFileObject file = filer.createSourceFile(implementation.getFullImplementationName());
                        System.out.println("Generated implementation of '" + implementation.getFullAbstractName() + "' as '" + implementation.getFullImplementationName() + "'");
                        Writer writer = file.openWriter();
                        writer.append(cb.toString());
                        writer.close();
                    }
                }
            }
        } catch (Throwable t) {
            messager.printMessage(Diagnostic.Kind.ERROR, "APT threw " + t);
            t.printStackTrace();
        }
        return ok;
    }
}
