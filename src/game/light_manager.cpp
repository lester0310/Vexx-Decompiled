// Lights and the light manager, 0x800DDCA0 - 0x800E0D24.
struct CProperty { const char* name; int type; int offset; const float* scale; };
struct Vector3 { float x, y, z; Vector3() {} Vector3(float a, float b, float c) : x(a), y(b), z(c) {} void set(float a, float b, float c) { x = a; y = b; z = c; } Vector3 copy() const { return *this; } float lengthSquared() const { return x * x + y * y + z * z; } float sum() const { return x + y + z; } };
inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
struct Parser {
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual const char* value();
    virtual int is(const char* name);
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual int vector(const char* name, Vector3& value);
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual int number(const char* name, unsigned* value);
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
};
struct Vector4 {
    float x, y, z, w;
    Vector4() {}
    Vector4(const Vector3& v, float d) : x(v.x), y(v.y), z(v.z), w(d) {}
    void set(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
    void clear() { x = y = z = w = 0.0f; }
    void assign(const Vector3& v, float d) { x = v.x; y = v.y; z = v.z; w = d; }
    void operator+=(const Vector4& v) { x += v.x; y += v.y; z += v.z; w += v.w; }
    void operator*=(float s) { x *= s; y *= s; z *= s; w *= s; }
};
inline Vector3 operator*(const Vector3& a, float s) { return Vector3(a.x * s, a.y * s, a.z * s); }
struct Material { char field0[8]; Vector3 ambient; };
struct MaterialManager { Material* material; };
extern "C" MaterialManager* _g_pMaterialManager;
struct Actor {
    char field0[46];
    unsigned char rendered;
    char field2F[25];
    Vector3 position;
    char field54[64];
    float size;
    char field98[456];
    const void* methods;
    int field264;
};
enum LightFlag { LIGHT_DYNAMIC = 2, LIGHT_STATIC = 1, LIGHT_POINT = 4, LIGHT_SUN = 8, LIGHT_AMBIENT = 32, LIGHT_ACCENT = 64, LIGHT_DIRECTIONAL = 128 };
struct Light : Actor {
    int status;
    int flags;
    int sunType;
    Vector3 shownColor, shownSpecular;
    float intensity;
    float distance, radius, field298;
    int dynamicOnly;
    char field2A0[32];
    Vector3 color, specular;
    void calculateColors() {
        float scale = intensity;
        shownColor.x = color.x * scale;
        shownColor.y = color.y * scale;
        shownColor.z = color.z * scale;
        shownSpecular.x = specular.x * scale;
        shownSpecular.y = specular.y * scale;
        shownSpecular.z = specular.z * scale;
    }
};
template <class T> struct Array { int allocator; T *begin, *end, *capacity; T& operator[](unsigned i) const { return begin[i]; } int size() const { return end - begin; } T* first() const { return begin; } T* last() const { return end; } T& back() const { return begin[size() - 1]; } };
struct Allocator { Allocator() {} };
class CLightManager;
typedef void (CLightManager::*LightSearch)();
struct MethodPointer { short delta, index; void* function; };
extern "C" {
Actor* __ct__6CActorFPCcPCcPCc_800BA2D4(Actor*, const char*, const char*, const char*);
void __dt__6CActorFv(Actor*, int);
void Update__6CActorFf(Actor*, float);
void* __nw__FUi(unsigned);
void __builtin_delete(void*);
int fn_800C9194(Actor*, Parser*);
int GetProperty__15CTextFileParserFPvPC9CProperty(Parser*, void*, const CProperty*);
void fn_800DDCA0(Light*);
extern const char lbl_802AB9F0[];
}
class CLightManager {
public:
    void SortWeight(float weight, int light, int kind, int node);
    MethodPointer search;
    Array<Light*> lights;
    Array<int> field18;
    Array<int> tree;
    Array<float> weights;
    int count, capacity;
    int& lightAt(unsigned i) { return tree[i]; }
    int& kindAt(unsigned i) { return tree[i + capacity]; }
    int& leftAt(unsigned i) { return tree[capacity * 2 + i]; }
    int& rightAt(unsigned i) { return tree[capacity * 3 + i]; }
};
extern "C" {
void fn_800DDCA0(Light* self) {
    unsigned none = 0;
    float black = none;
    self->color.set(black, black, black);
    self->specular.set(black, black, black);
    self->shownColor = Vector3(black, black, black);
    self->shownSpecular = Vector3(black, black, black);
    self->status = 0;
    self->flags = 0;
    self->sunType = 0;
    self->distance = black;
    self->radius = black;
    self->intensity = 0.5f;
    self->field298 = black;
    self->dynamicOnly = 0;
}

extern const CProperty lbl_802688C4[] = {
    {"Status", 8, 0x268, 0},
    {"SunType", 14, 0x270, 0},
    {"LightIntensity", 13, 0x28C, 0},
    {"Distance", 13, 0x290, 0},
    {"Radius", 13, 0x294, 0},
    {"DynamicOnly", 8, 0x29C, 0},
    {0, 0, 0, 0},
};

int fn_800DDD6C(Light* self, Parser* parser) {
    int found = 0;
    unsigned value = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_802688C4)) {
        if (parser->is("LightIntensity")) self->calculateColors();
        found = 1;
    } else if (parser->number("LightColor", &value)) {
        self->color.set((value & 0xff) / 255.0f, ((value >> 8) & 0xff) / 255.0f, ((value >> 16) & 0xff) / 255.0f);
        self->calculateColors();
        found = 1;
    } else if (parser->number("SpecularColor", &value)) {
        self->specular.set((value & 0xff) / 255.0f, ((value >> 8) & 0xff) / 255.0f, ((value >> 16) & 0xff) / 255.0f);
        self->calculateColors();
        found = 1;
    } else if (fn_800C9194(self, parser)) found = 1;
    if (self->dynamicOnly) self->flags = 261;
    return found;
}
}

void CLightManager::SortWeight(float weight, int light, int kind, int node) {
    if (!count) {
        weights[0] = weight;
        lightAt(0) = light;
        kindAt(0) = kind;
        leftAt(0) = -1;
        rightAt(0) = -1;
        ++count;
    } else if (weight > weights[node]) {
        if (leftAt(node) == -1) {
            weights[count] = weight;
            lightAt(count) = light;
            kindAt(count) = kind;
            leftAt(count) = -1;
            rightAt(count) = -1;
            leftAt(node) = count;
            ++count;
        } else SortWeight(weight, light, kind, leftAt(node));
    } else {
        if (rightAt(node) == -1) {
            weights[count] = weight;
            lightAt(count) = light;
            kindAt(count) = kind;
            leftAt(count) = -1;
            rightAt(count) = -1;
            rightAt(node) = count;
            ++count;
        } else SortWeight(weight, light, kind, rightAt(node));
    }
}

extern "C" {
int fn_800DE240(CLightManager* self, unsigned node, int* lowest) {
    if (self->leftAt(node) != -1) self->rightAt(fn_800DE240(self, self->leftAt(node), lowest)) = node;
    else *lowest = node;
    int highest;
    if (self->rightAt(node) != -1) {
        int next;
        highest = fn_800DE240(self, self->rightAt(node), &next);
        self->rightAt(node) = next;
    } else highest = node;
    return highest;
}

inline void add(Vector3& to, const Vector3& v) { to.x += v.x; to.y += v.y; to.z += v.z; }
inline void scale(Vector3& v, float s) { v.set(v.x * s, v.y * s, v.z * s); }

int fn_800DF968(CLightManager* self, int dynamicOnly, const Vector3& point, float radius, Vector3& position, Vector3& color, Vector3& specular) {
    float total = 0.0f;
    position.set(0.0f, 0.0f, 0.0f);
    color.set(0.0f, 0.0f, 0.0f);
    specular.set(1.0f, 1.0f, 1.0f);
    Vector3 above(0.0f, 100.0f, 0.0f);
    for (unsigned i = 0; i < self->lights.size(); ++i) {
        const Light* light = self->lights[i];
        if (light && light->rendered && !(light->flags & (LIGHT_AMBIENT | LIGHT_ACCENT)) && (!dynamicOnly || light->flags & LIGHT_DYNAMIC)) {
            float weight;
            if (light->flags & LIGHT_DIRECTIONAL) {
                Vector3 away = light->position.copy();
                away.x = away.x * 100.0f + point.x;
                away.y = away.y * 100.0f + point.y;
                away.z = away.z * 100.0f + point.z;
                weight = light->shownColor.x + light->shownColor.y + light->shownColor.z;
                Vector3 weighted(away.x * weight, away.y * weight, away.z * weight);
                add(position, weighted);
                total += weight;
                add(color, light->shownColor);
                add(specular, light->shownSpecular);
            } else {
                Vector3 away;
                Vector3 at = light->position.copy();
                float falloff;
                if (light->flags & LIGHT_SUN) falloff = 1.0f;
                else {
                    away = at - point;
                    float distance = away.lengthSquared() - radius * radius;
                    if (distance < 0.0f) distance = 0.0f;
                    float reach = light->size * 0.5f;
                    reach *= reach;
                    falloff = 0.0f;
                    if (distance < reach) {
                        float t = 1.0f - distance / reach;
                        falloff = (((14.222f * t - 23.1111f) * t + 8.8888f) * t + 1.0f) * t;
                    }
                }
                if (falloff > 0.0f) {
                    weight = light->shownColor.x + light->shownColor.y + light->shownColor.z;
                    weight *= falloff;
                    total += weight;
                    Vector3 weighted(at.x * weight, at.y * weight, at.z * weight);
                    add(position, weighted);
                    add(color, light->shownColor);
                    add(specular, light->shownSpecular);
                }
            }
        }
    }
    if (self->lights.last() <= self->lights.first() || total == 0.0f) {
        position.set(above.x, above.y, above.z);
        specular.set(0.0f, 0.0f, 0.0f);
        color.set(1.0f, 1.0f, 1.0f);
        return 0;
    }
    float inverse = 1.0f / total;
    scale(position, inverse);
    scale(color, inverse);
    scale(specular, inverse);
    return 1;
}

int fn_800DFE60(CLightManager* self, int mode, const Vector3& point, Vector4* positions, Vector4* colors, Vector4* speculars) {
    int dynamicOnly = mode == 1;
    int count = self->lights.size();
    int i;
    if (!count) {
        if (dynamicOnly) {
            for (i = 0; i < 4; ++i) {
                colors[i].set(0.0f, 0.0f, 0.0f, 1.0f);
                speculars[i].set(0.0f, 0.0f, 0.0f, 1.0f);
            }
        } else {
            for (i = 0; i < 4; ++i) {
                colors[i].set(1.0f, 1.0f, 1.0f, 1.0f);
                speculars[i].set(1.0f, 1.0f, 1.0f, 1.0f);
            }
        }
        positions[0].set(0.0f, 0.0f, -10000.0f, 1000000.0f);
        positions[1].set(10000.0f, 10000.0f, 0.0f, 1000000.0f);
        positions[2].set(-10000.0f, 10000.0f, 0.0f, 1000000.0f);
        return 3;
    }
    float weights[4];
    for (i = 0; i < 4; ++i) {
        weights[i] = 0.0f;
        positions[i].clear();
        colors[i].clear();
        speculars[i].set(0.0f, 0.0f, 0.0f, 1.0f);
    }
    int used = 0;
    for (unsigned n = 0; n < count; ++n) {
        const Light* light = self->lights[n];
        if (light && light->rendered && (mode == 3 || !(light->flags & LIGHT_ACCENT))) {
            if (light->flags & LIGHT_AMBIENT) {
                Vector3& ambient = _g_pMaterialManager->material->ambient;
                ambient.set(light->shownColor.x, light->shownColor.y, light->shownColor.z);
            } else if (!dynamicOnly || light->flags & LIGHT_DYNAMIC) {
                int slot = !dynamicOnly;
                if (light->flags & LIGHT_ACCENT) slot = 2;
                else if (light->flags & LIGHT_STATIC) slot = 0;
                float weight;
                if (light->flags & LIGHT_DIRECTIONAL) {
                    Vector3 away = light->position.copy();
                    Vector4 value;
                    away.x = away.x * 100.0f + point.x;
                    away.y = away.y * 100.0f + point.y;
                    away.z = away.z * 100.0f + point.z;
                    ++used;
                    weight = light->shownColor.x + light->shownColor.y + light->shownColor.z;
                    weights[slot] += weight;
                    Vector4 weighted;
                    weighted.x = away.x * weight;
                    weighted.y = away.y * weight;
                    weighted.z = away.z * weight;
                    value.x = weighted.x;
                    value.y = weighted.y;
                    value.z = weighted.z;
                    value.w = 1.0f;
                    positions[slot] += value;
                    positions[slot].w += 100000000.0f;
                    const Vector3& shown = light->shownColor;
                    value.x = shown.x;
                    value.y = shown.y;
                    value.z = shown.z;
                    value.w = 1.0f;
                    colors[slot] += value;
                    const Vector3& shine = light->shownSpecular;
                    value.x = shine.x;
                    value.y = shine.y;
                    value.z = shine.z;
                    value.w = 1.0f;
                    speculars[slot] += value;
                } else {
                    Vector3 away;
                    Vector3 at = light->position.copy();
                    Vector4 value;
                    float reach, falloff;
                    if (light->flags & LIGHT_SUN) {
                        falloff = 1.0f;
                        reach = 1000000.0f;
                    } else {
                        away = at - point;
                        float distance = away.lengthSquared();
                        reach = light->size * 0.5f;
                        falloff = 0.0f;
                        float reachSquared = reach * reach;
                        if (distance < reachSquared) {
                            float t = 1.0f - distance / reachSquared;
                            falloff = (((14.222f * t - 23.1111f) * t + 8.8888f) * t + 1.0f) * t;
                        }
                    }
                    if (falloff > 0.05f) {
                        weight = light->shownColor.x + light->shownColor.y + light->shownColor.z;
                        weight *= falloff;
                        weights[slot] += weight;
                        ++used;
                        Vector4 weighted;
                    weighted.x = at.x * weight;
                    weighted.y = at.y * weight;
                    weighted.z = at.z * weight;
                        value.x = weighted.x;
                        value.y = weighted.y;
                        value.z = weighted.z;
                        value.w = 1.0f;
                        positions[slot] += value;
                        positions[slot].w += reach * weight;
                        const Vector3& shown = light->shownColor;
                        value.x = shown.x;
                        value.y = shown.y;
                        value.z = shown.z;
                        value.w = 1.0f;
                        colors[slot] += value;
                        const Vector3& shine = light->shownSpecular;
                        value.x = shine.x;
                        value.y = shine.y;
                        value.z = shine.z;
                        value.w = 1.0f;
                        speculars[slot] += value;
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; ++i) {
        if (weights[i] != 0.0f) positions[i] *= 1.0f / weights[i];
        if (!dynamicOnly) {
            colors[i] *= 0.5f;
            speculars[i] *= 0.5f;
        }
    }
    for (unsigned j = 0; j < 4; ++j) colors[j].w = 1.0f;
    float share;
    if (dynamicOnly) {
        share = 1.0f;
        if (weights[0] != 0.0f) colors[0].w = 0.0f;
    } else {
        float third = weights[2];
        float total = weights[0] + weights[1] + third;
        if (total == 0.0f) share = 1.0f;
        else {
            share = (weights[0] + weights[2]) / total;
            colors[1].w = 0.0f;
        }
    }
    speculars[0].w = share;
    if (weights[0] == 0.0f) positions[0].set(0.0f, 100.0f, 0.0f, 1.0f);
    return used;
}

Light* fn_800E06D4(Light* self, const char* name, const char* type, const char* tag) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, type, tag);
    self->methods = lbl_802AB9F0;
    fn_800DDCA0(self);
    return self;
}

void fn_800E0718(Light* self, int flags) {
    self->methods = lbl_802AB9F0;
    __dt__6CActorFv(self, flags);
}

inline Light* createLight(const char* name, const char* type, const char* tag) {
    Light* light = (Light*)__nw__FUi(sizeof(Light));
    __ct__6CActorFPCcPCcPCc_800BA2D4(light, name, type, tag);
    light->methods = lbl_802AB9F0;
    fn_800DDCA0(light);
    return light;
}

void fn_800E0748(Light* self, float seconds) { Update__6CActorFf(self, seconds); }

// Static point light.
Light* fn_800E0768(const char* name, const char* type, const char* tag) {
    Light* light = createLight(name, type, tag);
    light->flags = LIGHT_STATIC | LIGHT_POINT;
    return light;
}

// Static accent light.
Light* fn_800E07D4(const char* name, const char* type, const char* tag) {
    Light* light = createLight(name, type, tag);
    light->flags = LIGHT_STATIC | LIGHT_ACCENT;
    return light;
}

// Static ambient light.
Light* fn_800E0840(const char* name, const char* type, const char* tag) {
    Light* light = createLight(name, type, tag);
    light->flags = LIGHT_STATIC | LIGHT_AMBIENT;
    return light;
}

// Static sun light.
Light* fn_800E08AC(const char* name, const char* type, const char* tag) {
    Light* light = createLight(name, type, tag);
    light->flags = LIGHT_STATIC | LIGHT_SUN;
    return light;
}

// Dynamic point light.
Light* fn_800E0918(const char* name, const char* type, const char* tag) {
    Light* light = createLight(name, type, tag);
    light->flags = LIGHT_DYNAMIC | LIGHT_POINT;
    return light;
}

// Dynamic directional light.
Light* fn_800E0984(const char* name, const char* type, const char* tag) {
    Light* light = createLight(name, type, tag);
    light->flags = LIGHT_DYNAMIC | LIGHT_DIRECTIONAL;
    return light;
}

float fn_800E09F0(const Light* self) { return self->intensity; }

void fn_800E09F8(Light* self, float intensity) {
    self->intensity = intensity;
    self->calculateColors();
}

Vector3 fn_800E0A48(const Light* self) { return self->color; }

void fn_800E0A6C(Light* self, const Vector3& color) {
    self->color = color;
    self->calculateColors();
}

void fn_802428E4(Array<Light*>*, const Allocator&);
void fn_8024290C(Array<int>*, const Allocator&);
void fn_0x80223C50(Array<int>*, const Allocator&);
void fn_0x8022FE20(Array<float>*, const Allocator&);
void fn_0x8022F88C(Array<float>*, int);
void fn_0x802235C0(Array<int>*, int);
void fn_80242318(Array<int>*, int);
void fn_8024227C(Array<Light*>*, int);
void fn_800DE324();
int fn_800DFE60(CLightManager* self, int mode, const Vector3& point, Vector4* positions, Vector4* colors, Vector4* speculars);
Light** find_light(Light**, Light**, Light* const&);
void push_back_light(Array<Light*>*, Light* const&);
void erase_light(Array<Light*>*, Light**);

CLightManager* lightManagerConstruct(CLightManager* self) {
    static const MethodPointer initial = {0, -1, (void*)fn_800DE324};
    self->search = initial;
    fn_802428E4(&self->lights, Allocator());
    fn_8024290C(&self->field18, Allocator());
    fn_0x80223C50(&self->tree, Allocator());
    fn_0x8022FE20(&self->weights, Allocator());
    return self;
}

int RemoveLight__13CLightManagerFP6CLight(CLightManager* self, Light* light);
void fn_800E0B4C(CLightManager* self, int flags) {
    while (self->lights.size() != 0) RemoveLight__13CLightManagerFP6CLight(self, self->lights.back());
    fn_0x8022F88C(&self->weights, 2);
    fn_0x802235C0(&self->tree, 2);
    fn_80242318(&self->field18, 2);
    fn_8024227C(&self->lights, 2);
    if (flags & 1) __builtin_delete(self);
}

int AddLight__13CLightManagerFP6CLight(CLightManager* self, Light* light) {
    static const MethodPointer accent = {0, -1, (void*)fn_800DFE60};
    if (find_light(self->lights.first(), self->lights.last(), light) != self->lights.last()) return 0;
    if (light->flags & LIGHT_ACCENT) self->search = accent;
    push_back_light(&self->lights, light);
    return 1;
}

int RemoveLight__13CLightManagerFP6CLight(CLightManager* self, Light* light) {
    Light** found = find_light(self->lights.first(), self->lights.last(), light);
    int removed = 0;
    if (found != self->lights.last()) {
        erase_light(&self->lights, found);
        removed = 1;
    }
    return removed;
}

typedef void (*LightSearchCall)(void*);
void fn_800E0CF4(CLightManager* self) {
    ((LightSearchCall)self->search.function)((char*)self + self->search.delta);
}
}
