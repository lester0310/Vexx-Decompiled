// Vexx (GJXP51) - Span Area 1: fn_8017d67c
// Address: 0x8017D67C - 0x8017D990 (size 0x314)
// Symbol: fn_8017D67C (fn_8017D67C)

struct vector3 {
    float X, Y, Z;
};

class CActor {
public:
    static vector3 m_ZeroVector;
};

class CCollision {};

class CPlayerObject {
public:
    int WallInFrontOfPlayer(const CCollision* col) const;
};

extern "C" {
    float x_sqrt__Ff(float);
    int fn_80179810(void* player, const vector3* normal, const float* maxAngle);

    int fn_8017D67C(void* self, const CCollision* col, void* other);
}

extern "C" int fn_8017D67C(void* self, const CCollision* col, void* other) {
    char* player = (char*)self;
    char* c = (char*)col;
    char* o = (char*)other;

    int ret = 0;
    int polyOk = 1;
    char* poly = *(char**)c;
    if (poly != 0) {
        polyOk = (poly[25] & 0x20) != 0;
    }

    int success = 0;
    if (polyOk) {
        float angleLimit = *(float*)(player + 1088) * 0.0174533f;
        if (fn_80179810(self, (const vector3*)(c + 36), &angleLimit)) {
            char* physics = *(char**)(player + 276);
            const vector3* pVel = (physics != 0) ? (const vector3*)(physics + 28) : &CActor::m_ZeroVector;
            vector3 vel = *pVel;

            float speed = x_sqrt__Ff(vel.X * vel.X + vel.Y * vel.Y + vel.Z * vel.Z);
            if (speed >= *(float*)(player + 1092) && *(unsigned int*)(player + 2464) > 10) {
                int canInteract = 0;

                bool oFlag = (*(int*)(o + 64) & 128) != 0;
                bool oValid = false;
                if (oFlag && o[46] != 0) {
                    bool oPtr = (*(void**)(o + 164) != 0);
                    if (oPtr) {
                        oValid = true;
                    }
                }

                if (oValid) {
                    bool pFlag = (*(int*)(player + 64) & 128) != 0;
                    bool pValid = false;
                    if (pFlag && player[46] != 0) {
                        bool pPtr = (*(void**)(player + 164) != 0);
                        if (pPtr) {
                            pValid = true;
                        }
                    }

                    if (pValid) {
                        bool modeMatch = (*(int*)(o + 540) & *(int*)(player + 52)) != 0;
                        if (modeMatch) {
                            bool noMask1 = ((*(int*)(player + 544) | *(int*)(player + 548)) & *(int*)(o + 52)) != 0;
                            if (!noMask1) {
                                bool noMask2 = ((*(int*)(o + 544) | *(int*)(o + 548)) & *(int*)(player + 52)) != 0;
                                if (!noMask2) {
                                    bool cb1Ok = true;
                                    bool hasCb1 = (*(int*)(o + 68) & 2) != 0;
                                    if (hasCb1) {
                                        char* r9 = *(char**)(o + 608);
                                        short offset = *(short*)(r9 + 240);
                                        typedef int (*Func)(void*, void*);
                                        Func fn = *(Func*)(r9 + 244);
                                        cb1Ok = (fn(o + offset, self) != 0);
                                    }

                                    if (cb1Ok) {
                                        bool cb2Ok = true;
                                        bool hasCb2 = (*(int*)(player + 68) & 2) != 0;
                                        if (hasCb2) {
                                            char* r9 = *(char**)(player + 608);
                                            short offset = *(short*)(r9 + 240);
                                            typedef int (*Func)(void*, void*);
                                            Func fn = *(Func*)(r9 + 244);
                                            cb2Ok = (fn(player + offset, other) != 0);
                                        }

                                        if (cb2Ok) {
                                            canInteract = 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                if (canInteract) {
                    bool locked = (*(int*)(player + 3376) != 0);
                    if (!locked) {
                        int f52 = *(int*)(o + 52);
                        bool isWall = (f52 & 2) != 0;
                        if (!isWall) {
                            isWall = (f52 & 256) != 0;
                        }

                        if (isWall) {
                            bool blocked = (*(int*)(o + 56) & 4) != 0;
                            if (!blocked) {
                                if (((CPlayerObject*)player)->WallInFrontOfPlayer(col)) {
                                    success = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (success) {
        ret = 1;
    }
    return ret;
}
