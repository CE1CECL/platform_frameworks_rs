/*
 * Copyright (C) 2011-2012 The Android Open Source Project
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
#define LOG_TAG "libDispatch"
#include <android/log.h>

#include "rsDispatch.h"
#include <dlfcn.h>
#include <limits.h>
#include <string.h>

#define LOG_API(...)
#define REDUCE_API_LEVEL INT_MAX


static void log_error(char *inputStr, char *outputStr) {
    LOG_API("%s", inputStr);
    if (outputStr == NULL) {
        return;
    }
    strncpy(outputStr, inputStr, ERROR_MESSAGE_LENGTH);
}

bool loadSymbols(void* handle, dispatchTable& dispatchTab, char* errorMessage, int device_api) {
#ifdef __LP64__
    // Function to set the native lib path for 64bit compat lib.
    dispatchTab.SetNativeLibDir = (SetNativeLibDirFnPtr)dlsym(handle, "rsaContextSetNativeLibDir");
    if (dispatchTab.SetNativeLibDir == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.SetNativeLibDir";
        log_error(logMessage, errorMessage);
        return false;
    }
#endif
    dispatchTab.AllocationGetType = (AllocationGetTypeFnPtr)dlsym(handle, "rsaAllocationGetType");
    if (dispatchTab.AllocationGetType == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationGetType";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.TypeGetNativeData = (TypeGetNativeDataFnPtr)dlsym(handle, "rsaTypeGetNativeData");
    if (dispatchTab.TypeGetNativeData == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.TypeGetNativeData";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ElementGetNativeData = (ElementGetNativeDataFnPtr)dlsym(handle, "rsaElementGetNativeData");
    if (dispatchTab.ElementGetNativeData == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ElementGetNativeData";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ElementGetSubElements = (ElementGetSubElementsFnPtr)dlsym(handle, "rsaElementGetSubElements");
    if (dispatchTab.ElementGetSubElements == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ElementGetSubElements";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.DeviceCreate = (DeviceCreateFnPtr)dlsym(handle, "rsDeviceCreate");
    if (dispatchTab.DeviceCreate == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.DeviceCreate";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.DeviceDestroy = (DeviceDestroyFnPtr)dlsym(handle, "rsDeviceDestroy");
    if (dispatchTab.DeviceDestroy == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.DeviceDestroy";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.DeviceSetConfig = (DeviceSetConfigFnPtr)dlsym(handle, "rsDeviceSetConfig");
    if (dispatchTab.DeviceSetConfig == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.DeviceSetConfig";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ContextCreate = (ContextCreateFnPtr)dlsym(handle, "rsContextCreate");;
    if (dispatchTab.ContextCreate == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ContextCreate";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.GetName = (GetNameFnPtr)dlsym(handle, "rsaGetName");;
    if (dispatchTab.GetName == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.GetName";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ContextDestroy = (ContextDestroyFnPtr)dlsym(handle, "rsContextDestroy");
    if (dispatchTab.ContextDestroy == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ContextDestroy";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ContextGetMessage = (ContextGetMessageFnPtr)dlsym(handle, "rsContextGetMessage");
    if (dispatchTab.ContextGetMessage == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ContextGetMessage";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ContextPeekMessage = (ContextPeekMessageFnPtr)dlsym(handle, "rsContextPeekMessage");
    if (dispatchTab.ContextPeekMessage == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ContextPeekMessage";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ContextSendMessage = (ContextSendMessageFnPtr)dlsym(handle, "rsContextSendMessage");
    if (dispatchTab.ContextSendMessage == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ContextSendMessage";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ContextInitToClient = (ContextInitToClientFnPtr)dlsym(handle, "rsContextInitToClient");
    if (dispatchTab.ContextInitToClient == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ContextInitToClient";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ContextDeinitToClient = (ContextDeinitToClientFnPtr)dlsym(handle, "rsContextDeinitToClient");
    if (dispatchTab.ContextDeinitToClient == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ContextDeinitToClient";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.TypeCreate = (TypeCreateFnPtr)dlsym(handle, "rsTypeCreate");
    if (dispatchTab.TypeCreate == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.TypeCreate";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.AllocationCreateTyped = (AllocationCreateTypedFnPtr)dlsym(handle, "rsAllocationCreateTyped");
    if (dispatchTab.AllocationCreateTyped == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationCreateTyped";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.AllocationCreateFromBitmap = (AllocationCreateFromBitmapFnPtr)dlsym(handle, "rsAllocationCreateFromBitmap");
    if (dispatchTab.AllocationCreateFromBitmap == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationCreateFromBitmap";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.AllocationCubeCreateFromBitmap = (AllocationCubeCreateFromBitmapFnPtr)dlsym(handle, "rsAllocationCubeCreateFromBitmap");
    if (dispatchTab.AllocationCubeCreateFromBitmap == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationCubeCreateFromBitmap";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.AllocationGetSurface = (AllocationGetSurfaceFnPtr)dlsym(handle, "rsAllocationGetSurface");
    if (dispatchTab.AllocationGetSurface == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationGetSurface";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.AllocationSetSurface = (AllocationSetSurfaceFnPtr)dlsym(handle, "rsAllocationSetSurface");
    if (dispatchTab.AllocationSetSurface == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationSetSurface";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ContextFinish = (ContextFinishFnPtr)dlsym(handle, "rsContextFinish");
    if (dispatchTab.ContextFinish == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ContextFinish";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ContextDump = (ContextDumpFnPtr)dlsym(handle, "rsContextDump");
    if (dispatchTab.ContextDump == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ContextDump";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ContextSetPriority = (ContextSetPriorityFnPtr)dlsym(handle, "rsContextSetPriority");
    if (dispatchTab.ContextSetPriority == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ContextSetPriority";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.AssignName = (AssignNameFnPtr)dlsym(handle, "rsAssignName");
    if (dispatchTab.AssignName == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AssignName";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ObjDestroy = (ObjDestroyFnPtr)dlsym(handle, "rsObjDestroy");
    if (dispatchTab.ObjDestroy == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ObjDestroy";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ElementCreate = (ElementCreateFnPtr)dlsym(handle, "rsElementCreate");
    if (dispatchTab.ElementCreate == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ElementCreate";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ElementCreate2 = (ElementCreate2FnPtr)dlsym(handle, "rsElementCreate2");
    if (dispatchTab.ElementCreate2 == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ElementCreate2";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.AllocationCopyToBitmap = (AllocationCopyToBitmapFnPtr)dlsym(handle, "rsAllocationCopyToBitmap");
    if (dispatchTab.AllocationCopyToBitmap == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationCopyToBitmap";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.Allocation1DData = (Allocation1DDataFnPtr)dlsym(handle, "rsAllocation1DData");
    if (dispatchTab.Allocation1DData == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.Allocation1DData";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.Allocation1DElementData = (Allocation1DElementDataFnPtr)dlsym(handle, "rsAllocation1DElementData");
    if (dispatchTab.Allocation1DElementData == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.Allocation1DElementData";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.Allocation2DData = (Allocation2DDataFnPtr)dlsym(handle, "rsAllocation2DData");
    if (dispatchTab.Allocation2DData == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.Allocation2DData";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.Allocation3DData = (Allocation3DDataFnPtr)dlsym(handle, "rsAllocation3DData");
    if (dispatchTab.Allocation3DData == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.Allocation3DData";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.AllocationGenerateMipmaps = (AllocationGenerateMipmapsFnPtr)dlsym(handle, "rsAllocationGenerateMipmaps");
    if (dispatchTab.AllocationGenerateMipmaps == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationGenerateMipmaps";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.AllocationRead = (AllocationReadFnPtr)dlsym(handle, "rsAllocationRead");
    if (dispatchTab.AllocationRead == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationRead";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.Allocation1DRead = (Allocation1DReadFnPtr)dlsym(handle, "rsAllocation1DRead");
    if (dispatchTab.Allocation1DRead == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.Allocation1DRead";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.Allocation2DRead = (Allocation2DReadFnPtr)dlsym(handle, "rsAllocation2DRead");
    if (dispatchTab.Allocation2DRead == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.Allocation2DRead";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.AllocationSyncAll = (AllocationSyncAllFnPtr)dlsym(handle, "rsAllocationSyncAll");
    if (dispatchTab.AllocationSyncAll == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationSyncAll";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.AllocationResize1D = (AllocationResize1DFnPtr)dlsym(handle, "rsAllocationResize1D");
    if (dispatchTab.AllocationResize1D == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationResize1D";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.AllocationCopy2DRange = (AllocationCopy2DRangeFnPtr)dlsym(handle, "rsAllocationCopy2DRange");
    if (dispatchTab.AllocationCopy2DRange == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationCopy2DRange";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.AllocationCopy3DRange = (AllocationCopy3DRangeFnPtr)dlsym(handle, "rsAllocationCopy3DRange");
    if (dispatchTab.AllocationCopy3DRange == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationCopy3DRange";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.SamplerCreate = (SamplerCreateFnPtr)dlsym(handle, "rsSamplerCreate");
    if (dispatchTab.SamplerCreate == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.SamplerCreate";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptBindAllocation = (ScriptBindAllocationFnPtr)dlsym(handle, "rsScriptBindAllocation");
    if (dispatchTab.ScriptBindAllocation == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptBindAllocation";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptSetTimeZone = (ScriptSetTimeZoneFnPtr)dlsym(handle, "rsScriptSetTimeZone");
    if (dispatchTab.ScriptSetTimeZone == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptSetTimeZone";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptInvoke = (ScriptInvokeFnPtr)dlsym(handle, "rsScriptInvoke");
    if (dispatchTab.ScriptInvoke == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptInvoke";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptInvokeV = (ScriptInvokeVFnPtr)dlsym(handle, "rsScriptInvokeV");
    if (dispatchTab.ScriptInvokeV == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptInvokeV";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptForEach = (ScriptForEachFnPtr)dlsym(handle, "rsScriptForEach");
    if (dispatchTab.ScriptForEach == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptForEach";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptSetVarI = (ScriptSetVarIFnPtr)dlsym(handle, "rsScriptSetVarI");
    if (dispatchTab.ScriptSetVarI == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptSetVarI";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptSetVarObj = (ScriptSetVarObjFnPtr)dlsym(handle, "rsScriptSetVarObj");
    if (dispatchTab.ScriptSetVarObj == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptSetVarObj";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptSetVarJ = (ScriptSetVarJFnPtr)dlsym(handle, "rsScriptSetVarJ");
    if (dispatchTab.ScriptSetVarJ == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptSetVarJ";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptSetVarF = (ScriptSetVarFFnPtr)dlsym(handle, "rsScriptSetVarF");
    if (dispatchTab.ScriptSetVarF == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptSetVarF";
        return false;
    }
    dispatchTab.ScriptSetVarD = (ScriptSetVarDFnPtr)dlsym(handle, "rsScriptSetVarD");
    if (dispatchTab.ScriptSetVarD == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptSetVarD";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptSetVarV = (ScriptSetVarVFnPtr)dlsym(handle, "rsScriptSetVarV");
    if (dispatchTab.ScriptSetVarV == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptSetVarV";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptGetVarV = (ScriptGetVarVFnPtr)dlsym(handle, "rsScriptGetVarV");
    if (dispatchTab.ScriptGetVarV == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptGetVarV";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptSetVarVE = (ScriptSetVarVEFnPtr)dlsym(handle, "rsScriptSetVarVE");
    if (dispatchTab.ScriptSetVarVE == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptSetVarVE";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptCCreate = (ScriptCCreateFnPtr)dlsym(handle, "rsScriptCCreate");
    if (dispatchTab.ScriptCCreate == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptCCreate";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptIntrinsicCreate = (ScriptIntrinsicCreateFnPtr)dlsym(handle, "rsScriptIntrinsicCreate");
    if (dispatchTab.ScriptIntrinsicCreate == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptIntrinsicCreate";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptKernelIDCreate = (ScriptKernelIDCreateFnPtr)dlsym(handle, "rsScriptKernelIDCreate");
    if (dispatchTab.ScriptKernelIDCreate == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptKernelIDCreate";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptFieldIDCreate = (ScriptFieldIDCreateFnPtr)dlsym(handle, "rsScriptFieldIDCreate");
    if (dispatchTab.ScriptFieldIDCreate == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptFieldIDCreate";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptGroupCreate = (ScriptGroupCreateFnPtr)dlsym(handle, "rsScriptGroupCreate");
    if (dispatchTab.ScriptGroupCreate == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptGroupCreate";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptGroupSetOutput = (ScriptGroupSetOutputFnPtr)dlsym(handle, "rsScriptGroupSetOutput");
    if (dispatchTab.ScriptGroupSetOutput == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptGroupSetOutput";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptGroupSetInput = (ScriptGroupSetInputFnPtr)dlsym(handle, "rsScriptGroupSetInput");
    if (dispatchTab.ScriptGroupSetInput == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptGroupSetInput";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.ScriptGroupExecute = (ScriptGroupExecuteFnPtr)dlsym(handle, "rsScriptGroupExecute");
    if (dispatchTab.ScriptGroupExecute == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptGroupExecute";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.AllocationIoSend = (AllocationIoSendFnPtr)dlsym(handle, "rsAllocationIoSend");
    if (dispatchTab.AllocationIoSend == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationIoSend";
        log_error(logMessage, errorMessage);
        return false;
    }
    dispatchTab.AllocationIoReceive = (AllocationIoReceiveFnPtr)dlsym(handle, "rsAllocationIoReceive");
    if (dispatchTab.AllocationIoReceive == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationIoReceive";
        log_error(logMessage, errorMessage);
        return false;
    }
    // API_21 functions
    if (device_api >= 21) {
        dispatchTab.AllocationGetPointer = (AllocationGetPointerFnPtr)dlsym(handle, "rsAllocationGetPointer");
        if (dispatchTab.AllocationGetPointer == NULL) {
            char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationGetPointer";
            log_error(logMessage, errorMessage);
            return false;
        }
    }
    // API_23 functions
    if (device_api >= 23) {
        // ScriptGroup V2 functions
        dispatchTab.ScriptInvokeIDCreate = (ScriptInvokeIDCreateFnPtr)dlsym(handle, "rsScriptInvokeIDCreate");
        if (dispatchTab.ScriptInvokeIDCreate == NULL) {
            char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptInvokeIDCreate";
            log_error(logMessage, errorMessage);
            return false;
        }
        dispatchTab.ClosureCreate = (ClosureCreateFnPtr)dlsym(handle, "rsClosureCreate");
        if (dispatchTab.ClosureCreate == NULL) {
            char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ClosureCreate";
            log_error(logMessage, errorMessage);
            return false;
        }
        dispatchTab.InvokeClosureCreate = (InvokeClosureCreateFnPtr)dlsym(handle, "rsInvokeClosureCreate");
        if (dispatchTab.InvokeClosureCreate == NULL) {
            char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.InvokeClosureCreate";
            log_error(logMessage, errorMessage);
            return false;
        }
        dispatchTab.ClosureSetArg = (ClosureSetArgFnPtr)dlsym(handle, "rsClosureSetArg");
        if (dispatchTab.ClosureSetArg == NULL) {
            char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ClosureSetArg";
            log_error(logMessage, errorMessage);
            return false;
        }
        dispatchTab.ClosureSetGlobal = (ClosureSetGlobalFnPtr)dlsym(handle, "rsClosureSetGlobal");
        if (dispatchTab.ClosureSetGlobal == NULL) {
            char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ClosureSetGlobal";
            log_error(logMessage, errorMessage);
            return false;
        }
        dispatchTab.ScriptGroup2Create = (ScriptGroup2CreateFnPtr)dlsym(handle, "rsScriptGroup2Create");
        if (dispatchTab.ScriptGroup2Create == NULL) {
            char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptGroup2Create";
            log_error(logMessage, errorMessage);
            return false;
        }
        dispatchTab.AllocationElementData = (AllocationElementDataFnPtr)dlsym(handle, "rsAllocationElementData");
        if (dispatchTab.AllocationElementData == NULL) {
            char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationElementData";
            log_error(logMessage, errorMessage);
            return false;
        }
        dispatchTab.AllocationElementRead = (AllocationElementReadFnPtr)dlsym(handle, "rsAllocationElementRead");
        if (dispatchTab.AllocationElementRead == NULL) {
            char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.AllocationElementRead";
            log_error(logMessage, errorMessage);
            return false;
        }
        dispatchTab.Allocation3DRead = (Allocation3DReadFnPtr)dlsym(handle, "rsAllocation3DRead");
        if (dispatchTab.Allocation3DRead == NULL) {
            char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.Allocation3DRead";
            log_error(logMessage, errorMessage);
            return false;
        }
        dispatchTab.ScriptForEachMulti = (ScriptForEachMultiFnPtr)dlsym(handle, "rsScriptForEachMulti");
        if (dispatchTab.ScriptForEachMulti == NULL) {
            char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptForEachMulti";
            log_error(logMessage, errorMessage);
            return false;
        }
    }
    // TODO: Update the API level when reduce is added.
    if (device_api >= REDUCE_API_LEVEL) {
        dispatchTab.ScriptReduce = (ScriptReduceFnPtr)dlsym(handle, "rsScriptReduce");
        if (dispatchTab.ScriptReduce == nullptr) {
            char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize dispatchTab.ScriptReduce";
            log_error(logMessage, errorMessage);
            return false;
        }
    }

    return true;

}


bool loadIOSuppSyms(void* handleIO, ioSuppDT& ioDispatch, char* errorMessage){
    ioDispatch.sAllocationSetSurface = (sAllocationSetSurfaceFnPtr)dlsym(handleIO, "AllocationSetSurface");
    if (ioDispatch.sAllocationSetSurface == NULL) {
        char logMessage[ERROR_MESSAGE_LENGTH] = "Couldn't initialize ioDispatch.sAllocationSetSurface";
        log_error(logMessage, errorMessage);
        return false;
    }
    return true;
}
