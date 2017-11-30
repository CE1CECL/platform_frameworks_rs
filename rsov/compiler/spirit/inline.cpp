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

#include "inline.h"

#include <assert.h>

#include <algorithm>
#include <list>
#include <vector>

#include "pass.h"
#include "spirit.h"
#include "visitor.h"

namespace android {
namespace spirit {

namespace {

struct WorkNode {

  WorkNode(FunctionDefinition *func) :
    mFunc(func), mNumCallees(0), mNumCalleesToProcess(0) {}

  FunctionDefinition *mFunc;
  int mNumCallees;  // Total number of callees
  int mNumCalleesToProcess;  // Number of callees to be inline-substituted
  std::set<WorkNode *> mCallers;
};

typedef std::list<WorkNode *> WorkList;

}  // anonymous namespace

/*
 * This pass inline-substitutes all function calls in the input module
 */
class Inliner : public Pass, public DoNothingVisitor {
public:
  Inliner() : mStream(WordStream::Create()) {}

  Module *run(Module *m, int *error) override {
    mModule = m;

    // Makes a full traverse of the IR and builds up the work list.
    m->accept(this);

    while (!mWorkList.empty()) {
      WorkNode *node = mWorkList.front();
      mWorkList.pop_front();

      if (node->mNumCalleesToProcess > 0) {
        // TODO: Not necessary an error
        if (error) {
          *error = -1;  // call graph contains a cycle
        }
        return nullptr;
      }

      FunctionDefinition *func = node->mFunc;
      // Skip the transformation if func calls nobody
      if (node->mNumCallees > 0) {
        inlineFunction(func);
      }

      // TODO: (Optimization opportunity)
      // We only need to keep entrypoints, and can safely discard other
      // functions.
      // func->Serialize(*mStream);

      for (WorkNode *callerNode : node->mCallers) {
        if (--callerNode->mNumCalleesToProcess == 0) {
          mWorkList.remove(callerNode);
          mWorkList.push_front(callerNode);
        }
      }

      delete node;
    }

    if (error) {
      *error = 0;
    }

    return m;
  }

  // The following two functions build up the work list

  void visit(FunctionInst *func) override {
    // such a map would not be necessary if there is a pointer in FunctionInst
    // to FunctionDefinition
    // TODO: handle forward declartions of functions
    mFuncToDef.insert(std::make_pair(func, mFuncDef));
  }

  void visit(FunctionCallInst *call) override {
    FunctionDefinition *callee = findFunctionDefinition(call);
    WorkNode *calleeNode;
    // TODO: (Optimization opportunity)
    // Use a map instead, and work list can contain only nodes with no callees
    // left to process
    auto it = std::find_if(mWorkList.begin(), mWorkList.end(),
                           [callee](WorkNode *n) -> bool {
                             return n->mFunc == callee;
                           });

    assert (it != mWorkList.end());

    calleeNode = *it;

    calleeNode->mCallers.insert(calleeNode->mCallers.end(), mCaller);

    mCaller->mNumCallees++;
  }

  void visit(FunctionDefinition *fdef) override {
    mFuncDef = fdef;
    mCaller = new WorkNode(fdef);

    DoNothingVisitor::visit(fdef);

    mCaller->mNumCalleesToProcess = mCaller->mNumCallees;

    if (mCaller->mNumCallees == 0) {
      mWorkList.push_front(mCaller);
    } else {
      mWorkList.push_back(mCaller);
    }
  }

private:
  // Inline-substitutes all function calls inside the input function defition.
  //
  // This is called only in the reverse topological order defined by function,
  // calls. I.e., any callee of this function should have already been
  // inlined themselves.
  void inlineFunction(FunctionDefinition *fdef) {
    auto &originalBody = fdef->getBody();
    std::vector<Block *> inlinedBody;
    for (Block *block : originalBody) {
      auto inlinedBlocks = inlineFunction(block);
      inlinedBody.insert(inlinedBody.end(), inlinedBlocks.begin(),
                         inlinedBlocks.end());
    }

    // Since we check in the caller of this function that fdef contains at least
    // one function call, at least one block from the original body will be
    // replaced by a copy of the callee function.
    originalBody.swap(inlinedBody);
  }

  // Inline-substitutes all function calls inside the input basic block.
  //
  // Returns the result basic blocks.
  //
  // Breaks up the block at a call site into B1 and B2. Makes a deep copy of the
  // body of the callee. And appends the copied blocks to the result.
  //
  // Further modifications to broken up input block:
  // Adds a jump at the end of B1 to the entrypoint of the callee.
  // If the callee returns a value, all uses of the OpFunctionCall in the caller
  // are replaced with the returned value from the callee.
  //
  // Further modifications to blocks from the callee:
  // Replaces all uses of the formals with the actuals.
  // Replaces all return statements into a jump to B2.
  //
  std::vector<Block *> inlineFunction(Block *block) {
    std::vector<Block *> inlinedBody;

    while (true) {
      auto it_begin = block->begin();
      auto it_end = block->end();
      auto it = it_begin;

      while (it != it_end && (*it)->getOpCode() != FunctionCallInst::mOpCode) {
        it++;
      }

      if (it == it_end) {
        // Found no function calls in block
        break;
      }

      Block *B1 = new Block();
      B1->insert(B1->end(), it_begin, it);

      inlinedBody.push_back(B1);
        
      FunctionCallInst *call = static_cast<FunctionCallInst*>(*it);
      LabelInst *retLabel = mBuilder.MakeLabel();
      LabelInst *entryLabel;
      Instruction *retVal = inlineFunction(call, retLabel, &entryLabel,
                                           &inlinedBody);

      // Adds a branch at the end of B1 to jump to the beginning of the inlined
      // callee function
      B1->push_back(mBuilder.MakeBranch(entryLabel));

      Block *B2 = new Block();
      B2->push_back(retLabel);
      it++;  // Skip the call instruction
      B2->insert(B2->end(), it, it_end);

      // This must be done for the whole function
      if (retVal) {
        replaceUse(call, retVal);
        delete call;
      }

      delete block;

      block = B2;
    }

    inlinedBody.push_back(const_cast<Block*>(block));

    return inlinedBody;
  }

  // Replaces a function call with a clone of the body of the callee function.
  //
  // Returns the return value for the callee function.
  // Ouputs the label for the entry point of the callee, and appends callee body
  // to the body of the result inlined function.
  //
  // This also replaces all uses of the formals with the actuals, and replaces
  // all return statements in the inlinded body with jumps to retLabel.
  //
  Instruction *inlineFunction(const FunctionCallInst *call,
                              LabelInst *retLabel,
                              LabelInst **entryLabel,
                              std::vector<Block *> *inlinedBody) {
    // Finds the callee function definition and makes a deep copy
    const FunctionDefinition *callee = findFunctionDefinition(call);
    std::unique_ptr<FunctionDefinition> funcClone(callee->clone());
    auto &cloneBody = funcClone->getBody();

    inlinedBody->insert(inlinedBody->end(), cloneBody.begin(), cloneBody.end());
    cloneBody.clear();

    *entryLabel = (*cloneBody.begin())->getLabel();

    // Replaces all formal arguments with the actual arguments
    // FunctionCallInst::mOperand2 is the vector for arguments
    auto it_actual = call->mOperand2.cbegin();
    for (const FunctionParameterInst *formal : funcClone->getParams()) {
      IdRef ref = *it_actual++;
      replaceUse(formal, ref.mInstruction);
    }

    // Replaces each return instruction with a branch instruction jumping to
    // retLabel.
    // Also collects all return values, as well as the blocks where they are
    // returned from.

    std::vector<PairIdRefIdRef> retVals;

    for (Block *block : *inlinedBody) {
      for (size_t i = 0; i < block->size(); i++) {
        Instruction *inst = (*block)[i];
        if (inst->getOpCode() == ReturnValueInst::mOpCode) {
          auto retInst = static_cast<ReturnValueInst*>(inst);
          const auto &value = retInst->mOperand1;
          IdRef refLabel(block->getLabel());
          retVals.push_back(MakePairIdRefIdRef(value, refLabel));
        } else if (inst->getOpCode() != ReturnInst::mOpCode) {
          continue;
        }
        delete inst;
        (*block)[i] = mBuilder.MakeBranch(IdRef(retLabel));
      }
    }

    const size_t numRetVal = retVals.size();

    if (numRetVal == 0) {
      return nullptr;
    }

    if (numRetVal == 1) {
      return retVals[0].mField0.mInstruction;
    }

    // Return value should be a phi node if there are more than one
    // OpReturnValue instruction.

    const IdResultType &retType = call->mResultType;  // TODO: Can this be void?
    auto phi = mBuilder.MakePhi(retType);
    phi->mOperand1.swap(retVals);

    return phi;
  }

  // Returns the (already-inline-subsituted) definition of the callee function
  FunctionDefinition *findFunctionDefinition(const FunctionCallInst *call) {
    auto funcInst = static_cast<FunctionInst *>(call->mOperand1.mInstruction);
    auto it = mFuncToDef.find(funcInst);
    if (it == mFuncToDef.end()) {
      return nullptr;
    }
    return it->second;
  }

  void replaceUse(const Instruction *oldValue, const Instruction *newValue) {
    for (IdRef *ref : oldValue->getAllUses()) {
      ref->mId = newValue->getId();
      ref->mInstruction = const_cast<Instruction*>(newValue);
    }
  }

private:
  Module *mModule;
  Builder mBuilder;
  std::unique_ptr<WordStream> mStream;
  std::map<FunctionInst *, FunctionDefinition *> mFuncToDef;

  FunctionDefinition *mFuncDef;
  WorkNode *mCaller;
  // A list of all functions, intialized with those calling no others in the
  // front.
  WorkList mWorkList;
};

android::spirit::Pass *CreateSpiritInlinePass() {
  return new Inliner();
}

}  // namespace spirit
}  // namespace android
