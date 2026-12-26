// Lights and the light manager, 0x800DDCA0 - 0x800E0D24.
// INFERRED: the file name, from the class.
struct CProperty { const char* name; int type; int offset; const float* scale; };
struct Vector3 { float x, y, z; Vector3() {} Vector3(float a, float b, float c) : x(a), y(b), z(c) {} void set(float a, float b, float c) { x = a; y = b; z = c; } Vector3 copy() const { return *this; } void clear() { x = y = z = 0.0f; } void normalize(); float lengthSquared() const { return x * x + y * y + z * z; } float sum() const { return x + y + z; } };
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
    Vector4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vector4(const Vector3& v, float d) : x(v.x), y(v.y), z(v.z), w(d) {}
    Vector4(const Vector3& v) : x(v.x), y(v.y), z(v.z), w(1.0f) {}
    void set(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
    void clear() { x = y = z = w = 0.0f; }
    void assign(const Vector3& v, float d) { x = v.x; y = v.y; z = v.z; w = d; }
    void operator+=(const Vector4& v) { x += v.x; y += v.y; z += v.z; w += v.w; }
    void operator*=(float s) { x *= s; y *= s; z *= s; w *= s; }
    float lengthSquared() const { return x * x + y * y + z * z + w * w; }
};
inline Vector3 operator*(const Vector3& a, float s) { return Vector3(a.x * s, a.y * s, a.z * s); }
inline Vector4 operator*(const Vector4& a, float s) { return Vector4(a.x * s, a.y * s, a.z * s, a.w * s); }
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
    Vector4 nearest, shown;    // relative position and distance squared; position and reach squared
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
extern "C" {
int SMEM_StackPushMarker__Fv();
void* SMEM_StackAlloc__Fi(int);
void SMEM_StackPopToMarker__Fv();
void UNREF__FRCi(const int&);
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
int x_printf__FPCce(const char*, ...);
void fn_802428C4(bool* first, bool* last, const bool& value);
void resize__Q25x_std32vector_i_Q25x_std12allocator_i__FUii(Array<bool>*, unsigned, bool);
void fn_802239A4(Array<int>*, unsigned, int);
void resize__Q25x_std32vector_f_Q25x_std12allocator_f__FUif(Array<float>*, unsigned, float);
}
// Array in the stack memory of SMEM.
struct StackArray {
    Vector4 *first, *last, *limit;
    StackArray(int count) {
        first = (Vector4*)SMEM_StackAlloc__Fi(count * sizeof(Vector4));
        last = first;
        limit = first + count;
    }
    void add(const Vector4& v) { *last = v; ++last; }
    int size() const { return last - first; }
    bool empty() const { return last <= first; }
    Vector4& operator[](unsigned i) const { return first[i]; }
};
class CLightManager;
// Chooses the lights for a point.
typedef int (CLightManager::*LightSearch)(unsigned, const Vector3&, Vector4*, Vector4*, Vector4*);
extern "C" {
Actor* __ct__6CActorFPCcPCcPCc_800BA2D4(Actor*, const char*, const char*, const char*);
void __dt__6CActorFv(Actor*, int);
void Update__6CActorFf(Actor*, float);
void* __nw__FUi(unsigned);
void __builtin_delete(void*);
int ParseProperty__6CActorFR15CTextFileParser(Actor*, Parser*);
int GetProperty__15CTextFileParserFPvPC9CProperty(Parser*, void*, const CProperty*);
void Initialize__6CLightFv(Light*);
extern const char __vt__6CLight[];
}
class CLightManager {
public:
    void SortWeight(float weight, unsigned light, unsigned kind, unsigned node);
    int GetPointLightsNearPoint(unsigned mode, const Vector3& point, Vector4* positions, Vector4* colors, Vector4* speculars);
    int GetBlendedLightsNearPoint(unsigned mode, const Vector3& point, Vector4* positions, Vector4* colors, Vector4* speculars);
    int GetLightsNearPoint(unsigned mode, const Vector3& point, Vector4* positions, Vector4* colors, Vector4* speculars);
    LightSearch search;
    Array<Light*> lights;
    Array<bool> field18;
    Array<int> tree;
    Array<float> weights;
    int count, capacity;
    int& lightAt(unsigned i) { return tree[i]; }
    int& kindAt(unsigned i) { return tree[i + capacity]; }
    int& leftAt(unsigned i) { return tree[capacity * 2 + i]; }
    int& rightAt(unsigned i) { return tree[capacity * 3 + i]; }
};
// Strings of x_debug.hpp. Only functions that the linker removed used them.
extern const char lbl_80268800[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026882C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80268848[] = "Filename not saved in release builds.";
extern const char lbl_80268870[] = "";

extern "C" {
void Initialize__6CLightFv(Light* self) {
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

extern const CProperty MemberProperties__6CLight[] = {
    {"Status", 8, 0x268, 0},
    {"SunType", 14, 0x270, 0},
    {"LightIntensity", 13, 0x28C, 0},
    {"Distance", 13, 0x290, 0},
    {"Radius", 13, 0x294, 0},
    {"DynamicOnly", 8, 0x29C, 0},
    {0, 0, 0, 0},
};

int ParseProperty__6CLightFR15CTextFileParser(Light* self, Parser* parser) {
    int found = 0;
    unsigned value = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__6CLight)) {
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
    } else if (ParseProperty__6CActorFR15CTextFileParser(self, parser)) found = 1;
    if (self->dynamicOnly) self->flags = 261;
    return found;
}
}

extern "C" {
// The two ways to choose lights: the normal one, and the one after an accent light was added.
// Arrays of one, because the compiler would copy a plain constant into the functions that use it.
extern const LightSearch lbl_8026895C[] = {&CLightManager::GetPointLightsNearPoint};
extern const LightSearch lbl_80268964[] = {&CLightManager::GetBlendedLightsNearPoint};
// Constants of a function that the linker removed.
extern const float lbl_8026896C[] = {0.0f, 1.0f, -0.0001f, 0.0001f, 0.5f, 0.7071f, 100000.0f, 100.0f, 0.0f, 0.0f, 0.0f};
}

// Adds a pair of lights to the binary tree that is sorted by weight.
void CLightManager::SortWeight(float weight, unsigned light, unsigned kind, unsigned node) {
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
int StompOnIt__13CLightManagerFUiPi(CLightManager* self, unsigned node, int* lowest) {
    if (self->leftAt(node) != -1) self->rightAt(StompOnIt__13CLightManagerFUiPi(self, self->leftAt(node), lowest)) = node;
    else *lowest = node;
    int highest;
    if (self->rightAt(node) != -1) {
        int next;
        highest = StompOnIt__13CLightManagerFUiPi(self, self->rightAt(node), &next);
        self->rightAt(node) = next;
    } else highest = node;
    return highest;
}

}

extern const char lbl_80268998[] = "bad juju\n";

inline void Vector3::normalize() {
    float length = lengthSquared();
    if (length >= 1.0e-7f) {
        float inverse = x_1oversqrt__Ff(length);
        x *= inverse; y *= inverse; z *= inverse;
    } else {
        float bigX = x * 1000000.0f, bigY = y * 1000000.0f, bigZ = z * 1000000.0f;
        length = bigX * bigX + bigY * bigY + bigZ * bigZ;
        if (length >= 1.0e-7f) {
            length = x_1oversqrt__Ff(length);
            x = bigX * length; y = bigY * length; z = bigZ * length;
        }
    }
}
inline Vector4 blend(const Vector4& a, const Vector4& b, float t) {
    return Vector4(t * (b.x - a.x) + a.x, t * (b.y - a.y) + a.y, t * (b.z - a.z) + a.z, t * (b.w - a.w) + a.w);
}


// PS2 name: CLightManager::GetPointLightsNearPoint. Gives the four lights that matter most at a point; the lights
// beyond four are merged with the nearest similar one.
int CLightManager::GetPointLightsNearPoint(unsigned mode, const Vector3& point, Vector4* positions, Vector4* colors, Vector4* speculars) {
    float total = 0.0f;
    Vector4 overhead;
    overhead.set(0.0f, 100.0f, 0.0f, 1.0f);
    int dynamicOnly = mode == 1;
    int count = lights.size();
    int i;
    capacity = count * count;
    if (!count) {
        if (dynamicOnly) {
            for (i = 0; i < 4; ++i) {
                colors[i].set(0.0f, 0.0f, 0.0f, 1.0f);
                speculars[i].set(0.0f, 0.0f, 0.0f, 1.0f);
                positions[i].set(0.0f, 100.0f, 0.0f, 1.0f);
            }
        } else {
            for (i = 0; i < 4; ++i) {
                colors[i].set(0.0f, 0.0f, 0.0f, 1.0f);
                speculars[i].set(0.0f, 0.0f, 0.0f, 1.0f);
                positions[i].set(0.0f, 100.0f, 0.0f, 1.0f);
            }
        }
        _g_pMaterialManager->material->ambient.set(1.0f, 1.0f, 1.0f);
        return 0;
    }
    _g_pMaterialManager->material->ambient.set(0.1f, 0.1f, 0.1f);
    Vector4 center;
    center.set(0.0f, 0.0f, 0.0f, 1.0f);
    unsigned n = 0;
    unsigned found = 0;
    UNREF__FRCi(SMEM_StackPushMarker__Fv());
    StackArray nearest(count + 1), shown(count + 1), diffuse(count + 1), shine(count + 1);
    for (; n < count; ++n) {
        Light* light = lights[n];
        if (light && light->rendered) {
            if (light->flags & LIGHT_AMBIENT) {
                Vector3& ambient = _g_pMaterialManager->material->ambient;
                ambient.set(light->shownColor.x, light->shownColor.y, light->shownColor.z);
            } else if ((!dynamicOnly || light->flags & LIGHT_DYNAMIC) && (!(light->flags & 256) || mode == 3)) {
                if (light->flags & LIGHT_DIRECTIONAL || (light->flags & LIGHT_SUN && !light->sunType)) {
                    Vector3 at = light->position.copy();
                    at.x = at.x * 1000.0f + point.x;
                    at.y = at.y * 1000.0f + point.y;
                    at.z = at.z * 1000.0f + point.z;
                    light->nearest.assign(at, 10000000.0f);
                    light->shown.assign(at, -10000000.0f);
                    nearest.add(light->nearest);
                    shown.add(light->shown);
                    if (dynamicOnly) {
                        diffuse.add(Vector4(light->shownColor));
                        shine.add(Vector4(light->shownSpecular));
                    } else {
                        diffuse.add(Vector4(light->shownColor) * 0.5f);
                        shine.add(Vector4(light->shownSpecular) * 0.5f);
                    }
                    if (light->flags & LIGHT_DYNAMIC) diffuse[found].w = 0.0f;
                    else diffuse[found].w = 1.0f;
                    ++found;
                } else {
                    Vector3 at = light->position.copy();
                    light->nearest.assign(at - point, 0.0f);
                    light->nearest.w = light->nearest.lengthSquared();
                    light->shown = Vector4(at, light->nearest.w);
                    float reach = light->size * 0.5f;
                    reach *= reach;
                    light->shown.w = reach;
                    if (reach > 0.0f) {
                        if (light->flags & LIGHT_SUN) light->shown.w = -reach;
                        if (dynamicOnly || light->nearest.w < reach || light->flags & LIGHT_SUN) {
                            nearest.add(light->nearest);
                            shown.add(light->shown);
                            if (dynamicOnly) {
                                diffuse.add(Vector4(light->shownColor));
                                shine.add(Vector4(light->shownSpecular));
                            } else {
                                diffuse.add(Vector4(light->shownColor) * 0.5f);
                                shine.add(Vector4(light->shownSpecular) * 0.5f);
                            }
                            if (light->flags & LIGHT_DYNAMIC) diffuse[found].w = 0.0f;
                            else diffuse[found].w = 1.0f;
                            ++found;
                        }
                    }
                }
            }
            Vector3 at = light->position.copy();
            center += Vector4(at);
            total += 1.0f;
        }
    }
    if (nearest.empty()) {
        if (total > 0.0f) {
            center *= 1.0f / total;
            for (i = 0; i < 4; ++i) {
                positions[i].set(center.x, center.y, center.z, 1.0f);
                colors[i].set(0.0f, 0.0f, 0.0f, 1.0f);
                speculars[i].set(0.0f, 0.0f, 0.0f, 1.0f);
            }
        } else {
            for (i = 0; i < 4; ++i) {
                positions[i].set(0.0f, 1.0f, 0.0f, 1.0f);
                colors[i].set(0.0f, 0.0f, 0.0f, 1.0f);
                speculars[i].set(0.0f, 0.0f, 0.0f, 1.0f);
            }
        }
        SMEM_StackPopToMarker__Fv();
        return 0;
    }
    fn_802428C4(field18.first(), field18.last(), false);
    resize__Q25x_std32vector_i_Q25x_std12allocator_i__FUii(&field18, count, false);
    // INFERRED, NOT RECOVERED CODE: nothing reads this counter, and a port can drop it. Retail keeps two traces of a deleted
    // variable: a zero of its own before `count = 0`, and the registers of `weighted` and `sum`. Its name and purpose are guesses.
    int pairs = 0;
    if ((unsigned)nearest.size() > 4) {
        unsigned extra = found - 4;
        fn_802239A4(&tree, capacity * 4, 0);
        resize__Q25x_std32vector_f_Q25x_std12allocator_f__FUif(&this->weights, capacity, 0.0f);
        this->count = 0;
        for (n = 0; n < nearest.size() - 1; ++n) {
            for (unsigned b = n + 1; b < nearest.size(); ++b) {
                if (shown[n].w * shown[b].w > 0.0f && diffuse[n].w == diffuse[b].w) {
                    Vector3 to(nearest[n].x, nearest[n].y, nearest[n].z);
                    Vector3 other(nearest[b].x, nearest[b].y, nearest[b].z);
                    float alike;
                    if (to.lengthSquared() > 1.0e-7f && other.lengthSquared() > 1.0e-7f) {
                        to.normalize();
                        other.normalize();
                        alike = to.x * other.x + to.y * other.y + to.z * other.z;
                    } else alike = 0.0f;
                    float weight = alike + 1.0f;
                    weight *= nearest[n].w / shown[n].w;
                    weight *= nearest[b].w / shown[b].w;
                    SortWeight(weight, n, b, 0);
                    ++pairs;
                }
            }
        }
        int lowest;
        StompOnIt__13CLightManagerFUiPi(this, 0, &lowest);
        for (n = 0; n < extra; ++n) {
            while (field18[lightAt(lowest)] || field18[kindAt(lowest)]) {
                lowest = rightAt(lowest);
                if (lowest == -1) x_printf__FPCce(lbl_80268998);
            }
            int keep = lightAt(lowest);
            int drop = kindAt(lowest);
            const Vector4& shownA = shown[keep];
            const Vector4& shownB = shown[drop];
            const Vector4& nearestA = nearest[keep];
            const Vector4& nearestB = nearest[drop];
            float share;
            if (shownA.w > -0.0001f && shownA.w < 0.0001f && shownB.w > -0.0001f && shownB.w < 0.0001f) share = 0.0f;
            else {
                share = 2.0f - (nearestA.w * shownB.w + shownA.w * nearestB.w) / (shownA.w * shownB.w);
                if (share > -0.0001f && share < 0.0001f) share = 0.0f;
                else {
                    share = (shownA.w - nearestA.w) / shownA.w / share;
                    share = 1.0f - share;
                }
            }
            if (share > 0.5) {
                int swap = keep;
                keep = drop;
                drop = swap;
                share = 1.0f - share;
            }
            nearest[keep] = blend(nearestA, nearestB, share);
            shown[keep] = blend(shownA, shownB, share);
            diffuse[keep].x += diffuse[drop].x;
            diffuse[keep].y += diffuse[drop].y;
            diffuse[keep].z += diffuse[drop].z;
            shine[keep].x += shine[drop].x;
            shine[keep].y += shine[drop].y;
            shine[keep].z += shine[drop].z;
            shine[keep].w = 1.0f;
            field18[drop] = true;
        }
    }
    int best = -1;
    float length = 1000000.0f;
    unsigned kept = 0;
    int order[4];
    if (!nearest.empty()) {
        for (n = 0; n < nearest.size(); ++n) {
            if (!field18[n]) {
                order[kept++] = n;
                if (nearest[n].w < length) {
                    length = nearest[n].w;
                    best = n;
                }
            }
        }
    } else best = 0;
    Vector3 weighted(0.0f, 0.0f, 0.0f);
    Vector3 sum(0.0f, 0.0f, 0.0f);
    unsigned slot = 0;
    if (best != -1) {
        const Vector4& light = shown[best];
        const Vector4& color = diffuse[best];
        const Vector4& from = nearest[best];
        if (light.w > 0.001f) {
            positions[0].set(light.x, light.y, light.z, x_sqrt__Ff(light.w));
            float fade = 1.0f - x_sqrt__Ff(from.w) / x_sqrt__Ff(light.w);
            sum.x += color.x * fade;
            sum.y += color.y * fade;
            sum.z += color.z * fade;
            weighted.x += color.x * color.w * fade;
            weighted.y += color.y * color.w * fade;
            weighted.z += color.z * color.w * fade;
        } else {
            positions[0] = light;
            sum.x += color.x;
            sum.y += color.y;
            sum.z += color.z;
            weighted.x += color.x * color.w;
            weighted.y += color.y * color.w;
            weighted.z += color.z * color.w;
        }
        colors[0] = color;
        speculars[0] = shine[best];
        slot = 1;
    }
    for (n = 0; n < kept; ++n) {
        int index = order[n];
        if (index != best) {
            const Vector4& light = shown[index];
            const Vector4& color = diffuse[index];
            const Vector4& from = nearest[index];
            if (light.w > 0.001f) {
                positions[slot].set(light.x, light.y, light.z, x_sqrt__Ff(light.w));
                float fade = 1.0f - x_sqrt__Ff(from.w) / x_sqrt__Ff(light.w);
                sum.x += color.x * fade;
                sum.y += color.y * fade;
                sum.z += color.z * fade;
                weighted.x += color.x * color.w * fade;
                weighted.y += color.y * color.w * fade;
                weighted.z += color.z * color.w * fade;
            } else {
                positions[slot] = light;
                sum.x += color.x;
                sum.y += color.y;
                sum.z += color.z;
                weighted.x += color.x * color.w;
                weighted.y += color.y * color.w;
                weighted.z += color.z * color.w;
            }
            colors[slot] = color;
            speculars[slot] = shine[index];
            ++slot;
        }
    }
    for (n = kept; n < 4; ++n) {
        positions[n].clear();
        colors[n].clear();
        speculars[n].set(0.0f, 0.0f, 0.0f, 1.0f);
    }
    float all = sum.x + sum.y + sum.z;
    if (all == 0.0f) length = 1.0f;
    else length = (weighted.x + weighted.y + weighted.z) / all;
    speculars[0].w = length;
    SMEM_StackPopToMarker__Fv();
    return kept;
}

extern "C" {
inline void add(Vector3& to, const Vector3& v) { to.x += v.x; to.y += v.y; to.z += v.z; }
inline void scale(Vector3& v, float s) { v.set(v.x * s, v.y * s, v.z * s); }

int GetPrimaryLightNearPoint__13CLightManagerFiR7vector3fR7vector3R7vector3R7vector3(CLightManager* self, int dynamicOnly, const Vector3& point, float radius, Vector3& position, Vector3& color, Vector3& specular) {
    float total = 0.0f;
    position.set(0.0f, 0.0f, 0.0f);
    color.set(0.0f, 0.0f, 0.0f);
    Vector3 above(0.0f, 100.0f, 0.0f);
    specular.set(1.0f, 1.0f, 1.0f);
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

}

// The choice after an accent light was added: blends all lights of one kind (static, dynamic, accent) into one light.
// The name is descriptive.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CLightManager::GetBlendedLightsNearPoint(unsigned mode, const Vector3& point, Vector4* positions, Vector4* colors, Vector4* speculars) {
    int dynamicOnly = mode == 1;
    int count = lights.size();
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
        const Light* light = lights[n];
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
                    away.x = away.x * 100.0f + point.x;
                    away.y = away.y * 100.0f + point.y;
                    away.z = away.z * 100.0f + point.z;
                    ++used;
                    weight = light->shownColor.x + light->shownColor.y + light->shownColor.z;
                    weights[slot] += weight;
                    positions[slot] += Vector4(away * weight);
                    positions[slot].w += 100000000.0f;
                    colors[slot] += Vector4(light->shownColor);
                    speculars[slot] += Vector4(light->shownSpecular);
                } else {
                    Vector3 away;
                    Vector3 at = light->position.copy();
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
                        positions[slot] += Vector4(at * weight);
                        positions[slot].w += reach * weight;
                        colors[slot] += Vector4(light->shownColor);
                        speculars[slot] += Vector4(light->shownSpecular);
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

extern "C" {
Light* __ct__6CLightFPCcPCcPCc(Light* self, const char* name, const char* type, const char* tag) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, type, tag);
    self->methods = __vt__6CLight;
    Initialize__6CLightFv(self);
    return self;
}

void __dt__6CLightFv(Light* self, int flags) {
    self->methods = __vt__6CLight;
    __dt__6CActorFv(self, flags);
}

inline Light* createLight(const char* name, const char* type, const char* tag) {
    Light* light = (Light*)__nw__FUi(sizeof(Light));
    __ct__6CActorFPCcPCcPCc_800BA2D4(light, name, type, tag);
    light->methods = __vt__6CLight;
    Initialize__6CLightFv(light);
    return light;
}

void Update__6CLightFf(Light* self, float seconds) { Update__6CActorFf(self, seconds); }

// Static point light.
Light* MakeStaticPointLight__6CLightFPCcPCcPCc(const char* name, const char* type, const char* tag) {
    Light* light = createLight(name, type, tag);
    light->flags = LIGHT_STATIC | LIGHT_POINT;
    return light;
}

// Static accent light.
Light* MakeAccentLight__6CLightFPCcPCcPCc(const char* name, const char* type, const char* tag) {
    Light* light = createLight(name, type, tag);
    light->flags = LIGHT_STATIC | LIGHT_ACCENT;
    return light;
}

// Static ambient light.
Light* MakeAmbientLight__6CLightFPCcPCcPCc(const char* name, const char* type, const char* tag) {
    Light* light = createLight(name, type, tag);
    light->flags = LIGHT_STATIC | LIGHT_AMBIENT;
    return light;
}

// Static sun light.
Light* MakeStaticSun__6CLightFPCcPCcPCc(const char* name, const char* type, const char* tag) {
    Light* light = createLight(name, type, tag);
    light->flags = LIGHT_STATIC | LIGHT_SUN;
    return light;
}

// Dynamic point light.
Light* MakeDynamicPointLight__6CLightFPCcPCcPCc(const char* name, const char* type, const char* tag) {
    Light* light = createLight(name, type, tag);
    light->flags = LIGHT_DYNAMIC | LIGHT_POINT;
    return light;
}

// Dynamic directional light.
Light* MakeDynamicDirectionalLight__6CLightFPCcPCcPCc(const char* name, const char* type, const char* tag) {
    Light* light = createLight(name, type, tag);
    light->flags = LIGHT_DYNAMIC | LIGHT_DIRECTIONAL;
    return light;
}

float Strength__6CLightCFv(const Light* self) { return self->intensity; }

void SetStrength__6CLightFf(Light* self, float intensity) {
    self->intensity = intensity;
    self->calculateColors();
}

Vector3 Color__6CLightCFv(const Light* self) { return self->color; }

void SetColor__6CLightFRC7fcolor3(Light* self, const Vector3& color) {
    self->color = color;
    self->calculateColors();
}

void __ct__Q25x_std46vector_P6CLight_Q25x_std19allocator_P6CLight__FRCQ25x_std19allocator_P6CLight_(Array<Light*>*, const Allocator&);
void __ct__Q25x_std32vector_b_Q25x_std12allocator_b__FRCQ25x_std12allocator_b_(Array<bool>*, const Allocator&);
void __ct__Q25x_std32vector_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_(Array<int>*, const Allocator&);
void __ct__Q25x_std32vector_f_Q25x_std12allocator_f__FRCQ25x_std12allocator_f_(Array<float>*, const Allocator&);
void __dt__Q25x_std32vector_f_Q25x_std12allocator_f__Fv(Array<float>*, int);
void __dt__Q25x_std32vector_i_Q25x_std12allocator_i__Fv(Array<int>*, int);
void __dt__Q25x_std32vector_b_Q25x_std12allocator_b__Fv(Array<bool>*, int);
void __dt__Q25x_std46vector_P6CLight_Q25x_std19allocator_P6CLight__Fv(Array<Light*>*, int);
Light** find_light(Light**, Light**, Light* const&);
void push_back_light(Array<Light*>*, Light* const&);
void erase_light(Array<Light*>*, Light**);

CLightManager* lightManagerConstruct(CLightManager* self) {
    self->search = lbl_8026895C[0];
    __ct__Q25x_std46vector_P6CLight_Q25x_std19allocator_P6CLight__FRCQ25x_std19allocator_P6CLight_(&self->lights, Allocator());
    __ct__Q25x_std32vector_b_Q25x_std12allocator_b__FRCQ25x_std12allocator_b_(&self->field18, Allocator());
    __ct__Q25x_std32vector_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_(&self->tree, Allocator());
    __ct__Q25x_std32vector_f_Q25x_std12allocator_f__FRCQ25x_std12allocator_f_(&self->weights, Allocator());
    return self;
}

int RemoveLight__13CLightManagerFP6CLight(CLightManager* self, Light* light);
void __dt__13CLightManagerFv(CLightManager* self, int flags) {
    while (self->lights.size() != 0) RemoveLight__13CLightManagerFP6CLight(self, self->lights.back());
    __dt__Q25x_std32vector_f_Q25x_std12allocator_f__Fv(&self->weights, 2);
    __dt__Q25x_std32vector_i_Q25x_std12allocator_i__Fv(&self->tree, 2);
    __dt__Q25x_std32vector_b_Q25x_std12allocator_b__Fv(&self->field18, 2);
    __dt__Q25x_std46vector_P6CLight_Q25x_std19allocator_P6CLight__Fv(&self->lights, 2);
    if (flags & 1) __builtin_delete(self);
}

int AddLight__13CLightManagerFP6CLight(CLightManager* self, Light* light) {
    if (find_light(self->lights.first(), self->lights.last(), light) != self->lights.last()) return 0;
    if (light->flags & LIGHT_ACCENT) self->search = lbl_80268964[0];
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

}

// Calls the current choice. The name is descriptive.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CLightManager::GetLightsNearPoint(unsigned mode, const Vector3& point, Vector4* positions, Vector4* colors, Vector4* speculars) {
    return (this->*search)(mode, point, positions, colors, speculars);
}


extern const char lbl_80268A30[] = "Blocking on an async load for CRC=%x.\n";
