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

#define DISPATCH_LOG_ERROR(STR)                             \
    const char logMessage[] = STR;                          \
    LOG_API("%s", logMessage);                              \
    if (errorMessage == NULL) {                             \
        return false;                                       \
    }                                                       \
    size_t len = ERROR_MESSAGE_LENGTH;                      \
    if (strlen(logMessage) < len) {                         \
        len = strlen(logMessage);                           \
    }                                                       \
    strncpy(errorMessage, logMessage, len);                 \
    return false;


bool loadSymbols(void* handle, dispatchTable& dispatchTab, char* errorMessage, int device_api) {
#ifdef __LP64__
    // Function to set the native lib path for 64bit compat lib.
    dispatchTab.SetNativeLibDir = (SetNativeLibDirFnPtr)dlsym(handle, "rsaContextSetNativeLibDir");
    if (dispatchTab.SetNativeLibDir == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.SetNativeLibDir")
    }
#endif
    dispatchTab.AllocationGetType = (AllocationGetTypeFnPtr)dlsym(handle, "rsaAllocationGetType");
    if (dispatchTab.AllocationGetType == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationGetType")
    }
    dispatchTab.TypeGetNativeData = (TypeGetNativeDataFnPtr)dlsym(handle, "rsaTypeGetNativeData");
    if (dispatchTab.TypeGetNativeData == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.TypeGetNativeData")
    }
    dispatchTab.ElementGetNativeData = (ElementGetNativeDataFnPtr)dlsym(handle, "rsaElementGetNativeData");
    if (dispatchTab.ElementGetNativeData == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ElementGetNativeData")
    }
    dispatchTab.ElementGetSubElements = (ElementGetSubElementsFnPtr)dlsym(handle, "rsaElementGetSubElements");
    if (dispatchTab.ElementGetSubElements == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ElementGetSubElements")
    }
    dispatchTab.DeviceCreate = (DeviceCreateFnPtr)dlsym(handle, "rsDeviceCreate");
    if (dispatchTab.DeviceCreate == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.DeviceCreate")
    }
    dispatchTab.DeviceDestroy = (DeviceDestroyFnPtr)dlsym(handle, "rsDeviceDestroy");
    if (dispatchTab.DeviceDestroy == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.DeviceDestroy")
    }
    dispatchTab.DeviceSetConfig = (DeviceSetConfigFnPtr)dlsym(handle, "rsDeviceSetConfig");
    if (dispatchTab.DeviceSetConfig == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.DeviceSetConfig")
    }
    dispatchTab.ContextCreate = (ContextCreateFnPtr)dlsym(handle, "rsContextCreate");;
    if (dispatchTab.ContextCreate == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ContextCreate")
    }
    dispatchTab.GetName = (GetNameFnPtr)dlsym(handle, "rsaGetName");;
    if (dispatchTab.GetName == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.GetName")
    }
    dispatchTab.ContextDestroy = (ContextDestroyFnPtr)dlsym(handle, "rsContextDestroy");
    if (dispatchTab.ContextDestroy == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ContextDestroy")
    }
    dispatchTab.ContextGetMessage = (ContextGetMessageFnPtr)dlsym(handle, "rsContextGetMessage");
    if (dispatchTab.ContextGetMessage == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ContextGetMessage")
    }
    dispatchTab.ContextPeekMessage = (ContextPeekMessageFnPtr)dlsym(handle, "rsContextPeekMessage");
    if (dispatchTab.ContextPeekMessage == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ContextPeekMessage")
    }
    dispatchTab.ContextSendMessage = (ContextSendMessageFnPtr)dlsym(handle, "rsContextSendMessage");
    if (dispatchTab.ContextSendMessage == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ContextSendMessage")
    }
    dispatchTab.ContextInitToClient = (ContextInitToClientFnPtr)dlsym(handle, "rsContextInitToClient");
    if (dispatchTab.ContextInitToClient == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ContextInitToClient")
    }
    dispatchTab.ContextDeinitToClient = (ContextDeinitToClientFnPtr)dlsym(handle, "rsContextDeinitToClient");
    if (dispatchTab.ContextDeinitToClient == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ContextDeinitToClient")
    }
    dispatchTab.TypeCreate = (TypeCreateFnPtr)dlsym(handle, "rsTypeCreate");
    if (dispatchTab.TypeCreate == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.TypeCreate")
    }
    dispatchTab.AllocationCreateTyped = (AllocationCreateTypedFnPtr)dlsym(handle, "rsAllocationCreateTyped");
    if (dispatchTab.AllocationCreateTyped == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationCreateTyped")
    }
    dispatchTab.AllocationCreateFromBitmap = (AllocationCreateFromBitmapFnPtr)dlsym(handle, "rsAllocationCreateFromBitmap");
    if (dispatchTab.AllocationCreateFromBitmap == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationCreateFromBitmap")
    }
    dispatchTab.AllocationCubeCreateFromBitmap = (AllocationCubeCreateFromBitmapFnPtr)dlsym(handle, "rsAllocationCubeCreateFromBitmap");
    if (dispatchTab.AllocationCubeCreateFromBitmap == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationCubeCreateFromBitmap")
    }
    dispatchTab.AllocationGetSurface = (AllocationGetSurfaceFnPtr)dlsym(handle, "rsAllocationGetSurface");
    if (dispatchTab.AllocationGetSurface == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationGetSurface")
    }
    dispatchTab.AllocationSetSurface = (AllocationSetSurfaceFnPtr)dlsym(handle, "rsAllocationSetSurface");
    if (dispatchTab.AllocationSetSurface == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationSetSurface")
    }
    dispatchTab.ContextFinish = (ContextFinishFnPtr)dlsym(handle, "rsContextFinish");
    if (dispatchTab.ContextFinish == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ContextFinish")
    }
    dispatchTab.ContextDump = (ContextDumpFnPtr)dlsym(handle, "rsContextDump");
    if (dispatchTab.ContextDump == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ContextDump")
    }
    dispatchTab.ContextSetPriority = (ContextSetPriorityFnPtr)dlsym(handle, "rsContextSetPriority");
    if (dispatchTab.ContextSetPriority == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ContextSetPriority")
    }
    dispatchTab.AssignName = (AssignNameFnPtr)dlsym(handle, "rsAssignName");
    if (dispatchTab.AssignName == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AssignName")
    }
    dispatchTab.ObjDestroy = (ObjDestroyFnPtr)dlsym(handle, "rsObjDestroy");
    if (dispatchTab.ObjDestroy == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ObjDestroy")
    }
    dispatchTab.ElementCreate = (ElementCreateFnPtr)dlsym(handle, "rsElementCreate");
    if (dispatchTab.ElementCreate == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ElementCreate")
    }
    dispatchTab.ElementCreate2 = (ElementCreate2FnPtr)dlsym(handle, "rsElementCreate2");
    if (dispatchTab.ElementCreate2 == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ElementCreate2")
    }
    dispatchTab.AllocationCopyToBitmap = (AllocationCopyToBitmapFnPtr)dlsym(handle, "rsAllocationCopyToBitmap");
    if (dispatchTab.AllocationCopyToBitmap == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationCopyToBitmap")
    }
    dispatchTab.Allocation1DData = (Allocation1DDataFnPtr)dlsym(handle, "rsAllocation1DData");
    if (dispatchTab.Allocation1DData == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.Allocation1DData")
    }
    dispatchTab.Allocation1DElementData = (Allocation1DElementDataFnPtr)dlsym(handle, "rsAllocation1DElementData");
    if (dispatchTab.Allocation1DElementData == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.Allocation1DElementData")
    }
    dispatchTab.Allocation2DData = (Allocation2DDataFnPtr)dlsym(handle, "rsAllocation2DData");
    if (dispatchTab.Allocation2DData == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.Allocation2DData")
    }
    dispatchTab.Allocation3DData = (Allocation3DDataFnPtr)dlsym(handle, "rsAllocation3DData");
    if (dispatchTab.Allocation3DData == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.Allocation3DData")
    }
    dispatchTab.AllocationGenerateMipmaps = (AllocationGenerateMipmapsFnPtr)dlsym(handle, "rsAllocationGenerateMipmaps");
    if (dispatchTab.AllocationGenerateMipmaps == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationGenerateMipmaps")
    }
    dispatchTab.AllocationRead = (AllocationReadFnPtr)dlsym(handle, "rsAllocationRead");
    if (dispatchTab.AllocationRead == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationRead")
    }
    dispatchTab.Allocation1DRead = (Allocation1DReadFnPtr)dlsym(handle, "rsAllocation1DRead");
    if (dispatchTab.Allocation1DRead == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.Allocation1DRead")
    }
    dispatchTab.Allocation2DRead = (Allocation2DReadFnPtr)dlsym(handle, "rsAllocation2DRead");
    if (dispatchTab.Allocation2DRead == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.Allocation2DRead")
    }
    dispatchTab.AllocationSyncAll = (AllocationSyncAllFnPtr)dlsym(handle, "rsAllocationSyncAll");
    if (dispatchTab.AllocationSyncAll == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationSyncAll")
    }
    dispatchTab.AllocationResize1D = (AllocationResize1DFnPtr)dlsym(handle, "rsAllocationResize1D");
    if (dispatchTab.AllocationResize1D == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationResize1D")
    }
    dispatchTab.AllocationCopy2DRange = (AllocationCopy2DRangeFnPtr)dlsym(handle, "rsAllocationCopy2DRange");
    if (dispatchTab.AllocationCopy2DRange == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationCopy2DRange")
    }
    dispatchTab.AllocationCopy3DRange = (AllocationCopy3DRangeFnPtr)dlsym(handle, "rsAllocationCopy3DRange");
    if (dispatchTab.AllocationCopy3DRange == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationCopy3DRange")
    }
    dispatchTab.SamplerCreate = (SamplerCreateFnPtr)dlsym(handle, "rsSamplerCreate");
    if (dispatchTab.SamplerCreate == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.SamplerCreate")
    }
    dispatchTab.ScriptBindAllocation = (ScriptBindAllocationFnPtr)dlsym(handle, "rsScriptBindAllocation");
    if (dispatchTab.ScriptBindAllocation == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptBindAllocation")
    }
    dispatchTab.ScriptSetTimeZone = (ScriptSetTimeZoneFnPtr)dlsym(handle, "rsScriptSetTimeZone");
    if (dispatchTab.ScriptSetTimeZone == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptSetTimeZone")
    }
    dispatchTab.ScriptInvoke = (ScriptInvokeFnPtr)dlsym(handle, "rsScriptInvoke");
    if (dispatchTab.ScriptInvoke == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptInvoke")
    }
    dispatchTab.ScriptInvokeV = (ScriptInvokeVFnPtr)dlsym(handle, "rsScriptInvokeV");
    if (dispatchTab.ScriptInvokeV == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptInvokeV")
    }
    dispatchTab.ScriptForEach = (ScriptForEachFnPtr)dlsym(handle, "rsScriptForEach");
    if (dispatchTab.ScriptForEach == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptForEach")
    }
    dispatchTab.ScriptSetVarI = (ScriptSetVarIFnPtr)dlsym(handle, "rsScriptSetVarI");
    if (dispatchTab.ScriptSetVarI == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptSetVarI")
    }
    dispatchTab.ScriptSetVarObj = (ScriptSetVarObjFnPtr)dlsym(handle, "rsScriptSetVarObj");
    if (dispatchTab.ScriptSetVarObj == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptSetVarObj")
    }
    dispatchTab.ScriptSetVarJ = (ScriptSetVarJFnPtr)dlsym(handle, "rsScriptSetVarJ");
    if (dispatchTab.ScriptSetVarJ == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptSetVarJ")
    }
    dispatchTab.ScriptSetVarF = (ScriptSetVarFFnPtr)dlsym(handle, "rsScriptSetVarF");
    if (dispatchTab.ScriptSetVarF == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptSetVarF")
    }
    dispatchTab.ScriptSetVarD = (ScriptSetVarDFnPtr)dlsym(handle, "rsScriptSetVarD");
    if (dispatchTab.ScriptSetVarD == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptSetVarD")
    }
    dispatchTab.ScriptSetVarV = (ScriptSetVarVFnPtr)dlsym(handle, "rsScriptSetVarV");
    if (dispatchTab.ScriptSetVarV == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptSetVarV")
    }
    dispatchTab.ScriptGetVarV = (ScriptGetVarVFnPtr)dlsym(handle, "rsScriptGetVarV");
    if (dispatchTab.ScriptGetVarV == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptGetVarV")
    }
    dispatchTab.ScriptSetVarVE = (ScriptSetVarVEFnPtr)dlsym(handle, "rsScriptSetVarVE");
    if (dispatchTab.ScriptSetVarVE == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptSetVarVE")
    }
    dispatchTab.ScriptCCreate = (ScriptCCreateFnPtr)dlsym(handle, "rsScriptCCreate");
    if (dispatchTab.ScriptCCreate == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptCCreate")
    }
    dispatchTab.ScriptIntrinsicCreate = (ScriptIntrinsicCreateFnPtr)dlsym(handle, "rsScriptIntrinsicCreate");
    if (dispatchTab.ScriptIntrinsicCreate == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptIntrinsicCreate")
    }
    dispatchTab.ScriptKernelIDCreate = (ScriptKernelIDCreateFnPtr)dlsym(handle, "rsScriptKernelIDCreate");
    if (dispatchTab.ScriptKernelIDCreate == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptKernelIDCreate")
    }
    dispatchTab.ScriptFieldIDCreate = (ScriptFieldIDCreateFnPtr)dlsym(handle, "rsScriptFieldIDCreate");
    if (dispatchTab.ScriptFieldIDCreate == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptFieldIDCreate")
    }
    dispatchTab.ScriptGroupCreate = (ScriptGroupCreateFnPtr)dlsym(handle, "rsScriptGroupCreate");
    if (dispatchTab.ScriptGroupCreate == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptGroupCreate")
    }
    dispatchTab.ScriptGroupSetOutput = (ScriptGroupSetOutputFnPtr)dlsym(handle, "rsScriptGroupSetOutput");
    if (dispatchTab.ScriptGroupSetOutput == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptGroupSetOutput")
    }
    dispatchTab.ScriptGroupSetInput = (ScriptGroupSetInputFnPtr)dlsym(handle, "rsScriptGroupSetInput");
    if (dispatchTab.ScriptGroupSetInput == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptGroupSetInput")
    }
    dispatchTab.ScriptGroupExecute = (ScriptGroupExecuteFnPtr)dlsym(handle, "rsScriptGroupExecute");
    if (dispatchTab.ScriptGroupExecute == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptGroupExecute")
    }
    dispatchTab.AllocationIoSend = (AllocationIoSendFnPtr)dlsym(handle, "rsAllocationIoSend");
    if (dispatchTab.AllocationIoSend == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationIoSend")
    }
    dispatchTab.AllocationIoReceive = (AllocationIoReceiveFnPtr)dlsym(handle, "rsAllocationIoReceive");
    if (dispatchTab.AllocationIoReceive == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationIoReceive")
    }
    // API_21 functions
    if (device_api >= 21) {
        dispatchTab.AllocationGetPointer = (AllocationGetPointerFnPtr)dlsym(handle, "rsAllocationGetPointer");
        if (dispatchTab.AllocationGetPointer == NULL) {
            DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationGetPointer")
        }
    }
    // API_23 functions
    if (device_api >= 23) {
        // ScriptGroup V2 functions
        dispatchTab.ScriptInvokeIDCreate = (ScriptInvokeIDCreateFnPtr)dlsym(handle, "rsScriptInvokeIDCreate");
        if (dispatchTab.ScriptInvokeIDCreate == NULL) {
            DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptInvokeIDCreate")
        }
        dispatchTab.ClosureCreate = (ClosureCreateFnPtr)dlsym(handle, "rsClosureCreate");
        if (dispatchTab.ClosureCreate == NULL) {
            DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ClosureCreate")
        }
        dispatchTab.InvokeClosureCreate = (InvokeClosureCreateFnPtr)dlsym(handle, "rsInvokeClosureCreate");
        if (dispatchTab.InvokeClosureCreate == NULL) {
            DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.InvokeClosureCreate")
        }
        dispatchTab.ClosureSetArg = (ClosureSetArgFnPtr)dlsym(handle, "rsClosureSetArg");
        if (dispatchTab.ClosureSetArg == NULL) {
            DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ClosureSetArg")
        }
        dispatchTab.ClosureSetGlobal = (ClosureSetGlobalFnPtr)dlsym(handle, "rsClosureSetGlobal");
        if (dispatchTab.ClosureSetGlobal == NULL) {
            DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ClosureSetGlobal")
        }
        dispatchTab.ScriptGroup2Create = (ScriptGroup2CreateFnPtr)dlsym(handle, "rsScriptGroup2Create");
        if (dispatchTab.ScriptGroup2Create == NULL) {
            DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptGroup2Create")
        }
        dispatchTab.AllocationElementData = (AllocationElementDataFnPtr)dlsym(handle, "rsAllocationElementData");
        if (dispatchTab.AllocationElementData == NULL) {
            DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationElementData")
        }
        dispatchTab.AllocationElementRead = (AllocationElementReadFnPtr)dlsym(handle, "rsAllocationElementRead");
        if (dispatchTab.AllocationElementRead == NULL) {
            DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.AllocationElementRead")
        }
        dispatchTab.Allocation3DRead = (Allocation3DReadFnPtr)dlsym(handle, "rsAllocation3DRead");
        if (dispatchTab.Allocation3DRead == NULL) {
            DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.Allocation3DRead")
        }
        dispatchTab.ScriptForEachMulti = (ScriptForEachMultiFnPtr)dlsym(handle, "rsScriptForEachMulti");
        if (dispatchTab.ScriptForEachMulti == NULL) {
            DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptForEachMulti")
        }
    }
    // TODO: Update the API level when reduce is added.
    if (device_api >= REDUCE_API_LEVEL) {
        dispatchTab.ScriptReduce = (ScriptReduceFnPtr)dlsym(handle, "rsScriptReduce");
        if (dispatchTab.ScriptReduce == nullptr) {
            DISPATCH_LOG_ERROR("Couldn't initialize dispatchTab.ScriptReduce")
        }
    }

    return true;

}


bool loadIOSuppSyms(void* handleIO, ioSuppDT& ioDispatch, char* errorMessage){
    ioDispatch.sAllocationSetSurface = (sAllocationSetSurfaceFnPtr)dlsym(handleIO, "AllocationSetSurface");
    if (ioDispatch.sAllocationSetSurface == NULL) {
        DISPATCH_LOG_ERROR("Couldn't initialize ioDispatch.sAllocationSetSurface")
    }
    return true;
}
