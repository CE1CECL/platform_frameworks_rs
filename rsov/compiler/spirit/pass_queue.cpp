/*
 * Copyright 2017, The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "pass_queue.h"

#include "module.h"
#include "word_stream.h"

namespace android {
namespace spirit {

bool PassQueue::append(Pass *pass) {
  mPasses.push_back(pass);
  mPassSet.insert(pass);
  return true;
}

Module *PassQueue::run(Module *module, int *error) {
  if (mPasses.empty()) {
    return module;
  }

  auto outputWords = runAndSerialize(module, error);
  std::unique_ptr<InputWordStream> IS(
      InputWordStream::Create(std::move(outputWords)));
  module = Deserialize<Module>(*IS);
  if (!module || !module->resolveIds()) {
    return nullptr;
  }
  return module;
}

std::vector<uint32_t> PassQueue::run(const std::vector<uint32_t> &spirvWords,
                                     int *error) {
  if (mPasses.empty()) {
    return spirvWords;
  }

  std::unique_ptr<InputWordStream> IS(
      InputWordStream::Create(std::move(spirvWords)));
  Module *module = Deserialize<Module>(*IS);
  if (!module || !module->resolveIds()) {
    return std::vector<uint32_t>();
  }

  return runAndSerialize(module, error);
}

std::vector<uint32_t> PassQueue::runAndSerialize(Module *module, int *error) {
  const int n = mPasses.size();
  if (n < 1) {
    std::unique_ptr<OutputWordStream> OS(OutputWordStream::Create());
    module->Serialize(*OS);
    return OS->getWords();
  }

  // A unique ptr to keep intermediate modules from leaking
  std::unique_ptr<Module> tempModule;

  for (int i = 0; i < n - 1; i++) {
    int intermediateError = 0;
    auto outputWords = mPasses[i]->runAndSerialize(module, &intermediateError);
    if (intermediateError) {
      if (error) {
        *error = intermediateError;
      }
      return std::vector<uint32_t>();
    }
    std::shared_ptr<InputWordStream> IS(
        InputWordStream::Create(std::move(outputWords)));
    module = Deserialize<Module>(*IS);
    tempModule.reset(module);
    if (!module || !module->resolveIds()) {
      return std::vector<uint32_t>();
    }
  }
  return mPasses[n - 1]->runAndSerialize(module, error);
}

} // spirit
} // android
