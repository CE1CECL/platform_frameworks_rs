/*
 * Copyright (C) 2016 The Android Open Source Project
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

#ifndef RSOV_SCRIPT_H
#define RSOV_SCRIPT_H

#include <vulkan/vulkan.h>

#include <array>
#include <map>
#include <string>
#include <vector>

#include "bcinfo/MetadataExtractor.h"
#include "rsDefines.h"
#include "rs_hal.h"
#include "rsd_cpu.h"

#define USE_PUSH_CONSTANTS_FOR_GLOBALS 1

namespace android {
namespace renderscript {

class Allocation;
class Context;
class Element;
class Script;
class ScriptC;

namespace rsov {

class RSoVAllocation;
class RSoVBuffer;
class RSoVContext;
class RSoVKernel;

// TODO: CpuScript is a bad name for the base class. Fix with a refactoring.
class RSoVScript : RsdCpuReference::CpuScript {
 public:
  RSoVScript(RSoVContext *context, std::vector<uint32_t> &&spvWords,
             bcinfo::MetadataExtractor *ME);
  RSoVScript(RSoVContext *context, const std::vector<uint32_t> &spvWords,
             bcinfo::MetadataExtractor *ME) = delete;

  virtual ~RSoVScript();

  static bool isScriptCpuBacked(const Script *s);
  static void initScriptOnCpu(Script *s, RsdCpuReference::CpuScript *cs);
  static void initScriptOnRSoV(Script *s, RSoVScript *rsovScript);

  void populateScript(Script *) override;
  void invokeFunction(uint32_t slot, const void *params,
                      size_t paramLength) override;
  int invokeRoot() override;

  void invokeForEach(uint32_t slot, const Allocation **ains, uint32_t inLen,
                     Allocation *aout, const void *usr, uint32_t usrLen,
                     const RsScriptCall *sc) override;

  void invokeReduce(uint32_t slot, const Allocation **ains, uint32_t inLen,
                    Allocation *aout, const RsScriptCall *sc) override;

  void invokeInit() override;
  void invokeFreeChildren() override;

  void setGlobalVar(uint32_t slot, const void *data,
                    size_t dataLength) override;
  void getGlobalVar(uint32_t slot, void *data, size_t dataLength) override;
  void setGlobalVarWithElemDims(uint32_t slot, const void *data,
                                size_t dataLength, const Element *e,
                                const uint32_t *dims,
                                size_t dimLength) override;

  void setGlobalBind(uint32_t slot, Allocation *data) override;
  void setGlobalObj(uint32_t slot, ObjectBase *obj) override;

  Allocation *getAllocationForPointer(const void *ptr) const override;

  // Returns number of global variables in this Script (may be 0 if
  // compiler is not configured to emit this information).
  int getGlobalEntries() const override;
  // Returns the name of the global variable at index i.
  const char *getGlobalName(int i) const override;
  // Returns the CPU address of the global variable at index i.
  const void *getGlobalAddress(int i) const override;
  // Returns the size (in bytes) of the global variable at index i.
  size_t getGlobalSize(int i) const override;
  // Returns the properties of the global variable at index i.
  uint32_t getGlobalProperties(int i) const override;

  void setCpuScript(RsdCpuReference::CpuScript *cs) { mCpuScript = cs; }

  RsdCpuReference::CpuScript *getCpuScript() const { return mCpuScript; }

  VkShaderModule getShaderModule() const { return mShaderModule; }

#ifdef USE_PUSH_CONSTANTS_FOR_GLOBALS
  uint32_t getGlobalSize() const { return mGlobalSize; }
#else
  RSoVBuffer *getGlobals() const { return mGlobals.get(); }
#endif

  RSoVAllocation *getGlobalAllocation(uint32_t i) {
    return mGlobalAllocations[i];
  }

  bool isReadOnlyGlobalAllocation(uint32_t i) {
    return mReadOnlyGlobalAllocations[i];
  }

 private:
  void InitShaderModule(const std::vector<uint32_t> &words);

  // Gets the offset for the global variable with the given slot number in
  // the global buffer
  uint32_t GetExportedVarOffset(uint32_t slot) const {
    // High-level Java or C++ API has verified that slot is in range
    return mExportedVarOffsets[slot];
  }

  static constexpr int CPU_SCRIPT_MAGIC_NUMBER = 0x60000;

  // RSoVContext *mRSoV;
  //VkPhysicalDevice mPhysicalDevice;
  VkDevice mDevice;
  std::vector<uint32_t> mSPIRVWords;
  RsdCpuReference::CpuScript *mCpuScript;

  VkShaderModule mShaderModule;

  // For kernel names
  const bcinfo::MetadataExtractor *mME;
  std::unique_ptr<RSoVBuffer> mGlobals;
  uint32_t mGlobalSize;

  std::vector<uint32_t> mExportedVarOffsets;
  // Global allocations stored in the order of rsov-assigned ID.
  std::vector<RSoVAllocation *> mGlobalAllocations;
  // A boolean vector that tells if a global allocation at a slot
  // is read only and therefore can be backed by an image
  // TODO: should be a boolean vector
  std::vector<uint32_t> mReadOnlyGlobalAllocations;

  std::vector<RSoVKernel*> mKernels;
};

class RSoVKernel {
public:
  RSoVKernel(RSoVContext *context, RSoVScript *script, const std::string &name);
  ~RSoVKernel();

  void Initialize();

  void run(const std::vector<const RSoVAllocation *> &inputAllocations,
           RSoVAllocation *outputAllocation);

private:
  void InitDescriptorAndPipelineLayouts();
  void InitDescriptorPool();
  void InitDescriptorSet(
      const std::vector<const RSoVAllocation *> &inputAllocations,
      RSoVAllocation *outputAllocation);
  void InitPipelineCache();
  void InitPipeline(const uint32_t workgroup_size[]);
  VkPipeline getPipeline(uint32_t workgroup_size[3]);

  static constexpr int NUM_DESCRIPTOR_SETS = 1;
  bool mInitialized;
  RSoVScript *mScript;
  RSoVContext *mRSoV;
  VkPhysicalDevice mPhysicalDevice;
  VkDevice mDevice;
  std::string mName;
  std::vector<VkDescriptorSetLayout> mDescLayout;
  VkPipelineLayout mPipelineLayout;
  VkPipelineCache mPipelineCache;
  VkPipeline mComputePipeline;
  std::map<std::array<uint32_t, 3>, VkPipeline> mPipelines;
  VkDescriptorPool mDescPool;
  std::vector<VkDescriptorSet> mDescSet;
};

}  // namespace rsov
}  // namespace renderscript
}  // namespace android

extern bool rsovScriptInit(const android::renderscript::Context *rsc,
                           android::renderscript::ScriptC *script,
                           char const *resName, char const *cacheDir,
                           uint8_t const *bitcode, size_t bitcodeSize,
                           uint32_t flags);

extern bool rsovInitIntrinsic(const android::renderscript::Context *rsc,
                              android::renderscript::Script *s,
                              RsScriptIntrinsicID iid,
                              android::renderscript::Element *e);

extern void rsovScriptInvokeFunction(const android::renderscript::Context *dc,
                                     android::renderscript::Script *script,
                                     uint32_t slot, const void *params,
                                     size_t paramLength);

extern void rsovScriptInvokeForEach(
    const android::renderscript::Context *rsc, android::renderscript::Script *s,
    uint32_t slot, const android::renderscript::Allocation *ain,
    android::renderscript::Allocation *aout, const void *usr, size_t usrLen,
    const RsScriptCall *sc);

extern void rsovScriptInvokeReduce(
    const android::renderscript::Context *rsc, android::renderscript::Script *s,
    uint32_t slot, const android::renderscript::Allocation **ains, size_t inLen,
    android::renderscript::Allocation *aout, const RsScriptCall *sc);

extern void rsovScriptInvokeForEachMulti(
    const android::renderscript::Context *rsc, android::renderscript::Script *s,
    uint32_t slot, const android::renderscript::Allocation **ains, size_t inLen,
    android::renderscript::Allocation *aout, const void *usr, size_t usrLen,
    const RsScriptCall *sc);

extern int rsovScriptInvokeRoot(const android::renderscript::Context *dc,
                                android::renderscript::Script *script);

extern void rsovScriptInvokeInit(const android::renderscript::Context *dc,
                                 android::renderscript::Script *script);

extern void rsovScriptInvokeFreeChildren(
    const android::renderscript::Context *dc,
    android::renderscript::Script *script);

extern void rsovScriptSetGlobalVar(const android::renderscript::Context *,
                                   const android::renderscript::Script *,
                                   uint32_t slot, void *data, size_t dataLen);

extern void rsovScriptGetGlobalVar(const android::renderscript::Context *,
                                   const android::renderscript::Script *,
                                   uint32_t slot, void *data, size_t dataLen);

extern void rsovScriptSetGlobalVarWithElemDims(
    const android::renderscript::Context *,
    const android::renderscript::Script *, uint32_t slot, void *data,
    size_t dataLength, const android::renderscript::Element *,
    const uint32_t *dims, size_t dimLength);
extern void rsovScriptSetGlobalBind(const android::renderscript::Context *,
                                    const android::renderscript::Script *,
                                    uint32_t slot,
                                    android::renderscript::Allocation *data);

extern void rsovScriptSetGlobalObj(const android::renderscript::Context *,
                                   const android::renderscript::Script *,
                                   uint32_t slot,
                                   android::renderscript::ObjectBase *data);

extern void rsovScriptSetGlobal(const android::renderscript::Context *dc,
                                const android::renderscript::Script *script,
                                uint32_t slot, void *data, size_t dataLength);
extern void rsovScriptGetGlobal(const android::renderscript::Context *dc,
                                const android::renderscript::Script *script,
                                uint32_t slot, void *data, size_t dataLength);
extern void rsovScriptDestroy(const android::renderscript::Context *dc,
                              android::renderscript::Script *script);

extern android::renderscript::Allocation *rsovScriptGetAllocationForPointer(
    const android::renderscript::Context *dc,
    const android::renderscript::Script *script, const void *);

extern void rsovScriptUpdateCachedObject(
    const android::renderscript::Context *rsc,
    const android::renderscript::Script *script,
    android::renderscript::rs_script *obj);

#endif  // RSOV_SCRIPT_H
