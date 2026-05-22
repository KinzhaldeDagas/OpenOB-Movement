#pragma once

#include <cstdint>

namespace legstuff::obse {

using UInt32 = std::uint32_t;
using UInt16 = std::uint16_t;

enum ParamType : UInt32 {
    kParamType_Integer = 0x01,
    kParamType_Float = 0x02,
    kParamType_Actor = 0x06,
};

struct ParamInfo {
    const char* typeStr;
    UInt32 typeID;
    UInt32 isOptional;
};

struct ScriptEventList;
class TESObjectREFR;
class Script;

using CmdExecute = bool (*)(
    ParamInfo* paramInfo,
    void* scriptData,
    TESObjectREFR* thisObj,
    TESObjectREFR* containingObj,
    Script* scriptObj,
    ScriptEventList* eventList,
    double* result,
    UInt32* opcodeOffsetPtr);

using CmdParse = bool (*)(UInt32 numParams, ParamInfo* paramInfo, void* lineBuf, void* scriptBuf);
using CmdEval = bool (*)(TESObjectREFR* thisObj, void* arg1, void* arg2, double* result);

struct CommandInfo {
    const char* longName;
    const char* shortName;
    UInt32 opcode;
    const char* helpText;
    UInt16 needsParent;
    UInt16 numParams;
    ParamInfo* params;
    CmdExecute execute;
    CmdParse parse;
    CmdEval eval;
    UInt32 flags;
};

struct PluginInfo {
    enum : UInt32 { kInfoVersion = 3 };
    UInt32 infoVersion = kInfoVersion;
    const char* name = nullptr;
    UInt32 version = 0;
};

struct OBSEInterface {
    UInt32 obseVersion;
    UInt32 runtimeVersion;
    UInt32 editorVersion;
    UInt32 isEditor;
    bool (*RegisterCommand)(CommandInfo* info);
    void (*SetOpcodeBase)(UInt32 opcode);
    void* (*QueryInterface)(UInt32 id);
    UInt32 (*GetPluginHandle)();
    bool (*RegisterTypedCommand)(CommandInfo* info, UInt32 returnType);
    const char* (*GetOblivionDirectory)();
    bool (*GetPluginLoaded)(const char* pluginName);
    UInt32 (*GetPluginVersion)(const char* pluginName);
    UInt32 (*GetReleaseIndex)();
};

} // namespace legstuff::obse
