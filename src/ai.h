#pragma once
#include "app.h"
enum AiOp : u8 { AO_APPLY, AO_OFF, AO_CHOOSE, AO_PICK, AO_RUN, AO_SET };

struct AiPick {
    int tweak = -1;
    AiOp op = AO_APPLY;
    int opt = -1;
    std::vector<int> items;
    int value = -1;
    std::wstring reason;
    bool sel = true;
    long long when = 0;
};

struct AiEvent { long long when = 0; std::string icon; std::wstring text; };

struct AiPreset {
    std::string id, base, option;
    std::wstring name, reason;
    std::vector<int> skip;
    std::vector<std::pair<unsigned, unsigned>> nv;
    long long when = 0;
};

struct Ai {
    std::vector<AiPick> picks; int focus=-1; double focusAt=0; bool focusScrolled=false;
    const AiPick* pickFor(int) const { return nullptr; }
    int toggleState(const Tweak&) const { return 0; }
    bool satisfied(const AiPick&) const { return true; }
    std::wstring describe(const AiPick&) const { return L""; }
    std::vector<int> presetsOf(int) const { return {}; }
    void focusOn(int){} void removePick(int){} void confirmPick(int){} void confirmPreset(int,bool){}
    bool deletePreset(int,std::wstring&){ return false; }
};
inline Ai g_ai;
bool copyText(const std::wstring& s);
