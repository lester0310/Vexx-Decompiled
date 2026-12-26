// Lights and the light manager, 0x800DDCA0 - 0x800E0D24.
// INFERRED: the file name, from the class.
#pragma implementation "light.hpp"
#include "game/light.hpp"

inline vector4 operator*(const vector4& a, float s) { return vector4(a.x * s, a.y * s, a.z * s, a.w * s); }
inline vector3 PositionOf(const CActor* actor) { return actor->m_position; }
struct Material { char field0[8]; fcolor3 ambient; };
struct MaterialManager { Material* material; };
extern "C" MaterialManager* _g_pMaterialManager;
template <class T> struct Array { int allocator; T *begin, *end, *capacity; T& operator[](unsigned i) const { return begin[i]; } int size() const { return end - begin; } T* first() const { return begin; } T* last() const { return end; } T& back() const { return begin[size() - 1]; } };
struct Allocator { Allocator() {} };
extern "C" {
void __builtin_delete(void*);
int SMEM_StackPushMarker__Fv();
void* SMEM_StackAlloc__Fi(int);
void SMEM_StackPopToMarker__Fv();
void UNREF__FRCi(const int&);
float x_1oversqrt__Ff(float);
int x_printf__FPCce(const char*, ...);
void fill_Pb_b___5x_stdFPbPbRCb(bool* first, bool* last, const bool& value);
void resize__Q25x_std32vector_b_Q25x_std12allocator_b__FUib(Array<bool>*, unsigned, bool);
void resize__Q25x_std32vector_i_Q25x_std12allocator_i__FUii(Array<int>*, unsigned, int);
void resize__Q25x_std32vector_f_Q25x_std12allocator_f__FUif(Array<float>*, unsigned, float);
}
// Array in the stack memory of SMEM.
struct StackArray {
    vector4 *first, *last, *limit;
    StackArray(int count) {
        first = (vector4*)SMEM_StackAlloc__Fi(count * sizeof(vector4));
        last = first;
        limit = first + count;
    }
    void add(const vector4& v) { *last = v; ++last; }
    int size() const { return last - first; }
    bool empty() const { return last <= first; }
    vector4& operator[](unsigned i) const { return first[i]; }
};
class CLightManager;
// Chooses the lights for a point.
typedef int (CLightManager::*LightSearch)(unsigned, const vector3&, vector4*, vector4*, vector4*);
class CLightManager {
public:
    void SortWeight(float weight, unsigned light, unsigned kind, unsigned node);
    int GetPointLightsNearPoint(unsigned mode, const vector3& point, vector4* positions, vector4* colors, vector4* speculars);
    int GetBlendedLightsNearPoint(unsigned mode, const vector3& point, vector4* positions, vector4* colors, vector4* speculars);
    int GetLightsNearPoint(unsigned mode, const vector3& point, vector4* positions, vector4* colors, vector4* speculars);
    LightSearch search;
    Array<CLight*> lights;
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

void CLight::Initialize() {
    unsigned none = 0;
    float black = none;
    m_color.Set(black, black, black);
    m_specular.Set(black, black, black);
    m_shownColor = fcolor3(black, black, black);
    m_shownSpecular = fcolor3(black, black, black);
    m_status = 0;
    m_flags = 0;
    m_sunType = 0;
    m_distance = black;
    m_lightRadius = black;
    m_intensity = 0.5f;
    unknown664 = black;
    m_isDynamicOnly = 0;
}

const CProperty CLight::MemberProperties[] = {
    {"Status", 8, 0x268, 0},
    {"SunType", 14, 0x270, 0},
    {"LightIntensity", 13, 0x28C, 0},
    {"Distance", 13, 0x290, 0},
    {"Radius", 13, 0x294, 0},
    {"DynamicOnly", 8, 0x29C, 0},
    {0, 0, 0, 0},
};

int CLight::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    int value = 0;
    if (parser.GetProperty(this, MemberProperties)) {
        if (parser == "LightIntensity") CalculateColors();
        found = 1;
    } else if (parser.Get("LightColor", &value)) {
        unsigned int color = value;
        m_color.Set((color & 0xff) / 255.0f, ((color >> 8) & 0xff) / 255.0f, ((color >> 16) & 0xff) / 255.0f);
        CalculateColors();
        found = 1;
    } else if (parser.Get("SpecularColor", &value)) {
        unsigned int color = value;
        m_specular.Set((color & 0xff) / 255.0f, ((color >> 8) & 0xff) / 255.0f, ((color >> 16) & 0xff) / 255.0f);
        CalculateColors();
        found = 1;
    } else if (CActor::ParseProperty(parser)) found = 1;
    if (m_isDynamicOnly) m_flags = 261;
    return found;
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

// INFERRED: the name
inline void NormalizeSafely(vector3& v) {
    float length = v.LengthSquared();
    if (length >= 1.0e-7f) {
        float inverse = x_1oversqrt__Ff(length);
        v.x *= inverse; v.y *= inverse; v.z *= inverse;
    } else {
        float bigX = v.x * 1000000.0f, bigY = v.y * 1000000.0f, bigZ = v.z * 1000000.0f;
        length = bigX * bigX + bigY * bigY + bigZ * bigZ;
        if (length >= 1.0e-7f) {
            length = x_1oversqrt__Ff(length);
            v.x = bigX * length; v.y = bigY * length; v.z = bigZ * length;
        }
    }
}
inline vector4 blend(const vector4& a, const vector4& b, float t) {
    return vector4(t * (b.x - a.x) + a.x, t * (b.y - a.y) + a.y, t * (b.z - a.z) + a.z, t * (b.w - a.w) + a.w);
}


// PS2 name: CLightManager::GetPointLightsNearPoint. Gives the four lights that matter most at a point; the lights
// beyond four are merged with the nearest similar one.
int CLightManager::GetPointLightsNearPoint(unsigned mode, const vector3& point, vector4* positions, vector4* colors, vector4* speculars) {
    float total = 0.0f;
    vector4 overhead;
    overhead.Set(0.0f, 100.0f, 0.0f, 1.0f);
    int dynamicOnly = mode == 1;
    int count = lights.size();
    int i;
    capacity = count * count;
    if (!count) {
        if (dynamicOnly) {
            for (i = 0; i < 4; ++i) {
                colors[i].Set(0.0f, 0.0f, 0.0f, 1.0f);
                speculars[i].Set(0.0f, 0.0f, 0.0f, 1.0f);
                positions[i].Set(0.0f, 100.0f, 0.0f, 1.0f);
            }
        } else {
            for (i = 0; i < 4; ++i) {
                colors[i].Set(0.0f, 0.0f, 0.0f, 1.0f);
                speculars[i].Set(0.0f, 0.0f, 0.0f, 1.0f);
                positions[i].Set(0.0f, 100.0f, 0.0f, 1.0f);
            }
        }
        _g_pMaterialManager->material->ambient.Set(1.0f, 1.0f, 1.0f);
        return 0;
    }
    _g_pMaterialManager->material->ambient.Set(0.1f, 0.1f, 0.1f);
    vector4 center;
    center.Set(0.0f, 0.0f, 0.0f, 1.0f);
    unsigned n = 0;
    unsigned found = 0;
    UNREF__FRCi(SMEM_StackPushMarker__Fv());
    StackArray nearest(count + 1), shown(count + 1), diffuse(count + 1), shine(count + 1);
    for (; n < count; ++n) {
        CLight* light = lights[n];
        if (light && light->m_isActive) {
            if (light->m_flags & CLight::kAmbient) {
                fcolor3& ambient = _g_pMaterialManager->material->ambient;
                ambient.Set(light->m_shownColor.r, light->m_shownColor.g, light->m_shownColor.b);
            } else if ((!dynamicOnly || light->m_flags & CLight::kDynamic) && (!(light->m_flags & 256) || mode == 3)) {
                if (light->m_flags & CLight::kDirectional || (light->m_flags & CLight::kSun && !light->m_sunType)) {
                    vector3 at = PositionOf(light);
                    at.x = at.x * 1000.0f + point.x;
                    at.y = at.y * 1000.0f + point.y;
                    at.z = at.z * 1000.0f + point.z;
                    light->m_nearest.Assign(at, 10000000.0f);
                    light->m_shown.Assign(at, -10000000.0f);
                    nearest.add(light->m_nearest);
                    shown.add(light->m_shown);
                    if (dynamicOnly) {
                        diffuse.add(vector4(light->m_shownColor));
                        shine.add(vector4(light->m_shownSpecular));
                    } else {
                        diffuse.add(vector4(light->m_shownColor) * 0.5f);
                        shine.add(vector4(light->m_shownSpecular) * 0.5f);
                    }
                    if (light->m_flags & CLight::kDynamic) diffuse[found].w = 0.0f;
                    else diffuse[found].w = 1.0f;
                    ++found;
                } else {
                    vector3 at = PositionOf(light);
                    light->m_nearest.Assign(at - point, 0.0f);
                    light->m_nearest.w = light->m_nearest.LengthSquared();
                    light->m_shown = vector4(at, light->m_nearest.w);
                    float reach = light->m_scale.x * 0.5f;
                    reach *= reach;
                    light->m_shown.w = reach;
                    if (reach > 0.0f) {
                        if (light->m_flags & CLight::kSun) light->m_shown.w = -reach;
                        if (dynamicOnly || light->m_nearest.w < reach || light->m_flags & CLight::kSun) {
                            nearest.add(light->m_nearest);
                            shown.add(light->m_shown);
                            if (dynamicOnly) {
                                diffuse.add(vector4(light->m_shownColor));
                                shine.add(vector4(light->m_shownSpecular));
                            } else {
                                diffuse.add(vector4(light->m_shownColor) * 0.5f);
                                shine.add(vector4(light->m_shownSpecular) * 0.5f);
                            }
                            if (light->m_flags & CLight::kDynamic) diffuse[found].w = 0.0f;
                            else diffuse[found].w = 1.0f;
                            ++found;
                        }
                    }
                }
            }
            vector3 at = PositionOf(light);
            center += vector4(at);
            total += 1.0f;
        }
    }
    if (nearest.empty()) {
        if (total > 0.0f) {
            center *= 1.0f / total;
            for (i = 0; i < 4; ++i) {
                positions[i].Set(center.x, center.y, center.z, 1.0f);
                colors[i].Set(0.0f, 0.0f, 0.0f, 1.0f);
                speculars[i].Set(0.0f, 0.0f, 0.0f, 1.0f);
            }
        } else {
            for (i = 0; i < 4; ++i) {
                positions[i].Set(0.0f, 1.0f, 0.0f, 1.0f);
                colors[i].Set(0.0f, 0.0f, 0.0f, 1.0f);
                speculars[i].Set(0.0f, 0.0f, 0.0f, 1.0f);
            }
        }
        SMEM_StackPopToMarker__Fv();
        return 0;
    }
    fill_Pb_b___5x_stdFPbPbRCb(field18.first(), field18.last(), false);
    resize__Q25x_std32vector_b_Q25x_std12allocator_b__FUib(&field18, count, false);
    // INFERRED, NOT RECOVERED CODE: nothing reads this counter, and a port can drop it. Retail keeps two traces of a deleted
    // variable: a zero of its own before `count = 0`, and the registers of `weighted` and `sum`. Its name and purpose are guesses.
    int pairs = 0;
    if ((unsigned)nearest.size() > 4) {
        unsigned extra = found - 4;
        resize__Q25x_std32vector_i_Q25x_std12allocator_i__FUii(&tree, capacity * 4, 0);
        resize__Q25x_std32vector_f_Q25x_std12allocator_f__FUif(&this->weights, capacity, 0.0f);
        this->count = 0;
        for (n = 0; n < nearest.size() - 1; ++n) {
            for (unsigned b = n + 1; b < nearest.size(); ++b) {
                if (shown[n].w * shown[b].w > 0.0f && diffuse[n].w == diffuse[b].w) {
                    vector3 to(nearest[n].x, nearest[n].y, nearest[n].z);
                    vector3 other(nearest[b].x, nearest[b].y, nearest[b].z);
                    float alike;
                    if (to.LengthSquared() > 1.0e-7f && other.LengthSquared() > 1.0e-7f) {
                        NormalizeSafely(to);
                        NormalizeSafely(other);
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
            const vector4& shownA = shown[keep];
            const vector4& shownB = shown[drop];
            const vector4& nearestA = nearest[keep];
            const vector4& nearestB = nearest[drop];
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
    vector3 weighted(0.0f, 0.0f, 0.0f);
    vector3 sum(0.0f, 0.0f, 0.0f);
    unsigned slot = 0;
    if (best != -1) {
        const vector4& light = shown[best];
        const vector4& color = diffuse[best];
        const vector4& from = nearest[best];
        if (light.w > 0.001f) {
            positions[0].Set(light.x, light.y, light.z, x_sqrt__Ff(light.w));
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
            const vector4& light = shown[index];
            const vector4& color = diffuse[index];
            const vector4& from = nearest[index];
            if (light.w > 0.001f) {
                positions[slot].Set(light.x, light.y, light.z, x_sqrt__Ff(light.w));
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
        positions[n].Clear();
        colors[n].Clear();
        speculars[n].Set(0.0f, 0.0f, 0.0f, 1.0f);
    }
    float all = sum.x + sum.y + sum.z;
    if (all == 0.0f) length = 1.0f;
    else length = (weighted.x + weighted.y + weighted.z) / all;
    speculars[0].w = length;
    SMEM_StackPopToMarker__Fv();
    return kept;
}

extern "C" {
inline void add(vector3& to, const vector3& v) { to.x += v.x; to.y += v.y; to.z += v.z; }
inline void addColor(vector3& to, const fcolor3& v) { to.x += v.r; to.y += v.g; to.z += v.b; }
inline void scale(vector3& v, float s) { v.Set(v.x * s, v.y * s, v.z * s); }

int GetPrimaryLightNearPoint__13CLightManagerFiR7vector3fR7vector3R7vector3R7vector3(CLightManager* self, int dynamicOnly, const vector3& point, float radius, vector3& position, vector3& color, vector3& specular) {
    float total = 0.0f;
    position.Set(0.0f, 0.0f, 0.0f);
    color.Set(0.0f, 0.0f, 0.0f);
    vector3 above(0.0f, 100.0f, 0.0f);
    specular.Set(1.0f, 1.0f, 1.0f);
    for (unsigned i = 0; i < self->lights.size(); ++i) {
        const CLight* light = self->lights[i];
        if (light && light->m_isActive && !(light->m_flags & (CLight::kAmbient | CLight::kAccent)) && (!dynamicOnly || light->m_flags & CLight::kDynamic)) {
            float weight;
            if (light->m_flags & CLight::kDirectional) {
                vector3 away = PositionOf(light);
                away.x = away.x * 100.0f + point.x;
                away.y = away.y * 100.0f + point.y;
                away.z = away.z * 100.0f + point.z;
                weight = light->m_shownColor.r + light->m_shownColor.g + light->m_shownColor.b;
                vector3 weighted(away.x * weight, away.y * weight, away.z * weight);
                add(position, weighted);
                total += weight;
                addColor(color, light->m_shownColor);
                addColor(specular, light->m_shownSpecular);
            } else {
                vector3 away;
                vector3 at = PositionOf(light);
                float falloff;
                if (light->m_flags & CLight::kSun) falloff = 1.0f;
                else {
                    away = at - point;
                    float distance = away.LengthSquared() - radius * radius;
                    if (distance < 0.0f) distance = 0.0f;
                    float reach = light->m_scale.x * 0.5f;
                    reach *= reach;
                    falloff = 0.0f;
                    if (distance < reach) {
                        float t = 1.0f - distance / reach;
                        falloff = (((14.222f * t - 23.1111f) * t + 8.8888f) * t + 1.0f) * t;
                    }
                }
                if (falloff > 0.0f) {
                    weight = light->m_shownColor.r + light->m_shownColor.g + light->m_shownColor.b;
                    weight *= falloff;
                    total += weight;
                    vector3 weighted(at.x * weight, at.y * weight, at.z * weight);
                    add(position, weighted);
                    addColor(color, light->m_shownColor);
                    addColor(specular, light->m_shownSpecular);
                }
            }
        }
    }
    if (self->lights.last() <= self->lights.first() || total == 0.0f) {
        position.Set(above.x, above.y, above.z);
        specular.Set(0.0f, 0.0f, 0.0f);
        color.Set(1.0f, 1.0f, 1.0f);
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
int CLightManager::GetBlendedLightsNearPoint(unsigned mode, const vector3& point, vector4* positions, vector4* colors, vector4* speculars) {
    int dynamicOnly = mode == 1;
    int count = lights.size();
    int i;
    if (!count) {
        if (dynamicOnly) {
            for (i = 0; i < 4; ++i) {
                colors[i].Set(0.0f, 0.0f, 0.0f, 1.0f);
                speculars[i].Set(0.0f, 0.0f, 0.0f, 1.0f);
            }
        } else {
            for (i = 0; i < 4; ++i) {
                colors[i].Set(1.0f, 1.0f, 1.0f, 1.0f);
                speculars[i].Set(1.0f, 1.0f, 1.0f, 1.0f);
            }
        }
        positions[0].Set(0.0f, 0.0f, -10000.0f, 1000000.0f);
        positions[1].Set(10000.0f, 10000.0f, 0.0f, 1000000.0f);
        positions[2].Set(-10000.0f, 10000.0f, 0.0f, 1000000.0f);
        return 3;
    }
    float weights[4];
    for (i = 0; i < 4; ++i) {
        weights[i] = 0.0f;
        positions[i].Clear();
        colors[i].Clear();
        speculars[i].Set(0.0f, 0.0f, 0.0f, 1.0f);
    }
    int used = 0;
    for (unsigned n = 0; n < count; ++n) {
        const CLight* light = lights[n];
        if (light && light->m_isActive && (mode == 3 || !(light->m_flags & CLight::kAccent))) {
            if (light->m_flags & CLight::kAmbient) {
                fcolor3& ambient = _g_pMaterialManager->material->ambient;
                ambient.Set(light->m_shownColor.r, light->m_shownColor.g, light->m_shownColor.b);
            } else if (!dynamicOnly || light->m_flags & CLight::kDynamic) {
                int slot = !dynamicOnly;
                if (light->m_flags & CLight::kAccent) slot = 2;
                else if (light->m_flags & CLight::kStatic) slot = 0;
                float weight;
                if (light->m_flags & CLight::kDirectional) {
                    vector3 away = PositionOf(light);
                    away.x = away.x * 100.0f + point.x;
                    away.y = away.y * 100.0f + point.y;
                    away.z = away.z * 100.0f + point.z;
                    ++used;
                    weight = light->m_shownColor.r + light->m_shownColor.g + light->m_shownColor.b;
                    weights[slot] += weight;
                    positions[slot] += vector4(away * weight);
                    positions[slot].w += 100000000.0f;
                    colors[slot] += vector4(light->m_shownColor);
                    speculars[slot] += vector4(light->m_shownSpecular);
                } else {
                    vector3 away;
                    vector3 at = PositionOf(light);
                    float reach, falloff;
                    if (light->m_flags & CLight::kSun) {
                        falloff = 1.0f;
                        reach = 1000000.0f;
                    } else {
                        away = at - point;
                        float distance = away.LengthSquared();
                        reach = light->m_scale.x * 0.5f;
                        falloff = 0.0f;
                        float reachSquared = reach * reach;
                        if (distance < reachSquared) {
                            float t = 1.0f - distance / reachSquared;
                            falloff = (((14.222f * t - 23.1111f) * t + 8.8888f) * t + 1.0f) * t;
                        }
                    }
                    if (falloff > 0.05f) {
                        weight = light->m_shownColor.r + light->m_shownColor.g + light->m_shownColor.b;
                        weight *= falloff;
                        weights[slot] += weight;
                        ++used;
                        positions[slot] += vector4(at * weight);
                        positions[slot].w += reach * weight;
                        colors[slot] += vector4(light->m_shownColor);
                        speculars[slot] += vector4(light->m_shownSpecular);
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
    if (weights[0] == 0.0f) positions[0].Set(0.0f, 100.0f, 0.0f, 1.0f);
    return used;
}

// The inline functions after this point belong to this file: normal globals behind the other functions, not linkonce copies.
#pragma implementation
#pragma interface

inline CLight::CLight(const char* name, const char* className, const char* geometryFileName) : CActor(name, className, geometryFileName) { Initialize(); }

inline CLight::~CLight() {}

inline void CLight::Update(float time) { CActor::Update(time); }

// Static point light.
inline CLight* CLight::MakeStaticPointLight(const char* name, const char* className, const char* geometryFileName) {
    CLight* light = new CLight(name, className, geometryFileName);
    light->m_flags = kStatic | kPoint;
    return light;
}

// Static accent light.
inline CLight* CLight::MakeAccentLight(const char* name, const char* className, const char* geometryFileName) {
    CLight* light = new CLight(name, className, geometryFileName);
    light->m_flags = kStatic | kAccent;
    return light;
}

// Static ambient light.
inline CLight* CLight::MakeAmbientLight(const char* name, const char* className, const char* geometryFileName) {
    CLight* light = new CLight(name, className, geometryFileName);
    light->m_flags = kStatic | kAmbient;
    return light;
}

// Static sun light.
inline CLight* CLight::MakeStaticSun(const char* name, const char* className, const char* geometryFileName) {
    CLight* light = new CLight(name, className, geometryFileName);
    light->m_flags = kStatic | kSun;
    return light;
}

// Dynamic point light.
inline CLight* CLight::MakeDynamicPointLight(const char* name, const char* className, const char* geometryFileName) {
    CLight* light = new CLight(name, className, geometryFileName);
    light->m_flags = kDynamic | kPoint;
    return light;
}

// Dynamic directional light.
inline CLight* CLight::MakeDynamicDirectionalLight(const char* name, const char* className, const char* geometryFileName) {
    CLight* light = new CLight(name, className, geometryFileName);
    light->m_flags = kDynamic | kDirectional;
    return light;
}

inline float CLight::Strength() const { return m_intensity; }

inline void CLight::SetStrength(float strength) {
    m_intensity = strength;
    CalculateColors();
}

inline fcolor3 CLight::Color() const { return m_color; }

inline void CLight::SetColor(const fcolor3& color) {
    m_color = color;
    CalculateColors();
}

extern "C" {
void __ct__Q25x_std46vector_P6CLight_Q25x_std19allocator_P6CLight__FRCQ25x_std19allocator_P6CLight_(Array<CLight*>*, const Allocator&);
void __ct__Q25x_std32vector_b_Q25x_std12allocator_b__FRCQ25x_std12allocator_b_(Array<bool>*, const Allocator&);
void __ct__Q25x_std32vector_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_(Array<int>*, const Allocator&);
void __ct__Q25x_std32vector_f_Q25x_std12allocator_f__FRCQ25x_std12allocator_f_(Array<float>*, const Allocator&);
void __dt__Q25x_std32vector_f_Q25x_std12allocator_f__Fv(Array<float>*, int);
void __dt__Q25x_std32vector_i_Q25x_std12allocator_i__Fv(Array<int>*, int);
void __dt__Q25x_std32vector_b_Q25x_std12allocator_b__Fv(Array<bool>*, int);
void __dt__Q25x_std46vector_P6CLight_Q25x_std19allocator_P6CLight__Fv(Array<CLight*>*, int);
CLight** find_light(CLight**, CLight**, CLight* const&);
void push_back_light(Array<CLight*>*, CLight* const&);
void erase_light(Array<CLight*>*, CLight**);

inline CLightManager* lightManagerConstruct(CLightManager* self) {
    self->search = lbl_8026895C[0];
    __ct__Q25x_std46vector_P6CLight_Q25x_std19allocator_P6CLight__FRCQ25x_std19allocator_P6CLight_(&self->lights, Allocator());
    __ct__Q25x_std32vector_b_Q25x_std12allocator_b__FRCQ25x_std12allocator_b_(&self->field18, Allocator());
    __ct__Q25x_std32vector_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_(&self->tree, Allocator());
    __ct__Q25x_std32vector_f_Q25x_std12allocator_f__FRCQ25x_std12allocator_f_(&self->weights, Allocator());
    return self;
}

int RemoveLight__13CLightManagerFP6CLight(CLightManager* self, CLight* light);
inline void __dt__13CLightManagerFv(CLightManager* self, int flags) {
    while (self->lights.size() != 0) RemoveLight__13CLightManagerFP6CLight(self, self->lights.back());
    __dt__Q25x_std32vector_f_Q25x_std12allocator_f__Fv(&self->weights, 2);
    __dt__Q25x_std32vector_i_Q25x_std12allocator_i__Fv(&self->tree, 2);
    __dt__Q25x_std32vector_b_Q25x_std12allocator_b__Fv(&self->field18, 2);
    __dt__Q25x_std46vector_P6CLight_Q25x_std19allocator_P6CLight__Fv(&self->lights, 2);
    if (flags & 1) __builtin_delete(self);
}

inline int AddLight__13CLightManagerFP6CLight(CLightManager* self, CLight* light) {
    if (find_light(self->lights.first(), self->lights.last(), light) != self->lights.last()) return 0;
    if (light->m_flags & CLight::kAccent) self->search = lbl_80268964[0];
    push_back_light(&self->lights, light);
    return 1;
}

inline int RemoveLight__13CLightManagerFP6CLight(CLightManager* self, CLight* light) {
    CLight** found = find_light(self->lights.first(), self->lights.last(), light);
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
inline int CLightManager::GetLightsNearPoint(unsigned mode, const vector3& point, vector4* positions, vector4* colors, vector4* speculars) {
    return (this->*search)(mode, point, positions, colors, speculars);
}


extern const char lbl_80268A30[] = "Blocking on an async load for CRC=%x.\n";
