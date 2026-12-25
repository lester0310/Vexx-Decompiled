// Vexx (GJXP51): bosses_yabu_final_encounter
// 184 of 184 functions written; the unit notes list those that are not exact yet. Built with -mps-float.
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

struct Data_lbl_802823A0;
struct Data_lbl_802823A8;
struct Data_lbl_80282420;
struct Data_lbl_8028246C;
struct Data_lbl_802825C8;
struct Data_lbl_80282698;
struct Data_lbl_802BE838;
struct Data_lbl_8031EB48;
struct Data_lbl_8031EB58;
struct Argument0_fn_801BDA40;
struct Argument0_fn_801BDDC4;
struct Argument0_fn_801BDEA8;
struct Argument0_fn_801BFFBC;
struct Result_Player__6CLevelCFi;
struct Result_Player__6CLevelCFi_512;
struct Result_cl__Ct8safe_ptr1Z6CActor;
struct Result___nw__FUi;
struct Enemy;
struct Enemy324;
struct EnemyIn1168;
struct EnemyIn1664;

struct EnemyIn1664 {
    char unknown0[12];
    float field12;
    float DoEnemyIn16640() const;
};

struct EnemyIn1168 {
    float field0;
    float field4;
    float field8;
    void DoEnemyIn11680();
};

struct Data_lbl_802823A0 {
    int field0;
};

struct Data_lbl_8031EB58 {
    int field0;
};

struct Data_lbl_8028246C {
    int field0;
};

struct Data_lbl_80282698 {
    int field0;
};

struct Data_lbl_80282420 {
    int field0;
};

struct Data_lbl_8031EB48 {
    int field0;
};

struct Data_lbl_802BE838 {
    int field0;
};

struct Data_lbl_802825C8 {
    int field0;
};

struct Data_lbl_802823A8 {
    int field0;
};

struct Result___nw__FUi {
    char unknown0[608];
    int field608;
};

struct Enemy324 {
    int field0;
    char unknown4[12];
    float field16;
};

struct Result_Player__6CLevelCFi_512 {
    char unknown0[24];
    float field24;
};

struct Result_cl__Ct8safe_ptr1Z6CActor {
    char unknown0[1600];
    int field1600;
};

struct Argument0_fn_801BFFBC {
    char unknown0[88];
    int field88;
    char unknown92[1276];
    char field1368[4];
};

struct Argument0_fn_801BDEA8 {
    char unknown0[88];
    int field88;
    char unknown92[1276];
    char field1368[4];
};

struct Argument0_fn_801BDA40 {
    char unknown0[88];
    int field88;
    char unknown92[1276];
    char field1368[4];
};

struct Argument0_fn_801BDDC4 {
    char unknown0[88];
    int field88;
    char unknown92[1276];
    char field1368[4];
};

struct Result_Player__6CLevelCFiBase {
    char unknown0[72];
    float field72;
    char unknown76[4];
    float field80;
    char unknown84[428];
    Result_Player__6CLevelCFi_512* field512;
    char unknown516[92];
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54(void*, int, int, int);
};
struct Result_Player__6CLevelCFi : Result_Player__6CLevelCFiBase {
    float Get512_24Of() const;
};

struct Vector {
    float x, y, z;
};
struct Quaternion {
    float x, y, z, w;
};
struct Animation512 {
    int field0;
    float field4;
    char unknown8[16];
    float field24;
};
struct EnemyBase {
    char unknown0[50];
    unsigned char field50;
    char unknown51[21];
    float field72;
    char unknown76[4];
    float field80;
    char unknown84[4];
    int field88;
    char unknown92[16];
    unsigned char field108;
    char unknown109[63];
    float field172;
    char unknown176[68];
    int field244;
    Quaternion field248;
    Vector field264;
    char unknown276[48];
    Enemy324* field324;
    char unknown328[180];
    int field508;
    Animation512* field512;
    char unknown516[32];
    int field548;
    char unknown552[56];
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(int, Enemy*, int);
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual int Slot76(int);
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117(float);
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual void Slot192();
    virtual void Slot193();
    virtual void Slot194();
    virtual void Slot195();
    virtual void Slot196();
    virtual void Slot197();
    virtual void Slot198();
    virtual void Slot199();
    virtual void Slot200();
    virtual void Slot201();
    virtual void Slot202();
    virtual void Slot203();
    virtual void Slot204();
    virtual void Slot205();
    virtual void Slot206();
    virtual void Slot207();
    virtual void Slot208();
    virtual void Slot209();
    virtual void Slot210();
    virtual void Slot211();
    virtual void Slot212();
    virtual void Slot213();
    virtual void Slot214();
    virtual void Slot215();
    virtual void Slot216();
    virtual void Slot217();
    virtual void Slot218();
    virtual void Slot219();
    virtual void Slot220();
    virtual void Slot221();
    virtual void Slot222();
    virtual void Slot223();
    virtual void Slot224();
    virtual void Slot225();
    virtual void Slot226();
    virtual void Slot227();
    virtual void Slot228();
    virtual void Slot229();
    virtual void Slot230();
    virtual void Slot231();
    virtual void Slot232();
    virtual void Slot233();
    virtual void Slot234();
    virtual void Slot235();
    virtual int Slot236();
    virtual void Slot237();
    virtual void Slot238();
};
struct Enemy : EnemyBase {
    char unknown612[556];
    EnemyIn1168 field1168;
    char unknown1180[36];
    int field1216;
    char unknown1220[148];
    char field1368[4];
    char unknown1372[36];
    Vector field1408[2];
    char field1432[4];
    char unknown1436[44];
    int field1480;
    char unknown1484[4];
    float field1488;
    char field1492[4];
    char unknown1496[16];
    int field1512;
    int field1516;
    int field1520;
    int field1524;
    int field1528;
    int field1532;
    char unknown1536[4];
    int field1540;
    int field1544;
    int field1548;
    char field1552[12];
    char field1564[12];
    char field1576[12];
    Vector field1588;
    char unknown1600[4];
    int field1604;
    int field1608;
    int field1612;
    char unknown1616[16];
    float field1632;
    unsigned char field1636;
    unsigned char field1637;
    char unknown1638[26];
    EnemyIn1664 field1664;
    char unknown1680[4];
    int field1684;
    float field1688;
    int field1692;
    int field1696;
    char unknown1700[28];
    float field1728[5];
    float field1748[33];
    unsigned char unknown1880;
    unsigned char field1881;
    int HasNo324() const;
    int Get324_0() const;
    int Get324_0Of() const;
};

// The list of the wraiths that the boss follows, with a time for each. Its members are separate functions in retail.
struct WraithLink {
    WraithLink* next;
};
struct WraithPosition {
    WraithLink* link;
    bool operator!=(const WraithPosition& other) const { return link != other.link; }
    WraithPosition& operator++() {
        link = link->next;
        return *this;
    }
};
struct Wraith {
    char unknown0[1444];
    int field1444;
};
// A number that swings around a center.
extern "C" float x_frand__Fff(float, float);
extern "C" const float& sym_max_float(const float&, const float&);
struct Swing {
    float center, range, value, time;
    float Random() const { return center + x_frand__Fff(-range, range); }
    void Restart() {
        value = Random();
        value = sym_max_float(value, 0.0f);
        time = 0.0f;
    }
};
inline Vector& PositionOf(Enemy* self) { return *reinterpret_cast<Vector*>(&self->field72); }
inline const Vector& WaypointOf(Enemy* self) { return *reinterpret_cast<Vector*>(reinterpret_cast<char*>(self) + (self->field1480 * sizeof(Vector) + 1408)); }
inline float FrameOf(const Animation512* animation) { return animation ? animation->field4 : 0.0f; }
inline float ValueAtFrame(const float* values, Enemy* self) {
    int offset = ((int)FrameOf(self->field512) - 1) * 4;
    return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(values) + offset);
}
struct Parser;
struct Table;
struct WraithList {
    int unknown0;
};
extern "C" {
void sym_WraithsBegin(void* out, ...);
void sym_WraithsEnd(void* out, ...);
}
extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(Parser*, void*, const Table*);
int ParseProperty__9CCreatureFR15CTextFileParser(Enemy*, Parser*);
int ParseProperty__17CBaseShadowWraithFR15CTextFileParser(Enemy*, Parser*);
extern const Table lbl_8028213C, lbl_80281FC4, lbl_8028206C;
}
inline int ParseEnemy(Enemy* self, Parser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80281FC4) || ParseProperty__9CCreatureFR15CTextFileParser(self, parser))
        parsed = 1;
    return parsed;
}
inline int ParseGhost(Enemy* self, Parser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8028206C) || ParseProperty__17CBaseShadowWraithFR15CTextFileParser(self, parser))
        parsed = 1;
    return parsed;
}
inline int ParseYabu(Enemy* self, Parser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8028213C) || ParseEnemy(self, parser))
        parsed = 1;
    return parsed;
}

extern "C" {
int ParseProperty__Q26Bosses15CBaseNormalYabuFR15CTextFileParser(Enemy* self, Parser* parser);
int ParseProperty__Q36Bosses12CNormalYabu118CYabuShadowWraith2FR15CTextFileParser(Enemy* self, Parser* parser);
int ParseProperty__Q26Bosses12CMonsterYabuFR15CTextFileParser(Enemy* self, Parser* parser);
int ParseProperty__Q26Bosses12CNormalYabu1FR15CTextFileParser(Enemy* self, Parser* parser);
void HandleAttackFromPlayer__Q26Bosses15CBaseNormalYabuFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(Enemy* self, int kind, int value, float* damage);
void __dt__Q36Bosses12CNormalYabu118CYabuShadowWraith2Fv(Enemy* self, int flags);
void fn_801BE3AC(Enemy* self, int flags);
void sym_CSnicker_EnterSwoopAttack(Enemy* self);
void __dt__Q26Bosses15CBaseNormalYabuFv(Enemy* self, int flags);
void StartSpawnApproachTimers__Q26Bosses15CBaseNormalYabuFv(Enemy* self);
void EnterSummonWraithsToSelfMode__Q26Bosses12CNormalYabu1Fv(Enemy* self);
void fn_801BDF34(Enemy* self);
void AdvanceIdle2Mode__Q26Bosses15CBaseNormalYabuFf(Enemy* self);
void AdvanceDisappearMode__Q26Bosses15CBaseNormalYabuFf(Enemy* self, float seconds);
void AdvanceDisappearMode__Q26Bosses12CNormalYabu1Ff(Enemy* self, float seconds);
void EnterScreamMode__Q26Bosses15CBaseNormalYabuFv(Enemy* self);
Enemy* Make__Q36Bosses12CNormalYabu118CYabuShadowWraith2FPCcPCcPCc(int type, int name, int level);
void AdvanceAttackMode__Q36Bosses12CNormalYabu118CYabuShadowWraith2Ff(Enemy* self, float seconds);
void __dt__Q26Bosses12CNormalYabu1Fv(Enemy* self, int flags);
void HandleSummonDefeat__Q26Bosses12CNormalYabu1Fv(Enemy* self);
void EnterDisappearMode__Q26Bosses15CBaseNormalYabuFv(Enemy* self);
void EnterReappearMode__Q26Bosses12CNormalYabu1Fv(Enemy* self);
void sym_Bosses_CNormalYabu1_AdvanceSummonWraithsToSelf2Mode(Enemy* self);
void __dt__Q26Bosses12CMonsterYabuFv(Enemy* self, int flags);
void sym_Bosses_CMonsterYabu_HandleAllResourcesLoaded(Enemy* self, int argument1);
int AttemptSlapAttack__Q26Bosses12CMonsterYabuFf(Enemy* self, float range);
float TurningSpeed__Q26Bosses12CMonsterYabuCFv(Enemy* self);
void AdvanceStunnedMode__Q26Bosses12CMonsterYabuFf(Enemy* self);
void ExitAttackStabMode__Q26Bosses12CMonsterYabuFv(Enemy* self);
void ExitAttackSlapMode__Q26Bosses12CMonsterYabuFv(Enemy* self);
extern const Table lbl_8028213C, lbl_80281FC4, MemberProperties__Q36Bosses12CNormalYabu118CYabuShadowWraith2, lbl_8028206C, MemberProperties__Q26Bosses12CNormalYabu1, MemberProperties__Q26Bosses12CMonsterYabu;
extern const Table __vt__Q26Bosses15CBaseNormalYabu, __vt__Q26Bosses9CBaseYabu, __vt__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith, __vt__Q36Bosses12CNormalYabu118CYabuShadowWraith2, __vt__Q26Bosses12CNormalYabu1, __vt__Q26Bosses12CMonsterYabu, lbl_802825AC;
extern const char* lbl_802A7C88;
extern float MIN_SLAP_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_, MAX_SLAP_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_;
int GetProperty__15CTextFileParserFPvPC9CProperty(Parser*, void*, const Table*);
int ParseProperty__9CCreatureFR15CTextFileParser(Enemy*, Parser*);
int ParseProperty__17CBaseShadowWraithFR15CTextFileParser(Enemy*, Parser*);
void HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(Enemy*, int, int, float*);
void __dt__17CBaseShadowWraithFv(Enemy*, int);
void fn_801CF850(Enemy*, int);
void fn_80254E9C(void*, int);
void sym_t8safe_ptr1Z6CActor(void*, int);
Wraith* sym_WraithsActor(const WraithPosition&);
float* sym_WraithsInfo(const WraithPosition&);
float x_frand__Fff(float, float);
void SetPosition__6CActorFRC7vector3(Enemy*, const Vector&);
void* __nw__FUi(unsigned int);
Enemy* __ct__17CBaseShadowWraithFPCcPCcPCc(void*, int, int, int);
void __ct__17safe_ptr_6CActor_FP6CActor(void*, int);
float Alpha__6CActorCFv(Enemy*);
void AdvanceAttackMode__17CBaseShadowWraithFf(Enemy*, float);
int sym_empty_safe_ptr_list(void*);
void fn_8019BF50(void*, void*);
void GetReappearPoint__Q26Bosses15CBaseNormalYabuFR7vector3(Enemy*, Vector*);
Vector sym_BuildAngles(const Quaternion&);
// The rotation is a quaternion that is turned into angles when somebody asks for them.
inline Vector& AnglesOf(Enemy* self) {
    if (self->field244) {
        self->field244 = 0;
        self->field264 = sym_BuildAngles(self->field248);
    }
    return self->field264;
}
inline void SetByte943(Enemy* self, int value) { *(reinterpret_cast<char*>(self) + 943) = value; }
float fn_800D5650(Enemy*, void*);
void TransformIntoMonsterYabu__Q26Bosses12CNormalYabu1Fv(Enemy*);
void HeadTrackCallBack__Q26Bosses12CMonsterYabuFPC7matrix4PC7matrix4RC7vector3iPv();
void fn_800D62B8(Enemy*, int, void (*)(), Enemy*, int);
int FindHotPointIndex__14CActorTypeInfoCFPCc(int, const char*);
void __dt__6CActorFv(Enemy*, int);
const float& sym_max_float(const float&, const float&);
extern Data_lbl_802823A0 m_ModeHierarchy__Q36Bosses12CNormalYabu118CYabuShadowWraith2;
extern Data_lbl_802823A8 m_ModeTable__Q36Bosses12CNormalYabu118CYabuShadowWraith2;
extern Data_lbl_80282420 m_ModeHierarchy__Q26Bosses12CNormalYabu1;
extern Data_lbl_8028246C m_ModeTable__Q26Bosses12CNormalYabu1;
extern Data_lbl_802825C8 m_ModeHierarchy__Q26Bosses12CMonsterYabu;
extern Data_lbl_80282698 m_ModeTable__Q26Bosses12CMonsterYabu;
extern Data_lbl_802BE838 lbl_802BE838;
extern Data_lbl_8031EB48 m_pCitadelRegion__Q26Bosses9CBaseYabu;
extern Data_lbl_8031EB58 m_pYabu__Q26Bosses12CNormalYabu1;
extern int BEGIN_FADEOUT_CAUSE_NAME_2456;
extern int m_AllCreaturesAreBrainDead__9CCreature;
extern float MAX_STAB_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_;
void sym_CActor_SetAnimationMultiplier(int, int, float);
Result_Player__6CLevelCFi* Player__6CLevelCFi(int, int);
void SetRendered__6CActorFi(Enemy*, int);
void Update__6CActorFf(int, float);
Result_cl__Ct8safe_ptr1Z6CActor* __cl__Ct8safe_ptr1Z6CActor(void*);
void sym_ct__6CActorFPCcPCcPCc_800BA2D4(Result___nw__FUi*, int, int, int);
int __ct__Q26Bosses15CBaseNormalYabuFPCcPCcPCc(Result___nw__FUi*, int, int, int);
void __ct__Q26Bosses12CMonsterYabuFPCcPCcPCc(void*, int, int, int);
void ExitAriseMode__Q26Bosses12CMonsterYabuFv(int);
void EnterAttackJumpMode__Q26Bosses12CMonsterYabuFv(int);
void AdvanceAttackJumpMode__Q26Bosses12CMonsterYabuFf(int, float);
void AdvanceSlapMissMode__Q26Bosses12CMonsterYabuFf(int);
void EnterJumpTurnMode__Q26Bosses12CMonsterYabuFv(int);
void AdvanceJumpTurnMode__Q26Bosses12CMonsterYabuFf(int);
void EnterBattleIntroMode__Q26Bosses12CNormalYabu1Fv();
void AdvanceBattleIntroMode__Q26Bosses12CNormalYabu1Ff();
void ExitBattleIntroMode__Q26Bosses12CNormalYabu1Fv();
void EnterThrowSmallFireballMode__Q26Bosses12CNormalYabu1Fv(Enemy*);
void AdvanceThrowSmallFireballMode__Q26Bosses12CNormalYabu1Ff(Enemy*);
void ExitThrowSmallFireballMode__Q26Bosses12CNormalYabu1Fv();
void AdvanceSummonWraithsToSelfMode__Q26Bosses12CNormalYabu1Ff();
void ExitSummonWraithsToSelfMode__Q26Bosses12CNormalYabu1Fv();
void EnterSummonWraithsToSelf2Mode__Q26Bosses12CNormalYabu1Fv();
void ExitSummonWraithsToSelf2Mode__Q26Bosses12CNormalYabu1Fv();
void EnterSummonWraiths2Mode__Q26Bosses12CNormalYabu1Fv();
void AdvanceSummonWraiths2Mode__Q26Bosses12CNormalYabu1Ff(Enemy*);
void ExitSummonWraiths2Mode__Q26Bosses12CNormalYabu1Fv();
void EnterAriseMode__Q26Bosses12CMonsterYabuFv();
void AdvanceAriseMode__Q26Bosses12CMonsterYabuFf(Enemy*);
void EnterAttackStabMode__Q26Bosses12CMonsterYabuFv(int);
void AdvanceAttackStabMode__Q26Bosses12CMonsterYabuFf(Enemy*);
void EnterAttackSlapMode__Q26Bosses12CMonsterYabuFv(int);
void AdvanceAttackSlapMode__Q26Bosses12CMonsterYabuFf(Enemy*);
void EnterAttackSwatLeftMode__Q26Bosses12CMonsterYabuFv(int);
void AdvanceAttackSwatLeftMode__Q26Bosses12CMonsterYabuFf(Enemy*);
void ExitAttackSwatLeftMode__Q26Bosses12CMonsterYabuFv();
void EnterAttackSwatRightMode__Q26Bosses12CMonsterYabuFv(int);
void AdvanceAttackSwatRightMode__Q26Bosses12CMonsterYabuFf(Enemy*);
void ExitAttackSwatRightMode__Q26Bosses12CMonsterYabuFv();
void ExitAttackJumpMode__Q26Bosses12CMonsterYabuFv();
void EnterAttackLandMode__Q26Bosses12CMonsterYabuFv(Argument0_fn_801BFFBC*);
void AdvanceAttackLandMode__Q26Bosses12CMonsterYabuFf(int);
void ExitAttackLandMode__Q26Bosses12CMonsterYabuFv(int);
void EnterAttackInhaleMode__Q26Bosses12CMonsterYabuFv(int);
void AdvanceAttackInhaleMode__Q26Bosses12CMonsterYabuFf(int);
void ExitAttackInhaleMode__Q26Bosses12CMonsterYabuFv();
void EnterAttackFireBreatheMode__Q26Bosses12CMonsterYabuFv();
void AdvanceAttackFireBreatheMode__Q26Bosses12CMonsterYabuFf(int);
void ExitAttackFireBreatheMode__Q26Bosses12CMonsterYabuFv(int);
void EnterSlapHitMode__Q26Bosses12CMonsterYabuFv();
void AdvanceSlapHitMode__Q26Bosses12CMonsterYabuFf(int);
void ExitSlapHitMode__Q26Bosses12CMonsterYabuFv();
void EnterSlapMissMode__Q26Bosses12CMonsterYabuFv(int);
void ExitSlapMissMode__Q26Bosses12CMonsterYabuFv(int);
void EnterHitInFaceMode__Q26Bosses12CMonsterYabuFv(int);
void AdvanceHitInFaceMode__Q26Bosses12CMonsterYabuFf(int);
void ExitHitInFaceMode__Q26Bosses12CMonsterYabuFv();
void EnterHitInAssMode__Q26Bosses12CMonsterYabuFv();
void AdvanceHitInAssMode__Q26Bosses12CMonsterYabuFf(int);
void ExitHitInAssMode__Q26Bosses12CMonsterYabuFv();
void EnterOnBackMode__Q26Bosses12CMonsterYabuFv();
void AdvanceOnBackMode__Q26Bosses12CMonsterYabuFf(int);
void ExitOnBackMode__Q26Bosses12CMonsterYabuFv();
void EnterHitReactionMode__Q26Bosses12CMonsterYabuFv(int);
void AdvanceHitReactionMode__Q26Bosses12CMonsterYabuFf(int);
void ExitJumpTurnMode__Q26Bosses12CMonsterYabuFv(int);
void ExitHitReactionMode__Q26Bosses12CMonsterYabuFv();
void HandleCollisionWithPlayer__9CCreatureFR6CActorRC10CCollision(Enemy*, int);
void HandleAllResourcesLoaded__9CCreatureFP9CGeometry(Enemy*, int);
void EnterDieMode__9CCreatureFv(Enemy*);
void PlayAnimationOverlay__9CCreatureFQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(Enemy*, int, int, float);
void SetTargets__10CGeneralAiFP6CActor(Enemy*, int);
void ResetTargets__10CGeneralAiFv(Argument0_fn_801BFFBC*);
float ComputeAngleBetween__13CAngleBetweenCFv(EnemyIn1664*);
void fn_801D3518(void*, Result_Player__6CLevelCFi*);
void Set__Q210CGeneralAi7CTargetFRC7vector3(void*, int);
int AttemptToAttackActor__17CBaseShadowWraithFP6CActor(Enemy*, int);
void __dt__16CSimpleAnimationFv(int, int);
int empty__Q25x_std102list_Q25x_std27pair_17safe_ptr_6CActor__f__Q25x_std48allocator_Q25x_std27pair_17safe_ptr_6CActor__f___CFv(void*);
void link__t8safe_ptr1Z6CActorP6CActor(Data_lbl_8031EB58*, int);
}

inline void EnemyIn1168::DoEnemyIn11680() {
    (this)->field8 = 0.0f;
    (this)->field4 = 0.0f;
    (this)->field0 = 0.0f;
}
inline float EnemyIn1664::DoEnemyIn16640() const {
    return (this)->field12;
}
inline float Result_Player__6CLevelCFi::Get512_24Of() const { return field512 ? field512->field24 : 0.0f; }
inline int Enemy::HasNo324() const { return field324 == 0; }
inline int Enemy::Get324_0() const { return HasNo324() ? 0 : field324->field0; }
inline int Enemy::Get324_0Of() const { return field324 ? field324->field0 : 0; }

extern "C" {
void AdvanceVictory__Q26Bosses15CBaseNormalYabuFR6CActorf(Enemy* self) {
    self->Slot222();
}

void ExitVictory__Q26Bosses15CBaseNormalYabuFR6CActor(Enemy* self) {
    self->Slot223();
}

void __dt__Q26Bosses15CBaseNormalYabuFv(Enemy* self, int flags) {
    *reinterpret_cast<const Table**>(reinterpret_cast<char*>(self) + 608) = &__vt__Q26Bosses15CBaseNormalYabu;
    fn_80254E9C(self->field1492, 0);
    *reinterpret_cast<const Table**>(reinterpret_cast<char*>(self) + 608) = &__vt__Q26Bosses9CBaseYabu;
    fn_801CF850(self, flags);
}

int ParseProperty__Q26Bosses15CBaseNormalYabuFR15CTextFileParser(Enemy* self, Parser* parser) {
    return ParseYabu(self, parser);
}

void HandleAllResourcesLoaded__Q26Bosses15CBaseNormalYabuFP9CGeometry(Enemy* self, int argument1) {
    HandleAllResourcesLoaded__9CCreatureFP9CGeometry(self, argument1);
    self->Slot76(1);
}

void HandleAttackFromPlayer__Q26Bosses15CBaseNormalYabuFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(Enemy* self, int kind, int value, float* damage) {
    *damage = 0.0f;
    HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(self, kind, value, damage);
}

int AllYabuSpawnDead__Q26Bosses15CBaseNormalYabuCFv(Enemy* self) {
    return (empty__Q25x_std102list_Q25x_std27pair_17safe_ptr_6CActor__f__Q25x_std48allocator_Q25x_std27pair_17safe_ptr_6CActor__f___CFv(&self->field1492) != 0) && self->field1512 <= 0;
}

void StartSpawnApproachTimers__Q26Bosses15CBaseNormalYabuFv(Enemy* self) {
    WraithPosition position, end;
    sym_WraithsBegin(&position, self->field1492);
    sym_WraithsEnd(&end, self->field1492);
    for (; position != end; ++position) {
        Wraith* wraith = sym_WraithsActor(position);
        if (wraith && wraith->field1444) {
            wraith->field1444 = 0;
            *sym_WraithsInfo(position) = x_frand__Fff(0.0f, 1.0f);
        }
    }
}

void EnterIdleMode__Q26Bosses15CBaseNormalYabuFv(int argument0) {
    ResetTargets__10CGeneralAiFv(reinterpret_cast<Argument0_fn_801BFFBC*>(argument0));
}

void AdvanceIdleMode__Q26Bosses15CBaseNormalYabuFf() {
}

void ExitIdleMode__Q26Bosses15CBaseNormalYabuFv() {
}

void AdvanceTauntMode__Q26Bosses15CBaseNormalYabuFf(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(23);
    }
}

void ExitTauntMode__Q26Bosses15CBaseNormalYabuFv() {
}

void EnterIdle2Mode__Q26Bosses15CBaseNormalYabuFv(Argument0_fn_801BDA40* argument0) {
    int value18 = argument0->field88;
    fn_801D3518(&argument0->field1368, Player__6CLevelCFi(value18, 0));
}

void AdvanceIdle2Mode__Q26Bosses15CBaseNormalYabuFf(Enemy* self) {
    if (self->Slot236()) {
        self->Slot76(22);
    } else if (Player__6CLevelCFi(self->field88, 0)->Get512_24Of() > 0.0f) {
        if (self->field1532) {
            self->field1532 = 0;
            self->Slot76(13);
        }
    } else {
        self->field1532 = 1;
    }
}

void ExitIdle2Mode__Q26Bosses15CBaseNormalYabuFv() {
}

void fn_801BDB50(Enemy* self) {
    fn_801D3518(&self->field1368, 0);
    if (self->field1488 < 0.0f) {
        self->field1488 = 0.5f;
    }
    self->field1548 = 0;
}

void AdvanceDisappearMode__Q26Bosses15CBaseNormalYabuFf(Enemy* self, float seconds) {
    if (self->field108) {
        SetRendered__6CActorFi(self, 0);
        self->field548 |= 40;
        if (!self->field1548) {
            self->field1548 = 1;
            Vector position = PositionOf(self);
            position.y -= 3.0f;
            SetPosition__6CActorFRC7vector3(self, position);
        }
        self->field1488 -= seconds;
        if (self->field1488 < 0.0f) {
            Vector position = PositionOf(self);
            position.y += 3.0f;
            SetPosition__6CActorFRC7vector3(self, position);
            self->Slot76(25);
        }
    }
}

void ExitDisappearMode__Q26Bosses15CBaseNormalYabuFv(Enemy* self) {
    SetRendered__6CActorFi(self, 1);
    self->field548 = self->field548 & -41;
    self->field1488 = -1.0f;
}

void EnterVictoryMode__Q26Bosses15CBaseNormalYabuFv() {
}

void AdvanceVictoryMode__Q26Bosses15CBaseNormalYabuFf() {
}

void ExitVictoryMode__Q26Bosses15CBaseNormalYabuFv() {
}

void EnterSummonWraithsMode__Q26Bosses15CBaseNormalYabuFv(Enemy* self) {
    Set__Q210CGeneralAi7CTargetFRC7vector3(&self->field1368, reinterpret_cast<int>(__cl__Ct8safe_ptr1Z6CActor(&m_pCitadelRegion__Q26Bosses9CBaseYabu)) + 72);
    if (self->field1512 < 0) {
        self->field1512 = self->field1528;
    }
}

void AdvanceSummonWraithsMode__Q26Bosses15CBaseNormalYabuFf(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(21);
    }
}

void EnterInhibitPlayerMode__Q26Bosses15CBaseNormalYabuFv(Argument0_fn_801BDDC4* argument0) {
    int value18 = argument0->field88;
    Player__6CLevelCFi(value18, 0)->Slot54(argument0, 5, 0, 0);
    int value4c = argument0->field88;
    fn_801D3518(&argument0->field1368, Player__6CLevelCFi(value4c, 0));
}

void AdvanceInhibitPlayerMode__Q26Bosses15CBaseNormalYabuFf(Enemy* self) {
    const float limit = 1.25f;
    float value2cf13;
    if (self->field324 != 0) {
        value2cf13 = self->field324->field16;
    } else {
        value2cf13 = 0.0f;
    }
    if (value2cf13 > limit) {
        self->Slot76(24);
    }
}

void ExitInhibitPlayerMode__Q26Bosses15CBaseNormalYabuFv() {
}

void EnterPointMode__Q26Bosses15CBaseNormalYabuFv(Argument0_fn_801BDEA8* argument0) {
    int value18 = argument0->field88;
    fn_801D3518(&argument0->field1368, Player__6CLevelCFi(value18, 0));
}

void AdvancePointMode__Q26Bosses15CBaseNormalYabuFf(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(23);
    }
}

void fn_801BDF34(Enemy* self) {
    if (!self->field1540) {
        WraithPosition position, end;
        sym_WraithsBegin(&position, self->field1492);
        sym_WraithsEnd(&end, self->field1492);
        for (; position != end; ++position) {
            Wraith* wraith = sym_WraithsActor(position);
            if (wraith && wraith->field1444) {
                wraith->field1444 = 0;
                *sym_WraithsInfo(position) = x_frand__Fff(0.0f, 1.0f);
            }
        }
    }
    self->field1540 = 0;
}

void EnterScreamMode__Q26Bosses15CBaseNormalYabuFv(Enemy* self) {
    const float shortest = 2.0f;
    fn_801D3518(self->field1368, 0);
    const float spread = 0.5f;
    self->field1544 = 1;
    self->field1488 = shortest + x_frand__Fff(-spread, spread);
    self->field1516 = 0;
}

void AdvanceScreamMode__Q26Bosses15CBaseNormalYabuFf(Enemy* self) {
    if (self->field108 != 0) {
        int value20 = self->field1520;
        self->field1520 = value20 + 1;
        if (value20 + 1 >= self->field1524) {
            self->Slot238();
        }
        self->Slot76(24);
    }
}

void ExitScreamMode__Q26Bosses15CBaseNormalYabuFv() {
}

int ModeTable__Q36Bosses12CNormalYabu118CYabuShadowWraith2CFv() {
    return reinterpret_cast<int>(&m_ModeTable__Q36Bosses12CNormalYabu118CYabuShadowWraith2);
}

int ModeHierarchy__Q36Bosses12CNormalYabu118CYabuShadowWraith2CFv() {
    return reinterpret_cast<int>(&m_ModeHierarchy__Q36Bosses12CNormalYabu118CYabuShadowWraith2);
}

void __dt__Q36Bosses12CNormalYabu118CYabuShadowWraith2Fv(Enemy* self, int flags) {
    *reinterpret_cast<const Table**>(reinterpret_cast<char*>(self) + 608) = &__vt__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith;
    sym_t8safe_ptr1Z6CActor(self->field1432, 2);
    __dt__17CBaseShadowWraithFv(self, flags);
}

Enemy* Make__Q36Bosses12CNormalYabu118CYabuShadowWraith2FPCcPCcPCc(int type, int name, int level) {
    Enemy* self = static_cast<Enemy*>(__nw__FUi(1448));
    __ct__17CBaseShadowWraithFPCcPCcPCc(self, type, name, level);
    *reinterpret_cast<const Table**>(reinterpret_cast<char*>(self) + 608) = &__vt__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith;
    __ct__17safe_ptr_6CActor_FP6CActor(self->field1432, 0);
    *reinterpret_cast<int*>(reinterpret_cast<char*>(self) + 1444) = 1;
    *reinterpret_cast<const Table**>(reinterpret_cast<char*>(self) + 608) = &__vt__Q36Bosses12CNormalYabu118CYabuShadowWraith2;
    SetByte943(self, 0);
    *reinterpret_cast<int*>(reinterpret_cast<char*>(self) + 1428) = 0;
    return self;
}

int ParseProperty__Q36Bosses12CNormalYabu118CYabuShadowWraith2FR15CTextFileParser(Enemy* self, Parser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__Q36Bosses12CNormalYabu118CYabuShadowWraith2) || ParseGhost(self, parser))
        parsed = 1;
    return parsed;
}

void EnterPatrolOrNextBestMode__Q36Bosses12CNormalYabu118CYabuShadowWraith2Fv(Enemy* self) {
    self->Slot76(4);
}

void EnterApproachMode__Q36Bosses12CNormalYabu118CYabuShadowWraith2Fv() {
}

void AdvanceApproachMode__Q36Bosses12CNormalYabu118CYabuShadowWraith2Ff(Enemy* self) {
    Result_cl__Ct8safe_ptr1Z6CActor* value18 = __cl__Ct8safe_ptr1Z6CActor(&self->field1432);
    SetTargets__10CGeneralAiFP6CActor(self, value18->field1600);
    int value2c = value18->field1600;
    if (AttemptToAttackActor__17CBaseShadowWraithFP6CActor(self, value2c) != 0) {
        self->Slot13(6, self, BEGIN_FADEOUT_CAUSE_NAME_2456);
    }
}

void AdvanceAttackMode__Q36Bosses12CNormalYabu118CYabuShadowWraith2Ff(Enemy* self, float seconds) {
    const float limit = 0.05f;
    if (Alpha__6CActorCFv(self) < limit)
        self->Slot55();
    else
        AdvanceAttackMode__17CBaseShadowWraithFf(self, seconds);
}

void fn_801BE3AC(Enemy* self, int flags) {
    *reinterpret_cast<Data_lbl_802BE838**>(reinterpret_cast<char*>(self) + 608) = &lbl_802BE838;
    __dt__6CActorFv(self, flags);
}

int Make__Q36Bosses12CNormalYabu118CYabuSmallFireballFPCcPCcPCc(int argument0, int argument1, int argument2) {
    Result___nw__FUi* value20 = static_cast<Result___nw__FUi*>(operator new(616));
    sym_ct__6CActorFPCcPCcPCc_800BA2D4(value20, argument0, argument1, argument2);
    value20->field608 = reinterpret_cast<int>(&lbl_802BE838);
    return reinterpret_cast<int>(value20);
}

void fn_801BE438(int argument0, float number1) {
    Update__6CActorFf(argument0, number1);
}

int ModeTable__Q26Bosses12CNormalYabu1CFv() {
    return reinterpret_cast<int>(&m_ModeTable__Q26Bosses12CNormalYabu1);
}

int ModeHierarchy__Q26Bosses12CNormalYabu1CFv() {
    return reinterpret_cast<int>(&m_ModeHierarchy__Q26Bosses12CNormalYabu1);
}

void EnterBattleIntro__Q26Bosses12CNormalYabu1FR6CActor() {
    EnterBattleIntroMode__Q26Bosses12CNormalYabu1Fv();
}

void AdvanceBattleIntro__Q26Bosses12CNormalYabu1FR6CActorf() {
    AdvanceBattleIntroMode__Q26Bosses12CNormalYabu1Ff();
}

void ExitBattleIntro__Q26Bosses12CNormalYabu1FR6CActor() {
    ExitBattleIntroMode__Q26Bosses12CNormalYabu1Fv();
}

void EnterThrowSmallFireball__Q26Bosses12CNormalYabu1FR6CActor(Enemy* self) {
    EnterThrowSmallFireballMode__Q26Bosses12CNormalYabu1Fv(self);
}

void AdvanceThrowSmallFireball__Q26Bosses12CNormalYabu1FR6CActorf(Enemy* self) {
    AdvanceThrowSmallFireballMode__Q26Bosses12CNormalYabu1Ff(self);
}

void ExitThrowSmallFireball__Q26Bosses12CNormalYabu1FR6CActor() {
    ExitThrowSmallFireballMode__Q26Bosses12CNormalYabu1Fv();
}

void EnterSummonWraithsToSelf__Q26Bosses12CNormalYabu1FR6CActor(int argument0) {
    EnterSummonWraithsToSelfMode__Q26Bosses12CNormalYabu1Fv(reinterpret_cast<Enemy*>(argument0));
}

void AdvanceSummonWraithsToSelf__Q26Bosses12CNormalYabu1FR6CActorf() {
    AdvanceSummonWraithsToSelfMode__Q26Bosses12CNormalYabu1Ff();
}

void ExitSummonWraithsToSelf__Q26Bosses12CNormalYabu1FR6CActor() {
    ExitSummonWraithsToSelfMode__Q26Bosses12CNormalYabu1Fv();
}

void EnterSummonWraithsToSelf2__Q26Bosses12CNormalYabu1FR6CActor() {
    EnterSummonWraithsToSelf2Mode__Q26Bosses12CNormalYabu1Fv();
}

void AdvanceSummonWraithsToSelf2__Q26Bosses12CNormalYabu1FR6CActorf(int argument0) {
    sym_Bosses_CNormalYabu1_AdvanceSummonWraithsToSelf2Mode(reinterpret_cast<Enemy*>(argument0));
}

void ExitSummonWraithsToSelf2__Q26Bosses12CNormalYabu1FR6CActor() {
    ExitSummonWraithsToSelf2Mode__Q26Bosses12CNormalYabu1Fv();
}

void EnterSummonWraiths2__Q26Bosses12CNormalYabu1FR6CActor() {
    EnterSummonWraiths2Mode__Q26Bosses12CNormalYabu1Fv();
}

void AdvanceSummonWraiths2__Q26Bosses12CNormalYabu1FR6CActorf(Enemy* self) {
    AdvanceSummonWraiths2Mode__Q26Bosses12CNormalYabu1Ff(self);
}

void ExitSummonWraiths2__Q26Bosses12CNormalYabu1FR6CActor() {
    ExitSummonWraiths2Mode__Q26Bosses12CNormalYabu1Fv();
}

void __dt__Q26Bosses12CNormalYabu1Fv(Enemy* self, int flags) {
    *reinterpret_cast<const Table**>(reinterpret_cast<char*>(self) + 608) = &__vt__Q26Bosses12CNormalYabu1;
    sym_t8safe_ptr1Z6CActor(self->field1576, 2);
    sym_t8safe_ptr1Z6CActor(self->field1564, 2);
    sym_t8safe_ptr1Z6CActor(self->field1552, 2);
    *reinterpret_cast<const Table**>(reinterpret_cast<char*>(self) + 608) = &__vt__Q26Bosses15CBaseNormalYabu;
    fn_80254E9C(self->field1492, 0);
    *reinterpret_cast<const Table**>(reinterpret_cast<char*>(self) + 608) = &__vt__Q26Bosses9CBaseYabu;
    fn_801CF850(self, flags);
}

void Make__Q26Bosses12CNormalYabu1FPCcPCcPCc(int argument0, int argument1, int argument2) {
    Result___nw__FUi* value20 = static_cast<Result___nw__FUi*>(operator new(1640));
    link__t8safe_ptr1Z6CActorP6CActor(&m_pYabu__Q26Bosses12CNormalYabu1, __ct__Q26Bosses15CBaseNormalYabuFPCcPCcPCc(value20, argument0, argument1, argument2));
    __cl__Ct8safe_ptr1Z6CActor(&m_pYabu__Q26Bosses12CNormalYabu1);
}

int ParseProperty__Q26Bosses12CNormalYabu1FR15CTextFileParser(Enemy* self, Parser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__Q26Bosses12CNormalYabu1) || ParseYabu(self, parser))
        parsed = 1;
    return parsed;
}

void HandleSummonDefeat__Q26Bosses12CNormalYabu1Fv(Enemy* self) {
    self->Slot13(6, self, reinterpret_cast<int>(&lbl_802825AC));
    self->field1637 = 1;
    Result_Player__6CLevelCFi* player = Player__6CLevelCFi(self->field88, 0);
    if (sym_empty_safe_ptr_list(reinterpret_cast<char*>(player) + 2756) != 1)
        player->Slot54(self, 7, 0, 0);
    fn_8019BF50(player, __cl__Ct8safe_ptr1Z6CActor(&m_pCitadelRegion__Q26Bosses9CBaseYabu));
    self->field1636 = 1;
}

void fn_801BE8B8(Enemy* self) {
    self->field1604 = 4;
}

int CanInhibitPlayer__Q26Bosses12CNormalYabu1CFv(Enemy* self) {
    return (self->Get324_0() != 30) && (self->Get324_0() != 31) && (self->field1636 == 0);
}

void EnterBattleIntroMode__Q26Bosses12CNormalYabu1Fv() {
}

void AdvanceBattleIntroMode__Q26Bosses12CNormalYabu1Ff() {
}

void ExitBattleIntroMode__Q26Bosses12CNormalYabu1Fv() {
}

void AdvanceIdleMode__Q26Bosses12CNormalYabu1Ff(Enemy* self, float number1) {
    if (self->field1636 != 0) {
        if (self->field1632 < 0.0f) {
            self->field1632 = 0.0f;
        }
        float value34 = self->field1632;
        self->field1632 = value34 + number1;
        if (value34 + number1 > 3.0f) {
            self->Slot76(29);
        }
    }
}

void AdvanceDieMode__Q26Bosses12CNormalYabu1Ff(Enemy* self) {
    self->Slot55();
}

void EnterDisappearMode__Q26Bosses15CBaseNormalYabuFv(Enemy* self) {
    fn_801D3518(self->field1368, 0);
    if (self->field1488 < 0.0f)
        self->field1488 = 0.5f;
    self->field1548 = 0;
    if (!self->field1636) {
        GetReappearPoint__Q26Bosses15CBaseNormalYabuFR7vector3(self, &self->field1588);
    } else {
        self->field1588 = WaypointOf(self);
        self->field1588.y = PositionOf(self).y;
    }
}

// The body of AdvanceDisappearMode__Q26Bosses12CNormalYabu1Ff is an inline function in the original: its constants are loaded after the stores before them. INFERRED name.
inline void SinkAway(Enemy* self, float seconds) {
    if (self->field108) {
        SetRendered__6CActorFi(self, 0);
        self->field548 |= 40;
        if (!self->field1548) {
            self->field1548 = 1;
            Vector position = PositionOf(self);
            position.y -= 3.0f;
            SetPosition__6CActorFRC7vector3(self, position);
        }
        self->field1488 -= seconds;
        if (self->field1488 < 0.0f) {
            Vector position = PositionOf(self);
            position.y += 3.0f;
            SetPosition__6CActorFRC7vector3(self, position);
            self->Slot76(25);
        }
    }
}
void AdvanceDisappearMode__Q26Bosses12CNormalYabu1Ff(Enemy* self, float seconds) { SinkAway(self, seconds); }

void EnterReappearMode__Q26Bosses12CNormalYabu1Fv(Enemy* self) {
    Vector position = self->field1588;
    position.y = self->field172;
    SetPosition__6CActorFRC7vector3(self, position);
    self->field50 |= 2;
    Vector& angles = AnglesOf(self);
    angles.y += fn_800D5650(self, __cl__Ct8safe_ptr1Z6CActor(&m_pCitadelRegion__Q26Bosses9CBaseYabu));
    fn_801D3518(self->field1368, 0);
}

void ExitReappearMode__Q26Bosses12CNormalYabu1Fv() {
}

void EnterThrowSmallFireballMode__Q26Bosses12CNormalYabu1Fv(Enemy* self) {
    if (self->field1608 < 0) {
        int value20 = self->field88;
        fn_801D3518(&self->field1368, Player__6CLevelCFi(value20, 0));
        self->field1608 = 2;
    }
}

void AdvanceThrowSmallFireballMode__Q26Bosses12CNormalYabu1Ff(Enemy* self) {
    if (self->field108 != 0) {
        int value20 = self->field1608;
        self->field1608 = value20 - 1;
        if (value20 - 1 > 0) {
            self->Slot76(0);
            self->Slot76(28);
        } else {
            self->field1608 = -1;
            self->field1604 = self->field1604 - 1;
            self->Slot76(24);
            if (self->field1604 <= 0 && (self->field1612 == 0)) {
                self->field1612 = 1;
                self->field1528 = 3;
            }
        }
    }
}

void ExitThrowSmallFireballMode__Q26Bosses12CNormalYabu1Fv() {
}

void EnterSummonWraithsToSelfMode__Q26Bosses12CNormalYabu1Fv(Enemy* self) {
    WraithPosition position, end;
    sym_WraithsBegin(&position, self->field1492);
    sym_WraithsEnd(&end, self->field1492);
    for (; position != end; ++position) {
        Wraith* wraith = sym_WraithsActor(position);
        if (wraith && wraith->field1444) {
            wraith->field1444 = 0;
            *sym_WraithsInfo(position) = x_frand__Fff(0.0f, 1.0f);
        }
    }
}

void AdvanceSummonWraithsToSelfMode__Q26Bosses12CNormalYabu1Ff() {
}

void ExitSummonWraithsToSelfMode__Q26Bosses12CNormalYabu1Fv() {
}

void EnterSummonWraithsToSelf2Mode__Q26Bosses12CNormalYabu1Fv() {
}

void sym_Bosses_CNormalYabu1_AdvanceSummonWraithsToSelf2Mode(Enemy* self) {
    if (self->field108)
        TransformIntoMonsterYabu__Q26Bosses12CNormalYabu1Fv(self);
}

void ExitSummonWraithsToSelf2Mode__Q26Bosses12CNormalYabu1Fv() {
}

void EnterSummonWraiths2Mode__Q26Bosses12CNormalYabu1Fv() {
}

void AdvanceSummonWraiths2Mode__Q26Bosses12CNormalYabu1Ff(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(30);
    }
}

void ExitSummonWraiths2Mode__Q26Bosses12CNormalYabu1Fv() {
}

int ModeTable__Q26Bosses12CMonsterYabuCFv() {
    return reinterpret_cast<int>(&m_ModeTable__Q26Bosses12CMonsterYabu);
}

int ModeHierarchy__Q26Bosses12CMonsterYabuCFv() {
    return reinterpret_cast<int>(&m_ModeHierarchy__Q26Bosses12CMonsterYabu);
}

void EnterArise__Q26Bosses12CMonsterYabuFR6CActor() {
    EnterAriseMode__Q26Bosses12CMonsterYabuFv();
}

void AdvanceArise__Q26Bosses12CMonsterYabuFR6CActorf(Enemy* self) {
    AdvanceAriseMode__Q26Bosses12CMonsterYabuFf(self);
}

void ExitArise__Q26Bosses12CMonsterYabuFR6CActor(int argument0) {
    ExitAriseMode__Q26Bosses12CMonsterYabuFv(argument0);
}

void EnterAttackStab__Q26Bosses12CMonsterYabuFR6CActor(int argument0) {
    EnterAttackStabMode__Q26Bosses12CMonsterYabuFv(argument0);
}

void AdvanceAttackStab__Q26Bosses12CMonsterYabuFR6CActorf(Enemy* self) {
    AdvanceAttackStabMode__Q26Bosses12CMonsterYabuFf(self);
}

void ExitAttackStab__Q26Bosses12CMonsterYabuFR6CActor(Enemy* self) {
    ExitAttackStabMode__Q26Bosses12CMonsterYabuFv(self);
}

void EnterAttackSlap__Q26Bosses12CMonsterYabuFR6CActor(int argument0) {
    EnterAttackSlapMode__Q26Bosses12CMonsterYabuFv(argument0);
}

void AdvanceAttackSlap__Q26Bosses12CMonsterYabuFR6CActorf(Enemy* self) {
    AdvanceAttackSlapMode__Q26Bosses12CMonsterYabuFf(self);
}

void ExitAttackSlap__Q26Bosses12CMonsterYabuFR6CActor(Enemy* self) {
    ExitAttackSlapMode__Q26Bosses12CMonsterYabuFv(self);
}

void EnterAttackSwatLeft__Q26Bosses12CMonsterYabuFR6CActor(int argument0) {
    EnterAttackSwatLeftMode__Q26Bosses12CMonsterYabuFv(argument0);
}

void AdvanceAttackSwatLeft__Q26Bosses12CMonsterYabuFR6CActorf(Enemy* self) {
    AdvanceAttackSwatLeftMode__Q26Bosses12CMonsterYabuFf(self);
}

void ExitAttackSwatLeft__Q26Bosses12CMonsterYabuFR6CActor() {
    ExitAttackSwatLeftMode__Q26Bosses12CMonsterYabuFv();
}

void EnterAttackSwatRight__Q26Bosses12CMonsterYabuFR6CActor(int argument0) {
    EnterAttackSwatRightMode__Q26Bosses12CMonsterYabuFv(argument0);
}

void AdvanceAttackSwatRight__Q26Bosses12CMonsterYabuFR6CActorf(Enemy* self) {
    AdvanceAttackSwatRightMode__Q26Bosses12CMonsterYabuFf(self);
}

void ExitAttackSwatRight__Q26Bosses12CMonsterYabuFR6CActor() {
    ExitAttackSwatRightMode__Q26Bosses12CMonsterYabuFv();
}

void EnterSlapHit__Q26Bosses12CMonsterYabuFR6CActor() {
    EnterSlapHitMode__Q26Bosses12CMonsterYabuFv();
}

void AdvanceSlapHit__Q26Bosses12CMonsterYabuFR6CActorf(int argument0) {
    AdvanceSlapHitMode__Q26Bosses12CMonsterYabuFf(argument0);
}

void ExitSlapHit__Q26Bosses12CMonsterYabuFR6CActor() {
    ExitSlapHitMode__Q26Bosses12CMonsterYabuFv();
}

void EnterSlapMiss__Q26Bosses12CMonsterYabuFR6CActor(int argument0) {
    EnterSlapMissMode__Q26Bosses12CMonsterYabuFv(argument0);
}

void AdvanceSlapMiss__Q26Bosses12CMonsterYabuFR6CActorf(int argument0) {
    AdvanceSlapMissMode__Q26Bosses12CMonsterYabuFf(argument0);
}

void ExitSlapMiss__Q26Bosses12CMonsterYabuFR6CActor(int argument0) {
    ExitSlapMissMode__Q26Bosses12CMonsterYabuFv(argument0);
}

void EnterHitInFace__Q26Bosses12CMonsterYabuFR6CActor(int argument0) {
    EnterHitInFaceMode__Q26Bosses12CMonsterYabuFv(argument0);
}

void AdvanceHitInFace__Q26Bosses12CMonsterYabuFR6CActorf(int argument0) {
    AdvanceHitInFaceMode__Q26Bosses12CMonsterYabuFf(argument0);
}

void ExitHitInFace__Q26Bosses12CMonsterYabuFR6CActor() {
    ExitHitInFaceMode__Q26Bosses12CMonsterYabuFv();
}

void EnterHitInAss__Q26Bosses12CMonsterYabuFR6CActor() {
    EnterHitInAssMode__Q26Bosses12CMonsterYabuFv();
}

void AdvanceHitInAss__Q26Bosses12CMonsterYabuFR6CActorf(int argument0) {
    AdvanceHitInAssMode__Q26Bosses12CMonsterYabuFf(argument0);
}

void ExitHitInAss__Q26Bosses12CMonsterYabuFR6CActor() {
    ExitHitInAssMode__Q26Bosses12CMonsterYabuFv();
}

void EnterOnBack__Q26Bosses12CMonsterYabuFR6CActor() {
    EnterOnBackMode__Q26Bosses12CMonsterYabuFv();
}

void AdvanceOnBack__Q26Bosses12CMonsterYabuFR6CActorf(int argument0) {
    AdvanceOnBackMode__Q26Bosses12CMonsterYabuFf(argument0);
}

void ExitOnBack__Q26Bosses12CMonsterYabuFR6CActor() {
    ExitOnBackMode__Q26Bosses12CMonsterYabuFv();
}

void EnterHitReaction__Q26Bosses12CMonsterYabuFR6CActor(int argument0) {
    EnterHitReactionMode__Q26Bosses12CMonsterYabuFv(argument0);
}

void AdvanceHitReaction__Q26Bosses12CMonsterYabuFR6CActorf(int argument0) {
    AdvanceHitReactionMode__Q26Bosses12CMonsterYabuFf(argument0);
}

void ExitHitReaction__Q26Bosses12CMonsterYabuFR6CActor() {
    ExitHitReactionMode__Q26Bosses12CMonsterYabuFv();
}

void EnterAttackJump__Q26Bosses12CMonsterYabuFR6CActor(int argument0) {
    EnterAttackJumpMode__Q26Bosses12CMonsterYabuFv(argument0);
}

void AdvanceAttackJump__Q26Bosses12CMonsterYabuFR6CActorf(int argument0, float number1) {
    AdvanceAttackJumpMode__Q26Bosses12CMonsterYabuFf(argument0, number1);
}

void ExitAttackJump__Q26Bosses12CMonsterYabuFR6CActor() {
    ExitAttackJumpMode__Q26Bosses12CMonsterYabuFv();
}

void EnterAttackLand__Q26Bosses12CMonsterYabuFR6CActor(int argument0) {
    EnterAttackLandMode__Q26Bosses12CMonsterYabuFv(reinterpret_cast<Argument0_fn_801BFFBC*>(argument0));
}

void AdvanceAttackLand__Q26Bosses12CMonsterYabuFR6CActorf(int argument0) {
    AdvanceAttackLandMode__Q26Bosses12CMonsterYabuFf(argument0);
}

void ExitAttackLand__Q26Bosses12CMonsterYabuFR6CActor(int argument0) {
    ExitAttackLandMode__Q26Bosses12CMonsterYabuFv(argument0);
}

void EnterAttackInhale__Q26Bosses12CMonsterYabuFR6CActor(int argument0) {
    EnterAttackInhaleMode__Q26Bosses12CMonsterYabuFv(argument0);
}

void AdvanceAttackInhale__Q26Bosses12CMonsterYabuFR6CActorf(int argument0) {
    AdvanceAttackInhaleMode__Q26Bosses12CMonsterYabuFf(argument0);
}

void ExitAttackInhale__Q26Bosses12CMonsterYabuFR6CActor() {
    ExitAttackInhaleMode__Q26Bosses12CMonsterYabuFv();
}

void EnterAttackFireBreathe__Q26Bosses12CMonsterYabuFR6CActor() {
    EnterAttackFireBreatheMode__Q26Bosses12CMonsterYabuFv();
}

void AdvanceAttackFireBreathe__Q26Bosses12CMonsterYabuFR6CActorf(int argument0) {
    AdvanceAttackFireBreatheMode__Q26Bosses12CMonsterYabuFf(argument0);
}

void ExitAttackFireBreathe__Q26Bosses12CMonsterYabuFR6CActor(int argument0) {
    ExitAttackFireBreatheMode__Q26Bosses12CMonsterYabuFv(argument0);
}

void EnterJumpTurn__Q26Bosses12CMonsterYabuFR6CActor(int argument0) {
    EnterJumpTurnMode__Q26Bosses12CMonsterYabuFv(argument0);
}

void AdvanceJumpTurn__Q26Bosses12CMonsterYabuFR6CActorf(int argument0) {
    AdvanceJumpTurnMode__Q26Bosses12CMonsterYabuFf(argument0);
}

void ExitJumpTurn__Q26Bosses12CMonsterYabuFR6CActor(int argument0) {
    ExitJumpTurnMode__Q26Bosses12CMonsterYabuFv(argument0);
}

void __dt__Q26Bosses12CMonsterYabuFv(Enemy* self, int flags) {
    *reinterpret_cast<const Table**>(reinterpret_cast<char*>(self) + 608) = &__vt__Q26Bosses12CMonsterYabu;
    sym_t8safe_ptr1Z6CActor(&self->field1664, 2);
    *reinterpret_cast<const Table**>(reinterpret_cast<char*>(self) + 608) = &__vt__Q26Bosses9CBaseYabu;
    fn_801CF850(self, flags);
}

void Make__Q26Bosses12CMonsterYabuFPCcPCcPCc(int argument0, int argument1, int argument2) {
    __ct__Q26Bosses12CMonsterYabuFPCcPCcPCc(operator new(1888), argument0, argument1, argument2);
}

int ParseProperty__Q26Bosses12CMonsterYabuFR15CTextFileParser(Enemy* self, Parser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__Q26Bosses12CMonsterYabu) || ParseEnemy(self, parser))
        parsed = 1;
    return parsed;
}

void sym_Bosses_CMonsterYabu_HandleAllResourcesLoaded(Enemy* self, int argument1) {
    HandleAllResourcesLoaded__9CCreatureFP9CGeometry(self, argument1);
    fn_800D62B8(self, 6, HeadTrackCallBack__Q26Bosses12CMonsterYabuFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    self->field1692 = FindHotPointIndex__14CActorTypeInfoCFPCc(self->field508, lbl_802A7C88);
}

void HandleEndOfAnimationOverlay__Q26Bosses12CMonsterYabuFv(Enemy* self) {
    if (self->Get324_0Of() == 7) {
        if (self->field1688 > 2.5f) {
            if (self->field1216 != 0) {
                __dt__16CSimpleAnimationFv(self->field1216, 3);
            }
            self->field1216 = 0;
        } else {
            self->Slot76(0);
            self->Slot76(7);
        }
    }
}

int BounceAndDamagePlayerOnCollision__Q26Bosses12CMonsterYabuCFv() {
    return 0;
}

void HandleCollisionWithPlayer__Q26Bosses12CMonsterYabuFR6CActorRC10CCollision(Enemy* self, int argument1) {
    if (self->Get324_0Of() != 32) {
        HandleCollisionWithPlayer__9CCreatureFR6CActorRC10CCollision(self, argument1);
    }
}

int IsAbleToLeaveStunModeToEnter__Q26Bosses12CMonsterYabuCFi(int argument0, int argument1) {
    if (m_AllCreaturesAreBrainDead__9CCreature != 0) {
        return 0;
    }
    return (argument1 == 31) || (argument1 == 34);
}

inline float DistanceTo(EnemyIn1664& target) { return target.field12 < 0.0f ? ComputeAngleBetween__13CAngleBetweenCFv(&target) : target.field12; }
int AttemptSlapAttack__Q26Bosses12CMonsterYabuFf(Enemy* self, float range) {
    if (DistanceTo(self->field1664) < range) {
        Result_Player__6CLevelCFi* player = Player__6CLevelCFi(self->field88, 0);
        float x = self->field72 - player->field72;
        float z = self->field80 - player->field80;
        float distance = x * x + z * z;
        if (MIN_SLAP_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_ <= distance && distance <= MAX_SLAP_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_)
            return self->Slot76(21);
    }
    return 0;
}

int AttemptStabAttack__Q26Bosses12CMonsterYabuFv(Enemy* self) {
    float value20 = self->field1664.DoEnemyIn16640();
    float value30f1 = value20;
    if (value20 < 0.0f) {
        value30f1 = ComputeAngleBetween__13CAngleBetweenCFv(&self->field1664);
    }
    if (value30f1 < 1.0471976f) {
        int value40 = self->field88;
        Result_Player__6CLevelCFi* value48 = Player__6CLevelCFi(value40, 0);
        if ((self->field72 - value48->field72) * (self->field72 - value48->field72) + (self->field80 - value48->field80) * (self->field80 - value48->field80) < MAX_STAB_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_) {
            return self->Slot76(20);
        }
        return 0;
    }
    return 0;
}

float TurningSpeed__Q26Bosses12CMonsterYabuCFv(Enemy* self) {
    return ValueAtFrame(self->field1728, self);
}

float fn_801BF99C(Enemy* self) {
    return self->Get324_0Of() == 7 ? 3.5f : 5.5f;
}

void EnterIdleMode__Q26Bosses12CMonsterYabuFv(int argument0) {
    ResetTargets__10CGeneralAiFv(reinterpret_cast<Argument0_fn_801BFFBC*>(argument0));
}

void AdvanceIdleMode__Q26Bosses12CMonsterYabuFf() {
}

void ExitIdleMode__Q26Bosses12CMonsterYabuFv() {
}

void sym_CSnicker_EnterSwoopAttack(Enemy* self) {
    SetTargets__10CGeneralAiFP6CActor(self, reinterpret_cast<int>(Player__6CLevelCFi(self->field88, 0)));
}

void ExitApproachMode__Q26Bosses12CMonsterYabuFv(int argument0) {
    sym_CActor_SetAnimationMultiplier(argument0, 1, 1.0f);
}

void EnterFlankMode__Q26Bosses12CMonsterYabuFv(Enemy* self) {
    if (self->field1688 < 0.0f) {
        self->field1688 = 0.0f;
        self->field1684 = 8;
    }
    PlayAnimationOverlay__9CCreatureFQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(self, 8, 1, 1.0f);
}

void ExitFlankMode__Q26Bosses12CMonsterYabuFv(int argument0) {
    sym_CActor_SetAnimationMultiplier(argument0, 1, 1.0f);
}

void EnterStunnedMode__Q26Bosses12CMonsterYabuFv(Enemy* self) {
    self->field1168.DoEnemyIn11680();
}

void AdvanceStunnedMode__Q26Bosses12CMonsterYabuFf(Enemy* self) {
    float time = self->field324 ? self->field324->field16 : 0.0f;
    if (time > ValueAtFrame(self->field1748, self)) {
        self->field1881 = 1;
        self->Slot76(34);
    }
}

void ExitStunnedMode__Q26Bosses12CMonsterYabuFv() {
}

void EnterRecoverMode__Q26Bosses12CMonsterYabuFv() {
}

void AdvanceRecoverMode__Q26Bosses12CMonsterYabuFf(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(24);
    }
}

void ExitRecoverMode__Q26Bosses12CMonsterYabuFv(Enemy* self) {
    self->field1696 = 0;
}

void EnterTauntMode__Q26Bosses12CMonsterYabuFv() {
}

void AdvanceTauntMode__Q26Bosses12CMonsterYabuFf(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(1);
    }
}

void ExitTauntMode__Q26Bosses12CMonsterYabuFv() {
}

void EnterDieMode__Q26Bosses12CMonsterYabuFv(Enemy* self) {
    self->Slot117(0.0f);
    EnterDieMode__9CCreatureFv(self);
}

void EnterAriseMode__Q26Bosses12CMonsterYabuFv() {
}

void AdvanceAriseMode__Q26Bosses12CMonsterYabuFf(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(4);
    }
}

void EnterAttackStabMode__Q26Bosses12CMonsterYabuFv(int argument0) {
    ResetTargets__10CGeneralAiFv(reinterpret_cast<Argument0_fn_801BFFBC*>(argument0));
}

void AdvanceAttackStabMode__Q26Bosses12CMonsterYabuFf(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(4);
    }
}

void ExitAttackStabMode__Q26Bosses12CMonsterYabuFv(Enemy* self) {
    reinterpret_cast<Swing*>(reinterpret_cast<char*>(self) + 1616)->Restart();
}

void EnterAttackSlapMode__Q26Bosses12CMonsterYabuFv(int argument0) {
    ResetTargets__10CGeneralAiFv(reinterpret_cast<Argument0_fn_801BFFBC*>(argument0));
}

void AdvanceAttackSlapMode__Q26Bosses12CMonsterYabuFf(Enemy* self) {
    int choice74r4;
    if (self->field108 != 0) {
        int value20 = self->field88;
        Result_Player__6CLevelCFi* value28 = Player__6CLevelCFi(value20, 0);
        choice74r4 = value28->Get512_24Of() > 0.0f ? 28 : 29;
        self->Slot76(choice74r4);
    }
}

void ExitAttackSlapMode__Q26Bosses12CMonsterYabuFv(Enemy* self) {
    reinterpret_cast<Swing*>(reinterpret_cast<char*>(self) + 1632)->Restart();
}

void EnterAttackSwatLeftMode__Q26Bosses12CMonsterYabuFv(int argument0) {
    ResetTargets__10CGeneralAiFv(reinterpret_cast<Argument0_fn_801BFFBC*>(argument0));
}

void AdvanceAttackSwatLeftMode__Q26Bosses12CMonsterYabuFf(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(4);
    }
}

void ExitAttackSwatLeftMode__Q26Bosses12CMonsterYabuFv() {
}

void EnterAttackSwatRightMode__Q26Bosses12CMonsterYabuFv(int argument0) {
    ResetTargets__10CGeneralAiFv(reinterpret_cast<Argument0_fn_801BFFBC*>(argument0));
}

void AdvanceAttackSwatRightMode__Q26Bosses12CMonsterYabuFf(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(4);
    }
}

void ExitAttackSwatRightMode__Q26Bosses12CMonsterYabuFv() {
}

void ExitAttackJumpMode__Q26Bosses12CMonsterYabuFv() {
}

void EnterAttackLandMode__Q26Bosses12CMonsterYabuFv(Argument0_fn_801BFFBC* argument0) {
    ResetTargets__10CGeneralAiFv(argument0);
    int value1c = argument0->field88;
    fn_801D3518(&argument0->field1368, Player__6CLevelCFi(value1c, 0));
}
}
