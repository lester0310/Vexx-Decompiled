// Vexx (GJXP51) - link
// Range: 0x80056184 - 0x80057438
#include "game/particles_front_types.hpp"

extern "C" {
// 0x80056184 (2764 bytes): fn_80056184
void fn_80056184() {
}
}

extern "C" {
// 0x80056C50 (356 bytes): ParseAndAddLinks__6CLinksFR15CTextFileParserQ25CLink18ParsingContextType
void ParseAndAddLinks__6CLinksFR15CTextFileParserQ25CLink18ParsingContextType() {
}
}

extern "C" {
// 0x80056DB4 (252 bytes): __dt__6CLinksFv
void __dt__6CLinksFv() {
}
}

extern "C" {
// 0x80056EB0 (504 bytes): fn_80056EB0
void fn_80056EB0() {
}
}

extern "C" {
// 0x800570A8 (160 bytes): __pp__18CLinkCauseIteratorFv
void __pp__18CLinkCauseIteratorFv(SceneLinkCauseIterator* self) {
    const SceneLinks* links = self->links;
    if (links == 0) {
        return;
    }

    const SceneLinkVector* entries = &links->entries;
    int count = entries->end - entries->begin;
    ++self->index;
    int found = 0;
    while (self->index < count) {
        SceneLink* link = entries->begin[self->index];
        if (self->type == 0 || link->cause->type == self->type) {
            self->current = link;
            found = 1;
        } else {
            ++self->index;
        }
        if (found != 0) {
            break;
        }
    }
    if (found == 0) {
        self->current = 0;
    }
}
}

extern "C" {
// 0x80057148 (48 bytes): fn_80057148
extern int _m_TotalCount__5CLink[2];

void fn_80057148(int initialize, int priority) {
    if (priority != 0xFFFF) {
        return;
    }
    if (initialize != 0) {
        _m_TotalCount__5CLink[0] = 0;
        _m_TotalCount__5CLink[1] = 0;
    }
}
}

extern "C" {
// 0x80057178 (68 bytes): fn_80057178
void fn_80057178(char* self) {
    void*& conditions = *reinterpret_cast<void**>(self + 0x20);
    if (conditions == 0) {
        conditions = fn_80057F88(static_cast<char*>(__nw__19CGameClassAllocatorUi(0x14)));
    }
}
}

extern "C" {
// 0x800571BC (64 bytes): __ct__6CLinksFv
void* __ct__6CLinksFv(char* self) {
    struct Allocator {};
    Allocator allocator;
    fn_0x8022AFA4(self + 8, &allocator);
    *reinterpret_cast<void**>(self + 4) = 0;
    return self;
}
}

extern "C" {
// 0x800571FC (172 bytes): Trigger__6CLinksFsR6CLevelP9CParticlePCv
void Trigger__6CLinksFsR6CLevelP9CParticlePCv() {
}
}

extern "C" {
// 0x800572A8 (184 bytes): Add__6CLinksFP5CLink
void Add__6CLinksFP5CLink() {
}
}

extern "C" {
// 0x80057360 (92 bytes): fn_80057360
bool fn_80057360(const SceneLinks* self, short type) {
    const SceneLinkVector* entries = &self->entries;
    SceneLink** begin = entries->begin;
    int count = entries->end - begin;
    bool found = false;
    int index = 0;
    SceneLink** entry = begin;
    while (index < count) {
        SceneLink* link = *entry;
        ++index;
        ++entry;
        found = link->cause->type == type;
        if (found) {
            break;
        }
    }
    return found;
}
}

extern "C" {
// 0x800573BC (80 bytes): Begin__18CLinkCauseIteratorFPC6CLinkss
bool Begin__18CLinkCauseIteratorFPC6CLinkss(SceneLinkCauseIterator* self, const SceneLinks* links, short type) {
    self->index = -1;
    self->links = links;
    self->type = type;
    __pp__18CLinkCauseIteratorFv(self);
    return self->current != 0;
}
}

extern "C" {
// 0x8005740C (44 bytes): fn_8005740C
void fn_8005740C() {
    fn_80057148(1, 0xFFFF);
}
}
