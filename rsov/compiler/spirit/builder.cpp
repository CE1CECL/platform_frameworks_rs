#include "builder.h"

#include "module.h"

namespace android {
namespace spirit {

Module *Builder::MakeModule() {
  Module *ret = new Module(this);
  ret->initialize();
  return ret;
}

EntryPointDefinition *
Builder::MakeEntryPointDefinition(ExecutionModel execModel,
                                  FunctionDefinition *func, const char *name) {
  return new EntryPointDefinition(this, execModel, func, name);
}

DebugInfoSection *Builder::MakeDebugInfoSection() {
  return new DebugInfoSection(this);
}

FunctionDefinition *
Builder::MakeFunctionDefinition(Instruction *retType, FunctionControl ctrl,
                                TypeFunctionInst *funcType) {
  FunctionInst *func = MakeFunction(retType, ctrl, funcType);
  FunctionEndInst *end = MakeFunctionEnd();
  return new FunctionDefinition(this, func, end);
}

Block *Builder::MakeBlock() {
  return new Block(this);
}

} // namespace spirit
} // namespace android
