#ifndef BUILDER_H
#define BUILDER_H

#if 1
// TODO: do not include. forward-declare.
#include "instructions.h"
#include "module.h"
#else
#include "core_defs.h"
class Entity;
class Module;
class EntryPointDefinition;
class DebugInfoSection;
class AnnotationSection;
class GlobalSection;
class FunctionDeclaration;
class Block;
class FunctionDefinition;
class Instruction;
#define HANDLE_INSTRUCTION(OPCODE, INST_CLASS) class INST_CLASS;
#include "instruction_dispatches_generated.h"
#undef HANDLE_INSTRUCTION
#endif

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

#endif // BUILDER_H
