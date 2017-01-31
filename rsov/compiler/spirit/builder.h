#ifndef BUILDER_H
#define BUILDER_H

#include "instructions.h"
#include "module.h"

namespace android {
namespace spirit {

class Builder {
public:
  Module *MakeModule();
  EntryPointDefinition *MakeEntryPointDefinition(ExecutionModel execModel,
                                                 FunctionDefinition *func,
                                                 const char *name);
  DebugInfoSection *MakeDebugInfoSection();
  FunctionDefinition *MakeFunctionDefinition(Instruction *retType,
                                             FunctionControl ctrl,
                                             TypeFunctionInst *funcType);
  Block *MakeBlock();

#include "factory_methods_generated.h"
};

} // namespace spirit
} // namespace android

#endif // BUILDER_H
