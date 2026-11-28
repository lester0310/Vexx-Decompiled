struct AttackVector { float x, y, z; };
struct AttackBox { AttackVector low, high; };
struct AttackCandidates {
    char** begin;
    char** end;
    char** capacity;
    char* storage[300];
    AttackCandidates() : begin(storage), end(storage), capacity(storage + 300) {}
};
struct AttackPredicateEntry {
    short delta, unused;
    int (*call)(char*, char*);
};

extern "C" {
extern const float lbl_80276FCC;
extern int lbl_8030A908;

void fn_80166104(char*, AttackBox*);
void fn_8004FE84(char*, AttackCandidates*, AttackBox*, int);
char* Player__6CLevelCFi(char*, int);
int fn_800D3DC0(char*, AttackVector*, const AttackVector*, float, int);
void* fn_80250748(void*, void*, const void*);
void fn_8016527C(char*, char*, AttackVector*, int, char*);
char* fn_80250488(char*, char*);
}

extern "C" {
void fn_80166250(char* list, char* player, float dt) {
    AttackBox bounds;
    AttackCandidates candidates;
    int hasRun = 0;

    char* it = *(char**)(list + 4);
    char* end = *(char**)(list + 8);
    if (it == end) return;
    if ((unsigned int)end <= (unsigned int)it) return;

    do {
        float life = *(float*)(it + 36);
        int expired = 0;
        if (life > lbl_80276FCC) {
            life -= dt;
            *(float*)(it + 36) = life;
            if (life <= lbl_80276FCC) {
                expired = 1;
            }
        }
        if (!expired) {
            char* attack = *(char**)(it + 4);
            if (*(int*)(attack + 40) != 0) {
                if (hasRun == 0) {
                    fn_80166104(list, &bounds);
                    hasRun = 1;
                    fn_8004FE84(player, &candidates, &bounds, 0x401);
                }
                char* atk = *(char**)(it + 4);
                AttackVector* pos = (AttackVector*)(it + 24);
                char** candEnd = candidates.end;
                float radius = *(float*)(atk + 4);
                if (candidates.begin != candEnd) {
                    char col[4];
                    char minusOne = -1;
                    for (char** p = candidates.begin; p != candEnd; ++p) {
                        char* actor = *p;
                        int c1 = 0;
                        int f1 = 1;
                        if (!(*(unsigned int*)(actor + 0x40) & 0x80)) f1 = 0;
                        if (f1 != 0 && actor[0x2e] != 0) {
                            int f2 = 1;
                            if (*(void**)(actor + 0xa4) == 0) f2 = 0;
                            if (f2 != 0) c1 = 1;
                        }
                        if (c1 == 0) continue;
                        if (actor == *(char**)it) continue;
                        int f3 = 1;
                        if (!(*(unsigned int*)(actor + 0x34) & 2)) f3 = 0;
                        if (f3 != 0) continue;

                        AttackVector delta;
                        delta.x = *(float*)(actor + 72) - pos->x;
                        delta.y = *(float*)(actor + 76) - pos->y;
                        delta.z = *(float*)(actor + 80) - pos->z;
                        float distSq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
                        float radSum = *(float*)(actor + 84) + radius;
                        if (distSq >= radSum * radSum) continue;

                        int c2 = 0;
                        int f4 = 1;
                        if (!(*(unsigned int*)(actor + 0x40) & 0x80)) f4 = 0;
                        if (f4 != 0 && actor[0x2e] != 0) {
                            int f5 = 1;
                            if (*(void**)(actor + 0xa4) == 0) f5 = 0;
                            if (f5 != 0) c2 = 1;
                        }
                        if (c2 == 0) continue;

                        char* levelPlayer = Player__6CLevelCFi(player, 0);
                        int allowed = 0;

                        int c3 = 0;
                        int f6 = 1;
                        if (!(*(unsigned int*)(actor + 0x40) & 0x80)) f6 = 0;
                        if (f6 != 0 && actor[0x2e] != 0) {
                            int f7 = 1;
                            if (*(void**)(actor + 0xa4) == 0) f7 = 0;
                            if (f7 != 0) c3 = 1;
                        }

                        if (c3 != 0) {
                            int c4 = 0;
                            int f8 = 1;
                            if (!(*(unsigned int*)(levelPlayer + 0x40) & 0x80)) f8 = 0;
                            if (f8 != 0 && levelPlayer[0x2e] != 0) {
                                int f9 = 1;
                                if (*(void**)(levelPlayer + 0xa4) == 0) f9 = 0;
                                if (f9 != 0) c4 = 1;
                            }
                            if (c4 != 0) {
                                int f10 = 1;
                                if (!(*(unsigned int*)(levelPlayer + 0x34) & *(unsigned int*)(actor + 0x224))) f10 = 0;
                                if (f10 == 0) {
                                    int f11 = 1;
                                    if (!(*(unsigned int*)(levelPlayer + 0x34) & (*(unsigned int*)(actor + 0x21c) | *(unsigned int*)(actor + 0x220)))) f11 = 0;
                                    if (f11 != 0) {
                                        int f12 = 1;
                                        if (!(*(unsigned int*)(actor + 0x34) & *(unsigned int*)(levelPlayer + 0x224))) f12 = 0;
                                        if (f12 == 0) {
                                            int pred1 = 1;
                                            int f13 = 1;
                                            if (!(*(unsigned int*)(actor + 0x44) & 2)) f13 = 0;
                                            if (f13 != 0) {
                                                AttackPredicateEntry* entry = (AttackPredicateEntry*)(*(char**)(actor + 0x260) + 0xf0);
                                                if (entry->call(actor + entry->delta, levelPlayer) == 0) pred1 = 0;
                                            }
                                            if (pred1 != 0) {
                                                int pred2 = 1;
                                                int f14 = 1;
                                                if (!(*(unsigned int*)(levelPlayer + 0x44) & 2)) f14 = 0;
                                                if (f14 != 0) {
                                                    AttackPredicateEntry* entry2 = (AttackPredicateEntry*)(*(char**)(levelPlayer + 0x260) + 0xf0);
                                                    if (entry2->call(levelPlayer + entry2->delta, actor) == 0) pred2 = 0;
                                                }
                                                if (pred2 != 0) {
                                                    allowed = 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        if (allowed == 0) continue;

                        int index = fn_800D3DC0(actor, &delta, pos, radius, 64);
                        if (index < 0) continue;
                        char* victimPtr = actor;
                        void* searchLast = *(void**)(*(char**)it + 2016);
                        void* searchFirst = *(void**)(*(char**)it + 2012);
                        if (fn_80250748(searchFirst, searchLast, &victimPtr) != searchLast) continue;
                        if (lbl_8030A908 && *(int*)((char*)&lbl_8030A908 + 8)) {
                            col[3] = minusOne;
                            col[0] = minusOne;
                            col[1] = minusOne;
                            col[2] = minusOne;
                        }
                        fn_8016527C(atk, actor, &delta, index, *(char**)it);
                    }
                }
            }
        }

        if (expired) {
            it = fn_80250488(list, it);
        } else {
            it += 40;
        }
    } while (it != *(char**)(list + 8) && (unsigned int)*(char**)(list + 8) > (unsigned int)*(char**)(list + 4));
}
}
