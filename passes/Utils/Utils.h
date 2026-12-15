#ifndef UTILS_H
#define UTILS_H

#include "llvm/IR/Attributes.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Module.h"
#include <llvm/Support/CommandLine.h>
#include <map>
#include <set>

using namespace llvm;
using LinkageMap = std::unordered_map<std::string, std::vector<StringRef>>;

enum class CudaRedundancy { None, Instructions, Kernel, Blocks, Threads };

extern bool AlternateMemMapEnabled;
extern std::string DuplicateSecName;
extern bool DebugEnabled;
extern bool ProfilingEnabled;
extern bool CudaModeEnabled;
extern CudaRedundancy CudaRedundancyPolicy;

// Given a Module MD, it returns true if CUDA is detected
bool moduleUsesCuda (Module &Md);

// Given a Use U, it returns true if the instruction is a PHI instruction
bool IsNotAPHINode (Use &U);

// Given a Use U, it returns true if the use is a global variable
bool IsGlobalStructOfFunctions (Use &U);

/**
 * TODO This function supports only one annotation for each function, multiple annotations are discarded, perhaps I can fix this lol
 * @param Md The module where to look for the annotations
 * @param FuncAnnotations A map of Function and StringRef where to put the annotations for each Function
 */
void getFuncAnnotations(Module &Md, std::map<Value*, StringRef> &FuncAnnotations);

// Inserts the names of the compiled functions as a csv into the file passed as parameter
void persistCompiledFunctions(std::set<Function*> &CompiledFuncs, const char* filename);

bool isCudaRuntimeFunction(Function &Fn);

bool isCuspisFunction(Function &Fn);

bool isReplicableCudaApi(Function &Fn);

bool isDeviceAllocator(Function &Fn);

bool isDeviceStub(Function &Fn);

bool isCudaLaunchConfiguration(Function &Fn);

bool shouldCompile(Function &Fn, 
    const std::map<Value*, StringRef> &FuncAnnotations,
    const std::set<Function*> &OriginalFunctions = std::set<Function*>());

DebugLoc findNearestDebugLoc(Instruction &I);

LinkageMap mapFunctionLinkageNames(const Module &M);
void printLinkageMap(const LinkageMap &linkageMap);
StringRef getLinkageName(const LinkageMap &linkageMap, const std::string &functionName);
bool isToDuplicateName(StringRef FnMangledName);
bool isToDuplicate(CallBase *CInstr);
bool isToDuplicateCudaMemcpy(CallBase *CInstr, bool CuspisIncluded, bool UsesNativeCudaRedundancy);
bool isToExcludeName(StringRef FnMangledName);

void createFtFuncs(Module &Md);

#endif