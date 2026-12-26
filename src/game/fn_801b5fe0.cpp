struct vector3 {
    float x;
    float y;
    float z;
    vector3() {}
};

struct CActor;
template<class T>
struct safe_ptr {
    T* ptr;
    T* operator()() const;
};

extern safe_ptr<CActor> m_pCitadelRegion__Q26Bosses9CBaseYabu;
extern "C" {
extern const float lbl_802820DC;
extern const float lbl_802820E0;
extern const float lbl_802820E4;

float fn_801CC9C4(void*);
float x_frand__Fff(float, float);
void x_sincos__FfRfRf(float, float&, float&);
void Set__Q210CGeneralAi7CTargetFRC7vector3(void*, vector3*);
}

extern "C" void PickNewPatrolTarget__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFPC7vector3(void* self) {
    void* s = self;
    const float* p_e0 = &lbl_802820E0;
    const float* p_dc = &lbl_802820DC;
    float angle_rand = fn_801CC9C4(s);
    vector3 pos;
    vector3* p_pos = &pos;
    float base_f0 = *(float*)((char*)s + 656);
    float base_f31 = *(float*)((char*)s + 660);
    float f31 = base_f31 * angle_rand + base_f0;
    float f1 = x_frand__Fff(*p_e0, *p_dc);
    f31 = f31 * f1;
    float zero = *p_e0;
    p_pos->x = zero;
    p_pos->y = zero;
    p_pos->z = zero;
    float angles_0, angles_1;
    x_sincos__FfRfRf(x_frand__Fff(*p_e0, lbl_802820E4), angles_0, angles_1);
    pos.x = pos.x + f31 * angles_1;
    pos.z = pos.z + f31 * angles_0;
    CActor* act = m_pCitadelRegion__Q26Bosses9CBaseYabu();
    const vector3& act_pos = *(vector3*)((char*)act + 72);
    pos.x += act_pos.x;
    p_pos->y += act_pos.y;
    p_pos->z += act_pos.z;
    Set__Q210CGeneralAi7CTargetFRC7vector3((char*)s + 1340, p_pos);
    Set__Q210CGeneralAi7CTargetFRC7vector3((char*)s + 1368, p_pos);
}
