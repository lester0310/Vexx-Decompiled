// Vexx (GJXP51) - level_fragments
// Range: 0x80052C50 - 0x80052FE8
#include "game/particles_front_types.hpp"

extern "C" {
// 0x80052C50 (88 bytes): fn_80052C50
void fn_80052C50(FragmentList* self) {
    LevelFragment** it = self->begin;
    while (it != self->end) {
        if (*it != 0) fn_80052670(*it);
        ++it;
    }
}
}

extern "C" {
// 0x80052CA8 (160 bytes): Add__15CLevelFragmentsFi
void Add__15CLevelFragmentsFi() {
}
}

extern "C" {
// 0x80052D48 (104 bytes): fn_80052D48
LevelFragment* fn_80052D48(const FragmentList* self, const char* name) {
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
// 0x80052E34 (92 bytes): fn_80052E34
void fn_80052E34(FragmentHierarchyNode* node) {
    fn_800D26A0(node);
    node = node->GetFirstChild();
    if (node != 0) do { fn_80052E34(node); node = node->next; } while (node != 0);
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
// 0x80052EBC (152 bytes): fn_80052EBC
void fn_80052EBC() {
}
}

extern "C" {
// 0x80052F54 (104 bytes): fn_80052F54
int fn_80125C18(void*, void*);

int fn_80052F54(char* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025A5D4) != 0) {
        result = 1;
    } else if (fn_80125C18(self + 0x30, parser) != 0) {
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
