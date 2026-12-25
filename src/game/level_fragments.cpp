// Vexx (GJXP51) - level_fragments
// Range: 0x80052C50 - 0x80052FE8
#include "game/particles_front_types.hpp"

extern "C" {
// 0x80052C50 (88 bytes): Update__15CLevelFragmentsFv
void Update__15CLevelFragmentsFv(FragmentList* self) {
    LevelFragment** it = self->begin;
    while (it != self->end) {
        if (*it != 0) Update__14CLevelFragmentFv(*it);
        ++it;
    }
}
}

extern "C" {
extern char* m_EmptyData__Q25x_std6string;
void resize__Q25x_std64vector_P14CLevelFragment_Q25x_std28allocator_P14CLevelFragment__FUiP14CLevelFragment(FragmentList* self, unsigned int size, LevelFragment* value);
}


// An empty string shares one global buffer.
struct NameString {
    char* data;

    NameString() : data(m_EmptyData__Q25x_std6string) {}
};

struct NewLevelFragment {
    void* field00;
    NameString name;
    NameString nickname;
    void* field0C;
    void* field10;
    void* field14;
    void* field18;

    NewLevelFragment() : field00(0), field0C(0), field10(0), field14(0), field18(0) {}
};

extern "C" {
// 0x80052CA8 (160 bytes): Add__15CLevelFragmentsFi
LevelFragment* Add__15CLevelFragmentsFi(FragmentList* self, int number) {
    if (number > self->size())
        resize__Q25x_std64vector_P14CLevelFragment_Q25x_std28allocator_P14CLevelFragment__FUiP14CLevelFragment(self, number, 0);
    LevelFragment* fragment = self->at(number - 1);
    if (fragment == 0) {
        fragment = reinterpret_cast<LevelFragment*>(new NewLevelFragment);
        const_cast<LevelFragment*&>(self->at(number - 1)) = fragment;
    }
    return fragment;
}
}

extern "C" {
// 0x80052D48 (104 bytes): FindByNickName__15CLevelFragmentsFPCc
LevelFragment* FindByNickName__15CLevelFragmentsFPCc(const FragmentList* self, const char* name) {
    int number = FindNumberByNickName__15CLevelFragmentsCFPCc(self, name);
    if (number != 0) {
        return self->GetByNumber(number);
    }
    return 0;
}
}

extern "C" {
// 0x80052DB0 (132 bytes): FindNumberByNickName__15CLevelFragmentsCFPCc
int FindNumberByNickName__15CLevelFragmentsCFPCc(const FragmentList* self, const char* name) {
    LevelFragment** entry = self->begin;
    int index = 0;
    goto checkEnd;
    for (;;) {
        {
            LevelFragment* fragment = *entry;
            if (fragment != 0 && x_stricmp__FPCcT0(fragment->nickname, name) == 0) {
                index = (entry - self->begin) + 1;
            }
        }
        ++entry;
        if (index != 0) {
            break;
        }
checkEnd:
        if (entry == self->end) {
            break;
        }
    }
    return index;
}
}

extern "C" {
// 0x80052E34 (92 bytes): UnloadActorResources__FP6CActor
void UnloadActorResources__FP6CActor(FragmentHierarchyNode* node) {
    UnloadGeometry__6CActorFv(node);
    node = node->GetFirstChild();
    if (node != 0) do { UnloadActorResources__FP6CActor(node); node = node->next; } while (node != 0);
}
}

extern "C" {
// 0x80052E90 (44 bytes): fn_80052E90
void fn_80052E90(int initialize, int priority) {
    if (priority != 0xFFFF) {
        return;
    }
    if (initialize != 0) {
        lbl_803078D0 = lbl_8025A6E4;
    }
}
}

extern "C" {
void __ct__4CFogFv(void* self);
}

struct PropertiesPart {
    char field0[60];

    PropertiesPart() { __ct__4CFogFv(this); }
};

struct FloatVector {
    float x, y, z;

    FloatVector() {}
    FloatVector(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};

class CLevelProperties {
    FloatVector gravity;
    float field12;
    float field16;
    int field20;
    int field24;
    NameString name28;
    NameString name32;
    int field36;
    int field40;
    NameString name44;
    PropertiesPart part;        // 48
    int field108;
    int field112;

public:
    CLevelProperties();
    // INFERRED: the name. Retail loads the constant of these members later than the constructor's own.
    void ClearSettings() {
        field12 = 1.0f;
        field16 = 1.0f;
        field20 = 0;
        field24 = 0;
        field36 = 0;
        field40 = 0;
    }
};

// 0x80052EBC (152 bytes): __ct__16CLevelPropertiesFv
// INFERRED: the name. Retail negates the loaded value.
static inline float StandardGravity() { return 9.8f; }

CLevelProperties::CLevelProperties() {
    ClearSettings();
    gravity.Set(0.0f, -StandardGravity(), 0.0f);
    field108 = -1;
    field112 = -1;
}

extern "C" {
// 0x80052F54 (104 bytes): ParseProperty__16CLevelPropertiesFR15CTextFileParser
int ParseProperty__4CFogFR15CTextFileParser(void*, void*);

int ParseProperty__16CLevelPropertiesFR15CTextFileParser(char* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__16CLevelProperties) != 0) {
        result = 1;
    } else if (ParseProperty__4CFogFR15CTextFileParser(self + 0x30, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80052FBC (44 bytes): fn_80052FBC
void fn_80052FBC() {
    fn_80052E90(1, 0xFFFF);
}
}
