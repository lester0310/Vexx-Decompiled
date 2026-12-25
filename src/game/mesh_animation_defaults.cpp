// CMesh animation, transform defaults and shadow settings (0x800FB89C–0x800FBB90).

struct MeshResourceEntry {
    char pad[12];
    void* resource;
};

struct MeshAnimation {
    char pad[76];
    float duration;
};

struct MeshManager;
struct MeshManagerTable {
    char pad[32];
    short adjustment;
    short reserved;
    MeshAnimation* (*lookup)(void*, unsigned);
};

struct MeshManager {
    char pad[72];
    MeshManagerTable* table;
};

struct MeshHandle {
    unsigned id;
    MeshManager* manager;
};

struct MeshData {
    int unknown;
    MeshHandle* animations;
    char pad[40];
    int count;
};

struct MeshParts {
    int allocator;
    void** begin;
    void** end;
    void* const& at(unsigned i) const { return begin[i]; }
};

class CMesh {
public:
    int unknown;
    MeshData* data;
    void* animation;
    char pad[48];
    int shadowType;
    int field40;
    MeshParts parts;
    int capacity;
    int field54;

    int GetShadowType();
    void SetAnimation(const int& index);
    void SetShadowType(int type);
};

extern "C" {
extern const float lbl_8026ACF0, lbl_8026ACF4, lbl_8026ACF8, lbl_8026ACFC;
extern const float lbl_8026AD00, lbl_8026AD04, lbl_8026AD08;
extern float lbl_8026AD0C[];
MeshResourceEntry* GetResourceEntry__27TResourceManagerCFUi(MeshManager*, unsigned);
void LoopAtFrame__10CAnimTimerFi(void*, void*);
}

extern "C" {
// 0x800FB89C (4 bytes): fn_800FB89C
void fn_800FB89C() {
}
}

extern "C" {
// 0x800FB8A0 (8 bytes): fn_800FB8A0
int fn_800FB8A0() {
    return 0;
}
}

extern "C" {
// 0x800FB8A8 (60 bytes): fn_800FB8A8
int fn_800FB8A8(void*, int, float* out) {
    float value = lbl_8026ACF0;
    float* second = out + 3;
    float* third = out + 6;
    out[0] = out[1] = out[2] = value;
    second[0] = second[1] = second[2] = value;
    third[0] = third[1] = third[2] = value;
    return 1;
}
}

extern "C" {
// 0x800FB8E4 (8 bytes): fn_800FB8E4
int fn_800FB8E4() {
    return 0;
}
}

extern "C" {
// 0x800FB8EC (8 bytes): fn_800FB8EC
int fn_800FB8EC() {
    return -1;
}
}

extern "C" {
// 0x800FB8F4 (8 bytes): fn_800FB8F4
int fn_800FB8F4() {
    return -1;
}
}

// 0x800FB8FC (116 bytes): CMesh::SetAnimation
void CMesh::SetAnimation(const int& index) {
    int i = index;
    if (i < 0) return;
    int count = 0;
    if (data) count = data->count;
    if (i >= count) return;
    if (data) {
        MeshHandle& handle = data->animations[i];
        animation = GetResourceEntry__27TResourceManagerCFUi(handle.manager, handle.id)->resource;
    }
}

extern "C" {
// 0x800FB970 (4 bytes): SetAnimation__5CMeshFRCQ25x_std50vector_9CAnimData_Q25x_std21allocator_9CAnimData__
void SetAnimation__5CMeshFRCQ25x_std50vector_9CAnimData_Q25x_std21allocator_9CAnimData__() {
}
}

extern "C" {
// 0x800FB974 (4 bytes): SetAnimationPair__5CMeshFRC9CAnimDataRC9CAnimData
void SetAnimationPair__5CMeshFRC9CAnimDataRC9CAnimData() {
}
}

extern "C" {
// 0x800FB978 (4 bytes): SetAnimationPairDelta__5CMeshFf
void SetAnimationPairDelta__5CMeshFf() {
}
}

extern "C" {
// 0x800FB97C (8 bytes): GetCurrentAnimation__5CMeshCFv
int GetCurrentAnimation__5CMeshCFv() {
    return -1;
}
}

extern "C" {
// 0x800FB984 (12 bytes): GetCurrentAnimationTime__5CMeshCFv
float GetCurrentAnimationTime__5CMeshCFv() {
    return lbl_8026ACF4;
}
}

extern "C" {
// 0x800FB990 (12 bytes): GetCurrentAnimationDuration__5CMeshCFv
float GetCurrentAnimationDuration__5CMeshCFv() {
    return lbl_8026ACF8;
}
}

extern "C" {
// 0x800FB99C (8 bytes): GetCurrentAnimationPlayMode__5CMeshCFv
int GetCurrentAnimationPlayMode__5CMeshCFv() {
    return 0;
}
}

extern "C" {
// 0x800FB9A4 (128 bytes): GetAnimationDuration__5CMeshCFi
float GetAnimationDuration__5CMeshCFi(CMesh* self, int index) {
    MeshData* data = self->data;
    float duration = lbl_8026ACFC;
    if (data) {
        MeshAnimation* anim = 0;
        if (index != -1) {
            if (index >= 0 && index < data->count) {
                MeshHandle& handle = data->animations[index];
                MeshManager* manager = handle.manager;
                MeshManagerTable* table = manager->table;
                anim = table->lookup(reinterpret_cast<char*>(manager) + table->adjustment, handle.id);
            }
        }
        // Retail requires a valid index whenever mesh data is present.
        duration = anim->duration;
    }
    return duration;
}
}

extern "C" {
// 0x800FBA24 (28 bytes): GetCurrentAnimationFile__5CMeshCFv
void* GetCurrentAnimationFile__5CMeshCFv(CMesh* self) {
    if (self->data) return self->animation;
    return 0;
}
}

extern "C" {
// 0x800FBA40 (4 bytes): fn_800FBA40
void fn_800FBA40() {
}
}

extern "C" {
// 0x800FBA44 (4 bytes): fn_800FBA44
void fn_800FBA44() {
}
}

extern "C" {
// 0x800FBA48 (4 bytes): fn_800FBA48
void fn_800FBA48() {
}
}

extern "C" {
// 0x800FBA4C (4 bytes): fn_800FBA4C
void fn_800FBA4C() {
}
}

extern "C" {
// 0x800FBA50 (4 bytes): fn_800FBA50
void fn_800FBA50() {
}
}

extern "C" {
// 0x800FBA54 (4 bytes): fn_800FBA54
void fn_800FBA54() {
}
}

extern "C" {
// 0x800FBA58 (4 bytes): fn_800FBA58
void fn_800FBA58() {
}
}

extern "C" {
// 0x800FBA5C (8 bytes): fn_800FBA5C
int fn_800FBA5C() {
    return 0;
}
}

extern "C" {
// 0x800FBA64 (8 bytes): fn_800FBA64
int fn_800FBA64() {
    return 0;
}
}

extern "C" {
// 0x800FBA6C (4 bytes): fn_800FBA6C
void fn_800FBA6C() {
}
}

extern "C" {
// 0x800FBA70 (4 bytes): fn_800FBA70
void fn_800FBA70() {
}
}

extern "C" {
// 0x800FBA74 (8 bytes): fn_800FBA74
int fn_800FBA74() {
    return -1;
}
}

extern "C" {
// 0x800FBA7C (8 bytes): fn_800FBA7C
int fn_800FBA7C() {
    return 30;
}
}

extern "C" {
// 0x800FBA84 (24 bytes): fn_800FBA84
void fn_800FBA84(void*, float* out) {
    out[0] = out[1] = out[2] = lbl_8026AD00;
}
}

extern "C" {
// 0x800FBA9C (24 bytes): fn_800FBA9C
void fn_800FBA9C(void*, float* out) {
    out[0] = out[1] = out[2] = lbl_8026AD04;
}
}

extern "C" {
// 0x800FBAB4 (36 bytes): fn_800FBAB4
void fn_800FBAB4(void*, float* out) {
    out[0] = out[1] = out[2] = lbl_8026AD08;
    out[3] = lbl_8026AD0C[0];
}
}

// 0x800FBAD8 (8 bytes): CMesh::SetShadowType
void CMesh::SetShadowType(int type) {
    shadowType = type;
}

// 0x800FBAE0 (8 bytes): CMesh::GetShadowType
int CMesh::GetShadowType() {
    return shadowType;
}

extern "C" {
// 0x800FBAE8 (4 bytes): fn_800FBAE8
void fn_800FBAE8() {
}
}

extern "C" {
// 0x800FBAEC (4 bytes): fn_800FBAEC
void fn_800FBAEC() {
}
}

extern "C" {
// 0x800FBAF0 (4 bytes): fn_800FBAF0
void fn_800FBAF0() {
}
}

extern "C" {
// 0x800FBAF4 (4 bytes): fn_800FBAF4
void fn_800FBAF4() {
}
}

extern "C" {
// 0x800FBAF8 (8 bytes): fn_800FBAF8
int fn_800FBAF8() {
    return 1;
}
}

extern "C" {
// 0x800FBB00 (4 bytes): fn_800FBB00
void fn_800FBB00() {
}
}

extern "C" {
// 0x800FBB04 (4 bytes): fn_800FBB04
void fn_800FBB04() {
}
}

extern "C" {
// 0x800FBB08 (8 bytes): fn_800FBB08
int fn_800FBB08() {
    return 0;
}
}

extern "C" {
// 0x800FBB10 (8 bytes): fn_800FBB10
int fn_800FBB10() {
    return 0;
}
}

extern "C" {
// 0x800FBB18 (4 bytes): fn_800FBB18
void fn_800FBB18() {
}
}

extern "C" {
// 0x800FBB1C (8 bytes): fn_800FBB1C
void fn_800FBB1C(CMesh* self, int value) {
    self->field54 = value;
}
}

extern "C" {
// 0x800FBB24 (8 bytes): fn_800FBB24
int fn_800FBB24() {
    return 0;
}
}

extern "C" {
// 0x800FBB2C (4 bytes): fn_800FBB2C
void fn_800FBB2C() {
}
}

extern "C" {
// 0x800FBB30 (8 bytes): fn_800FBB30
int fn_800FBB30() {
    return -1;
}
}

extern "C" {
// 0x800FBB38 (88 bytes): SetMaterialPlayAndHoldAtFrame__5CMeshFii
void SetMaterialPlayAndHoldAtFrame__5CMeshFii(CMesh* self, int index, void* value) {
    if (index < 0) return;
    MeshParts& parts = self->parts;
    if (index < parts.end - parts.begin && parts.at(index))
        LoopAtFrame__10CAnimTimerFi(parts.at(index), value);
}
}
