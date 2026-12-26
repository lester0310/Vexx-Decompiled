// Vexx (GJXP51) - swoosh
// Range: 0x800A6174 - 0x800A9EDC. CSwooshSystem and CSwoosh: a trail of points that follows a position, drawn as a tube or a
// ribbon.
#include "game/swoosh_types.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80266020[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026604C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80266068[] = "Filename not saved in release builds.";
}

extern "C" {
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
int x_irand__Fii(int low, int high);
int x_strlen__FPCc(const char*);
void* __nw__FUi(unsigned int);
}

struct vector2 {
    float x, y;
    vector2() {}
    vector2(float x_, float y_) : x(x_), y(y_) {}
    void Set(float x_, float y_) {
        x = x_;
        y = y_;
    }
};
struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    vector3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    vector3 Cross(const vector3& other) const {
        return vector3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
    }
    // Scales a very short vector up before the second try. Returns 0 when there is no direction.
    int Normalize() {
        float square = LengthSquared();
        float scale;
        if (square >= 1e-7f) {
            scale = x_1oversqrt__Ff(square);
            *this *= scale;
            return 1;
        }
        float bigX = x * 1e6f;
        float bigY = y * 1e6f;
        float bigZ = z * 1e6f;
        square = bigX * bigX + bigY * bigY + bigZ * bigZ;
        if (square >= 1e-7f) {
            scale = x_1oversqrt__Ff(square);
            Set(bigX * scale, bigY * scale, bigZ * scale);
            return 1;
        }
        return 0;
    }
};
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator*(const vector3& a, float scale) { return vector3(a.x * scale, a.y * scale, a.z * scale); }

struct matrix4 {
    float xx, xy, xz, xw;
    float yx, yy, yz, yw;           // 16
    float zx, zy, zz, zw;           // 32
    float px, py, pz, pw;           // 48
    vector3 Position() const { return vector3(px, py, pz); }
    void SetAxes(const vector3& x, const vector3& y, const vector3& z) {
        xx = x.x;
        xy = x.y;
        xz = x.z;
        yx = y.x;
        yy = y.y;
        yz = y.z;
        zx = z.x;
        zy = z.y;
        zz = z.z;
    }
};
inline float Clamp(float value, float low, float high) { return value <= low ? low : value >= high ? high : value; }

namespace x_std {
template <class T> class allocator {
public:
    allocator() {}
};
// The members are calls to the copies in x_std.
template <class T, class Allocator = allocator<T> > class list {
public:
    struct node {
        node* next;
        node* previous;
        T value;                            // 8
    };
    struct iterator {
        node* position;
        T& operator*() const { return position->value; }
        iterator& operator++() {
            position = position->next;
            return *this;
        }
        iterator& operator--() {
            position = position->previous;
            return *this;
        }
        bool operator!=(const iterator& other) const { return position != other.position; }
        bool operator==(const iterator& other) const { return position == other.position; }
    };
    list(const Allocator& allocator = Allocator());
    ~list();
    iterator begin();
    iterator end();
    iterator erase(iterator);
    T& front();
    T& back();
    void push_back(const T&);
    void pop_front();
    bool empty() const;
    unsigned int size() const;
private:
    int words[5];
};
class string {
public:
    string() : data(m_EmptyData) {}
    ~string() {
        if (data != m_EmptyData)
            Delete();
    }
    string& operator=(const char*);
private:
    void Delete();
    static char* m_EmptyData;
    char* data;
};
}

extern "C" {
vector3* x_fn_malloc__FiPCci(int size, const char* name, int);
void x_free__FPv(vector3*);
}

// Where the source of a swoosh was.
struct SwooshSample {
    vector3 position;
    float angle;                    // 12
    vector3 scale;                  // 16
};

// One point of the trail.
class CPosType {
public:
    vector3 position;
    float angle;                    // 12
    vector3 scale;                  // 16
    vector3* verts;                 // 28: the cross section, in "buffer" when it has two points
    vector3 buffer[2];              // 32
    float length;                   // 56: distance to the next point
    float age;                      // 60: 1 when the point ends
    float alpha;                    // 64
    float birth;                    // 68
    float size;                     // 72
    float u;                        // 76
    float fraction;                 // 80: position in the trail, for the colors
    vector3 side;                   // 84
    vector3 normal;                 // 96
    vector3 direction;              // 108
    CPosType(int count) { verts = count <= 2 ? buffer : x_fn_malloc__FiPCci(count * sizeof(vector3), "", 0); }
    ~CPosType() {
        if (verts != buffer)
            x_free__FPv(verts);
    }
};
typedef x_std::list<CPosType> PointList;

struct SwooshColor {
    unsigned char blue, green, red, alpha;
    SwooshColor(float blue_, float green_, float red_, float alpha_)
        : blue(static_cast<int>(blue_)), green(static_cast<int>(green_)), red(static_cast<int>(red_)),
          alpha(static_cast<int>(alpha_)) {}
};
// Two points of the cross section of a segment.
struct SwooshEdge {
    int firstOfRing;
    SwooshColor colors[2];          // 4
    vector3 texture;                // 12: u of both points and v
    vector3 from;                   // 24
    vector3 to;                     // 36
};
class CSwoosh;
struct CRenderSwooshPoint {
    CSwoosh* swoosh;
    int edgeCount;                  // 4
    SwooshEdge edges[8];            // 8
};
class CRenderSwooshTable {
public:
    int count;
    int word4;
    CRenderSwooshPoint* points;     // 8
    void Clear();
};
class CActorTypeInfo;
class CActor {
public:
    int words[127];
    CActorTypeInfo* typeInfo;       // 508
};
class CDebug;

class CSwooshSystem {
public:
    int word0;
    unsigned int maxPoints;         // 4
    unsigned int pointCount;        // 8
    float time12;
    CSwooshManager* manager;        // 16
    CLoadParticle* loader;          // 20
    CRenderSwooshTable* table;      // 24
    int word28;
    matrix4 camera;                 // 32
    x_std::list<CSwoosh*> swooshes; // 96
    CSwooshSystem(unsigned int maxPoints, CSwooshManager* manager, CLoadParticle* loader, float time);
    ~CSwooshSystem();
    void Advance(float time);
    void Initialise(CRenderSwooshTable* table);
    vector3 GetCameraPos() const { return camera.Position(); }
};

enum SwipeMode { kSwipeNone, kSwipeRight, kSwipeLeft };

class CSwoosh {
public:
    CSwooshSystem* system;
    CSwooshDefinition* definition;  // 4
    int started;                    // 8
    x_std::string name;             // 12
    vector3* position;              // 16: 0 when the source is gone
    float* angle;                   // 20
    vector3* scale;                 // 24
    float startTime;                // 28
    float time;                     // 32
    float sampleTime;               // 36
    float alpha;                    // 40
    float textureDistance;          // 44: length of the points that are gone
    float totalLength;              // 48
    int texture52;                  // 52: -1 after a change of texture
    int words56[7];
    int dead;                       // 84
    float startAlphaAll;            // 88
    int fadeAll;                    // 92
    float timeFadeAll;              // 96
    float timeEndAll;               // 100
    matrix4 frame;                  // 104: normal, side and direction of the last point
    int currentTexture;             // 168
    unsigned int startTexture;      // 172
    float time176;
    int alignScreen;                // 180
    int swipeMode;                  // 184
    float sampleFps;                // 188
    int useSplines;                 // 192
    SwooshSample sample;            // 196
    SwooshSample nextSample;        // 224
    vector3 previous;               // 252
    int sampleCount;                // 264
    PointList points;               // 268
    PointList otherPoints;          // 288
    int useHotpoint;                // 308
    SwooshSample otherSample;       // 312: the same for the hot point
    SwooshSample nextOtherSample;   // 340
    vector3 otherPrevious;          // 368
    int paused;                     // 380
    CActor* actor;                  // 384
    int hotpoint;                   // 388
    int visible;                    // 392
    int word396;
    CSwoosh(CSwooshSystem* system, const char* name, vector3* position, float* angle, vector3* scale, float time, CActor* actor);
};

extern const float lbl_80265C60;
extern unsigned int MAX_TEXTURES__8CPartDef;
extern CDebug lbl_80309C00;

extern "C" {
CSwooshDefinition* GetSwooshDefinition__14CSwooshManagerFPCc(CSwooshManager*, const char* name);
int FindHotPointIndex__14CActorTypeInfoCFPCc(const CActorTypeInfo*, const char*);
void GetHotPoint__6CActorCFiR7matrix4(const CActor*, int, matrix4&);
bool AddOk__18CRenderSwooshTableFv(CRenderSwooshTable*);
void RenderSwooshTable__FR18CRenderSwooshTable(CRenderSwooshTable*);
void PushPoint__7CSwooshFRQ25x_std46list_8CPosType(PointList&, CPosType&);
void UNREF__FRC8CPosType(const CPosType&);
void ignore_arena_count__FRCUi(const unsigned int&);
void Print__7CDebugIFiPCce(CDebug*, int, const char*, ...);

void AddNewPoints__7CSwooshFf(CSwoosh* self, float time);
void GetInterpPoint__7CSwooshFRQ27CSwoosh16SourceSampleTypefRC7vector3RC7vector3RC7vector3RC7vector3(CSwoosh* self, vector3& result, float t, const vector3& from, const vector3& to, const vector3& tangentFrom,
                 const vector3& tangentTo);
void GetNormal__7CSwooshFiRC7vector3R7vector3(CSwoosh* self, int first, const vector3& direction, vector3& normal);
void CalcNewPoint__7CSwooshFR8CPosTypefi(CSwoosh* self, CPosType& point, float time, int first);
void CalcNewPoint2__7CSwooshFR8CPosTypeR8CPosTypefi(CSwoosh* self, CPosType& point, CPosType& other, float time, int first);
void DropInNewPoint__7CSwooshFfRC7vector3fRC7vector3(CSwoosh* self, float time, const vector3& position, float angle,
                                                     const vector3& scale);
void DropInNewPoint2__7CSwooshFfRC7vector3fRC7vector3RC7vector3fRC7vector3(CSwoosh* self, float time, const vector3& position, float angle, const vector3& scale,
                 const vector3& otherPosition, float otherAngle, const vector3& otherScale);
void Advance__7CSwooshFf(CSwoosh* self, float time);
void InitShapes__7CSwooshFv();
void RotateShape__7CSwooshFR8CPosType(CSwoosh* self, CPosType& point);
int AdvanceSegments__7CSwooshFf(CSwoosh* self, float time);
void Render__7CSwooshFv(CSwoosh* self);
void RenderEdge__7CSwooshFR18CRenderSwooshPointRC8CPosTypeRC8CPosTypeUii(CSwoosh* self, CRenderSwooshPoint& point, const CPosType& from, const CPosType& to, unsigned int index,
                 int first);
SwooshColor SetEdgeColor__7CSwooshFRC8CPosTypeUi(CSwoosh* self, const CPosType& point, unsigned int index);
int TexturePick__7CSwooshFf(CSwoosh* self, float time);
void CalcRibbon__7CSwooshFv(CSwoosh* self);
void KillAll__13CSwooshSystemFv(CSwooshSystem* self);
void RenderSegment__7CSwooshFiR8CPosTypeR8CPosTypefUi(CSwoosh* self, int first, CPosType& from, CPosType& to, float distance, unsigned int index);
void GetSegUV__7CSwooshFiRfRfffUi(CSwoosh* self, int first, float& u0, float& u1, float distance, float length, unsigned int index);
}

// Cross sections: tubes of 3 to 8 points, ribbons of 2 to 8 points, and the two ribbons that lie at one side.
static vector3 sTubes[6][8];
static vector3 sRibbons[4][8];
static vector3 sSwipes[2][4];

// 0x800A6174 (420 bytes)
void CSwooshSystem::Advance(float time) {
    pointCount = 0;
    x_std::list<CSwoosh*>::iterator end = swooshes.end();
    x_std::list<CSwoosh*>::iterator it;
    for (it = swooshes.begin(); it != end; ++it)
        pointCount += (*it)->points.size();
    for (it = swooshes.begin(); it != end;) {
        CSwoosh* swoosh = *it;
        if (swoosh->dead) {
            delete swoosh;
            it = swooshes.erase(it);
        } else {
            if (swoosh->position != 0 && !swoosh->paused)
                AddNewPoints__7CSwooshFf(swoosh, time);
            Advance__7CSwooshFf(swoosh, time);
            ++it;
        }
    }
}

// 0x800A6318 (536 bytes)
CSwoosh::CSwoosh(CSwooshSystem* system_, const char* name_, vector3* position_, float* angle_, vector3* scale_, float time_,
                 CActor* actor_) {
    started = 0;
    name = name_;
    startTime = time_;
    position = position_;
    angle = angle_;
    scale = scale_;
    time = time_;
    texture52 = -1;
    system = system_;
    sampleTime = time_;
    totalLength = 0.0f;
    useSplines = 0;
    sampleCount = 0;
    textureDistance = 1.0f;
    useHotpoint = 0;
    paused = 0;
    dead = 0;
    sampleFps = lbl_80265C60;
    actor = 0;
    hotpoint = -1;
    visible = 1;
    definition = GetSwooshDefinition__14CSwooshManagerFPCc(system_->manager, name_);
    if (definition != 0) {
        startAlphaAll = definition->startAlphaAll;
        fadeAll = definition->fadeAll;
        timeFadeAll = definition->timeFadeAll;
        timeEndAll = definition->timeEndAll;
        alpha = startAlphaAll / 255.0f;
        sampleFps = definition->sampleFps;
        useSplines = definition->useSplines;
        if (x_strlen__FPCc(definition->hotpointName) > 0 && actor_ != 0) {
            useHotpoint = 1;
            actor = actor_;
            hotpoint = FindHotPointIndex__14CActorTypeInfoCFPCc(actor_->typeInfo, definition->hotpointName);
        } else {
            useHotpoint = 0;
        }
        alignScreen = definition->shape == kShapeRibbon && definition->verts == 2 && definition->alignScreen;
        int type = definition->swipeType;
        int mode;
        if (type == 0 || definition->shape != kShapeRibbon || definition->verts != 2 || definition->alignScreen)
            mode = kSwipeNone;
        else
            mode = type == 1 ? kSwipeRight : kSwipeLeft;
        swipeMode = mode;
    }
}

extern "C" {
static inline void GetCurrentHotpoint(CSwoosh* self, SwooshSample& sample) {
    if (self->useHotpoint && self->actor != 0) {
        matrix4 hotpoint;
        GetHotPoint__6CActorCFiR7matrix4(self->actor, self->hotpoint, hotpoint);
        sample.position = hotpoint.Position();
        sample.angle = 0.0f;
        sample.scale.x = 1.0f;
        sample.scale.y = 1.0f;
        sample.scale.z = 1.0f;

    }
}

// 0x800A6530 (2908 bytes): AddNewPoints__7CSwooshFf
void AddNewPoints__7CSwooshFf(CSwoosh* self, float time) {
    unsigned int count = (time - self->sampleTime) * self->sampleFps + 0.5f;
    int useSplines = self->useSplines;
    int useHotpoint = self->useHotpoint;
    int previousSet = 0;
    PointList::iterator lastIt;
    if (self->points.size() != 0 && count == 0)
        return;
    if (!useSplines || self->sampleCount == 0) {
        self->sample.position = *self->position;
        self->sample.angle = *self->angle;
        self->sample.scale = *self->scale;
        if (useHotpoint)
            GetCurrentHotpoint(self, self->otherSample);
        if (useSplines)
            ++self->sampleCount;
    } else {
        if (self->sampleCount == 2) {
            self->sample.position = self->nextSample.position;
            self->sample.angle = self->nextSample.angle;
            self->sample.scale = self->nextSample.scale;
            if (useHotpoint) {
                self->otherSample.position = self->nextOtherSample.position;
                self->otherSample.angle = self->nextOtherSample.angle;
                self->otherSample.scale = self->nextOtherSample.scale;
            }
        } else {
            ++self->sampleCount;
        }
        self->nextSample.position = *self->position;
        self->nextSample.angle = *self->angle;
        self->nextSample.scale = *self->scale;
        if (useHotpoint)
            GetCurrentHotpoint(self, self->nextOtherSample);
    }
    if (self->points.size() == 0) {
        if (!useHotpoint)
            DropInNewPoint__7CSwooshFfRC7vector3fRC7vector3(self, time, self->sample.position, self->sample.angle,
                                                            self->sample.scale);
        else
            DropInNewPoint2__7CSwooshFfRC7vector3fRC7vector3RC7vector3fRC7vector3(self, time, self->sample.position, self->sample.angle, self->sample.scale,
                        self->otherSample.position, self->otherSample.angle, self->otherSample.scale);
        if (useSplines)
            --self->sampleCount;
        return;
    }
    if (useSplines && static_cast<unsigned int>(self->sampleCount) <= 1)
        return;
    float step = 1.0f / count;
    float t = step;
    vector3 previous = self->previous;
    vector3 otherPrevious = self->otherPrevious;
    SwooshSample sample = self->sample;
    vector3 from;
    SwooshSample other = self->otherSample;
    SwooshSample between, otherBetween;
    vector3 to, tangentFrom, tangentTo;
    vector3 otherFrom, otherTo, otherTangentFrom, otherTangentTo;
    PointList::iterator it = self->points.end();
    --it;
    const CPosType& last = *it;
    PointList::iterator otherIt;
    otherIt = it;
    if (useHotpoint) {
        otherIt = self->otherPoints.end();
        --otherIt;
    }
    const CPosType& otherLast = *otherIt;
    if (useSplines) {
        from = last.position;
        if (self->points.size() <= 1)
            tangentFrom = sample.position - last.position;
        else
            tangentFrom = (sample.position - previous) * 0.5f;
        to = sample.position;
        tangentTo = (self->nextSample.position - last.position) * 0.5f;
        if (useHotpoint) {
            otherFrom = otherLast.position;
            if (self->otherPoints.size() <= 1)
                otherTangentFrom = other.position - otherLast.position;
            else
                otherTangentFrom = (other.position - otherPrevious) * 0.5f;
            otherTo = other.position;
            otherTangentTo = (self->nextOtherSample.position - otherLast.position) * 0.5f;
        }
    }
    float start = self->sampleTime;
    while (--count) {
        if (useSplines) {
            GetInterpPoint__7CSwooshFRQ27CSwoosh16SourceSampleTypefRC7vector3RC7vector3RC7vector3RC7vector3(self, between.position, t, from, to, tangentFrom, tangentTo);
            if (useHotpoint)
                GetInterpPoint__7CSwooshFRQ27CSwoosh16SourceSampleTypefRC7vector3RC7vector3RC7vector3RC7vector3(self, otherBetween.position, t, otherFrom, otherTo, otherTangentFrom, otherTangentTo);
        } else {
            between.position.x = last.position.x + t * (sample.position.x - last.position.x);
            between.position.y = last.position.y + t * (sample.position.y - last.position.y);
            between.position.z = last.position.z + t * (sample.position.z - last.position.z);
            if (useHotpoint) {
                otherBetween.position.x = otherLast.position.x + t * (other.position.x - otherLast.position.x);
                otherBetween.position.y = otherLast.position.y + t * (other.position.y - otherLast.position.y);
                otherBetween.position.z = otherLast.position.z + t * (other.position.z - otherLast.position.z);
            }
        }
        between.angle = last.angle + t * (sample.angle - last.angle);
        between.scale.x = last.scale.x + t * (sample.scale.x - last.scale.x);
        between.scale.y = last.scale.y + t * (sample.scale.y - last.scale.y);
        between.scale.z = last.scale.z + t * (sample.scale.z - last.scale.z);
        if (useHotpoint) {
            otherBetween.angle = otherLast.angle + t * (other.angle - otherLast.angle);
            otherBetween.scale.x = otherLast.scale.x + t * (other.scale.x - otherLast.scale.x);
            otherBetween.scale.y = otherLast.scale.y + t * (other.scale.y - otherLast.scale.y);
            otherBetween.scale.z = otherLast.scale.z + t * (other.scale.z - otherLast.scale.z);
        }
        float when = start + t * (time - start);
        if (!previousSet && self->points.size() != 0) {
            lastIt = self->points.end();
            --lastIt;
            previous = (*lastIt).position;
            if (useHotpoint) {
                lastIt = self->otherPoints.end();
                --lastIt;
                otherPrevious = (*lastIt).position;
            }
            previousSet = 1;
        }
        if (!useHotpoint)
            DropInNewPoint__7CSwooshFfRC7vector3fRC7vector3(self, when, between.position, between.angle, between.scale);
        else
            DropInNewPoint2__7CSwooshFfRC7vector3fRC7vector3RC7vector3fRC7vector3(self, when, between.position, between.angle, between.scale, otherBetween.position, otherBetween.angle,
                        otherBetween.scale);
        t += step;
    }
    if (!previousSet && self->points.size() != 0) {
        lastIt = self->points.end();
        --lastIt;
        previous = (*lastIt).position;
        if (useHotpoint) {
            lastIt = self->points.end();    // the original reads the first list here
            --lastIt;
            otherPrevious = (*lastIt).position;
        }
        previousSet = 1;
    }
    if (!useHotpoint)
        DropInNewPoint__7CSwooshFfRC7vector3fRC7vector3(self, time, sample.position, sample.angle, sample.scale);
    else
        DropInNewPoint2__7CSwooshFfRC7vector3fRC7vector3RC7vector3fRC7vector3(self, time, sample.position, sample.angle, sample.scale, other.position, other.angle, other.scale);
    self->previous = previous;
    self->otherPrevious = otherPrevious;
}

// 0x800A708C (340 bytes): GetInterpPoint__7CSwooshF..., a point of a Hermite curve
void GetInterpPoint__7CSwooshFRQ27CSwoosh16SourceSampleTypefRC7vector3RC7vector3RC7vector3RC7vector3(CSwoosh*, vector3& result, float t, const vector3& from, const vector3& to, const vector3& tangentFrom,
                 const vector3& tangentTo) {
    float square = t * t;
    float cube = square * t;
    result = from * (2.0f * cube - 3.0f * square + 1.0f) + to * (-2.0f * cube + 3.0f * square) +
             tangentFrom * (cube - 2.0f * square + t) + tangentTo * (cube - square);
}

// 0x800A71E0 (376 bytes). A vector at right angles to the direction.
void GetNormal__7CSwooshFiRC7vector3R7vector3(CSwoosh* self, int first, const vector3& direction, vector3& normal) {
    if (first == 0) {
        normal = direction.Cross(vector3(self->frame.yx, self->frame.yy, self->frame.yz));
    } else {
        float x = direction.x;
        if (x < 0.0f)
            x = -x;
        float y = direction.y;
        if (y < 0.0f)
            y = -y;
        float z = direction.z;
        if (z < 0.0f)
            z = -z;
        // The axis with the smallest part.
        vector3 axis;
        if (x < y && x < z)
            axis.Set(1.0f, 0.0f, 0.0f);
        else if (y < z)
            axis.Set(0.0f, 1.0f, 0.0f);
        else
            axis.Set(0.0f, 0.0f, 1.0f);
        normal = direction.Cross(axis);
    }
}

// 0x800A7358 (1172 bytes). Finishes the last point of the trail, now that the next one is known.
void CalcNewPoint__7CSwooshFR8CPosTypefi(CSwoosh* self, CPosType& point, float time, int first) {
    CPosType& last = self->points.back();
    vector3 direction = point.position - last.position;
    last.length = direction.Length();
    self->totalLength += last.length;
    if (!direction.Normalize())
        direction = last.direction;
    vector3 normal;
    GetNormal__7CSwooshFiRC7vector3R7vector3(self, first, direction, normal);
    normal.Normalize();
    vector3 side = normal.Cross(direction);
    if (!first) {
        side = (side + last.side) * 0.5f;
        normal = (normal + last.normal) * 0.5f;
        direction = (direction + last.direction) * 0.5f;
    }
    self->frame.SetAxes(normal, side, direction);
    RotateShape__7CSwooshFR8CPosType(self, last);
    last.age = 0.0f;
    last.birth = time;
    last.alpha = 1.0f;
    last.size = self->definition->sizeStart;
    point.side = side;
    point.normal = normal;
    point.direction = direction;
}

// 0x800A77EC (736 bytes): CalcNewPoint2__7CSwooshFR8CPosTypeR8CPosTypefi. For a trail between two positions.
void CalcNewPoint2__7CSwooshFR8CPosTypeR8CPosTypefi(CSwoosh* self, CPosType& point, CPosType&, float time, int first) {
    CPosType& last = self->points.back();
    CPosType& otherLast = self->otherPoints.back();
    vector3 direction = point.position - last.position;
    last.length = direction.Length();
    self->totalLength += last.length;
    if (!direction.Normalize())
        direction = last.direction;
    if (!first)
        direction = (direction + last.direction) * 0.5f;
    last.scale.x = 1.0f;
    last.scale.y = 1.0f;
    last.scale.z = 1.0f;
    if (self->swipeMode != kSwipeNone) {
        last.verts[0].x = 0.0f;
        last.verts[0].y = 0.0f;
        last.verts[0].z = 0.0f;
        last.verts[1] = otherLast.position - last.position;
    }
    last.age = 0.0f;
    last.birth = time;
    last.alpha = 1.0f;
    last.size = 1.0f;
    point.direction = direction;
}

// The list takes over the cross section of the point.
static inline void AddPoint(CSwoosh* self, PointList& list, CPosType& point) {
    PushPoint__7CSwooshFRQ25x_std46list_8CPosType(list, point);
    point.verts = 0;
    if (self->definition->verts <= 2) {
        CPosType& added = list.back();
        added.verts = added.buffer;
    }
}

// 0x800A7AC4 (400 bytes)
void DropInNewPoint__7CSwooshFfRC7vector3fRC7vector3(CSwoosh* self, float time, const vector3& position, float angle,
                                                     const vector3& scale) {
    float age = time - self->startTime;
    CPosType point(self->definition->verts);
    point.position = position;
    point.angle = angle;
    point.scale = scale;
    if (self->points.size() == 0) {
        AddPoint(self, self->points, point);
    } else if (self->system->pointCount < self->system->maxPoints) {
        CalcNewPoint__7CSwooshFR8CPosTypefi(self, point, age, self->points.size() == 1);
        AddPoint(self, self->points, point);
    }
    self->sampleTime = time;
}

// 0x800A7C5C (656 bytes): DropInNewPoint2__7CSwooshFfRC7vector3fRC7vector3RC7vector3fRC7vector3
void DropInNewPoint2__7CSwooshFfRC7vector3fRC7vector3RC7vector3fRC7vector3(CSwoosh* self, float time, const vector3& position, float angle, const vector3& scale,
                 const vector3& otherPosition, float otherAngle, const vector3& otherScale) {
    float age = time - self->startTime;
    CPosType point(self->definition->verts);
    CPosType other(self->definition->verts);
    point.position = position;
    point.angle = angle;
    point.scale = scale;
    other.position = otherPosition;
    other.angle = otherAngle;
    other.scale = otherScale;
    if (self->points.size() == 0) {
        AddPoint(self, self->points, point);
        AddPoint(self, self->otherPoints, other);
    } else if (self->system->pointCount < self->system->maxPoints) {
        CalcNewPoint2__7CSwooshFR8CPosTypeR8CPosTypefi(self, point, other, age, self->otherPoints.size() == 1);
        AddPoint(self, self->points, point);
        AddPoint(self, self->otherPoints, other);
    }
    self->sampleTime = time;
}

// 0x800A7EEC (300 bytes): Advance__7CSwooshFf
void Advance__7CSwooshFf(CSwoosh* self, float time) {
    if (!AdvanceSegments__7CSwooshFf(self, time)) {
        self->dead = 1;
        return;
    }
    if (self->fadeAll) {
        if (time - self->startTime > self->timeEndAll) {
            self->dead = 1;
            return;
        }
        if (self->timeFadeAll > 0.0f) {
            float left = self->startTime + self->timeEndAll - time;
            if (self->timeFadeAll > left) {
                self->alpha = self->startAlphaAll / 255.0f * left / self->timeFadeAll;
                self->alpha = Clamp(self->alpha, 0.0f, 1.0f);
            }
        }
    }
    if (self->definition->texType != 2) {
        int texture = TexturePick__7CSwooshFf(self, time - self->startTime);
        if (texture == -1) {
            self->dead = 1;
            return;
        }
        self->currentTexture = texture;
    }
    if (!self->started) {
        self->started = 1;
        self->startTexture = self->currentTexture;
    }
    self->time = time;
}

// 0x800A8018 (604 bytes): InitShapes__7CSwooshFv
void InitShapes__7CSwooshFv() {
    float sine, cosine;
    for (unsigned int i = 0; i < 6; ++i) {
        for (unsigned int j = 0; j < i + 3; ++j) {
            x_sincos__FfRfRf(j * 6.2831855f / (i + 3), sine, cosine);
            vector2 point;
            point.x = cosine - sine * 0.0f;
            point.y = sine + cosine * 0.0f;
            sTubes[i][j].Set(point.x, point.y, 0.0f);
        }
    }
    for (unsigned int i = 0; i < 4; ++i) {
        float step = 6.2831855f / ((i + 1) * 2);
        for (unsigned int j = 0; j < (i + 1) * 2; ++j) {
            x_sincos__FfRfRf(j * step, sine, cosine);
            vector2 point;
            point.x = cosine - sine * 0.0f;
            point.y = sine + cosine * 0.0f;
            sRibbons[i][j].Set(point.x, point.y, 0.0f);
        }
    }
    sSwipes[0][0].Set(0.0f, 0.0f, 0.0f);
    sSwipes[0][1].Set(2.0f, 0.0f, 0.0f);
    sSwipes[1][0].Set(0.0f, 0.0f, 0.0f);
    sSwipes[1][1].Set(-2.0f, 0.0f, 0.0f);
}

// Turns the point by an angle, and then into the frame of the last point.
static inline void PlaceTurned(CSwoosh* self, vector3& result, vector2& point, const float& sine, const float& cosine) {
    if (point.y == 0.0f) {
        if (point.x == 0.0f) {
            result.Set(0.0f, 0.0f, 0.0f);
        } else {
            point.x = cosine * point.x - sine * point.y;
            result.Set(self->frame.xx * point.x, self->frame.xy * point.x, self->frame.xz * point.x);
        }
    } else if (point.x == 0.0f) {
        point.y = cosine * point.y + sine * point.x;
        result.Set(self->frame.yx * point.y, self->frame.yy * point.y, self->frame.yz * point.y);
    } else {
        point = vector2(cosine * point.x - sine * point.y, cosine * point.y + sine * point.x);
        result.Set(self->frame.xx * point.x + self->frame.yx * point.y, self->frame.xy * point.x + self->frame.yy * point.y,
                   self->frame.xz * point.x + self->frame.yz * point.y);
    }
}
static inline void Place(CSwoosh* self, vector3& result, const vector2& point) {
    if (point.y == 0.0f) {
        if (point.x == 0.0f)
            result.Set(0.0f, 0.0f, 0.0f);
        else
            result.Set(self->frame.xx * point.x, self->frame.xy * point.x, self->frame.xz * point.x);
    } else if (point.x == 0.0f) {
        result.Set(self->frame.yx * point.y, self->frame.yy * point.y, self->frame.yz * point.y);
    } else {
        result.Set(self->frame.xx * point.x + self->frame.yx * point.y, self->frame.xy * point.x + self->frame.yy * point.y,
                   self->frame.xz * point.x + self->frame.yz * point.y);
    }
}

// The same for a point that is a plain copy; it is read again for each case.
static inline void PlaceCopy(CSwoosh* self, vector3& result, vector2& point, const vector3& source) {
    if (point.y == 0.0f) {
        if (point.x == 0.0f) {
            result.Set(0.0f, 0.0f, 0.0f);
        } else {
            point.x = source.x;
            result.Set(self->frame.xx * point.x, self->frame.xy * point.x, self->frame.xz * point.x);
        }
    } else if (point.x == 0.0f) {
        point.y = source.y;
        result.Set(self->frame.yx * point.y, self->frame.yy * point.y, self->frame.yz * point.y);
    } else {
        point.Set(source.x, source.y);
        result.Set(self->frame.xx * point.x + self->frame.yx * point.y, self->frame.xy * point.x + self->frame.yy * point.y,
                   self->frame.xz * point.x + self->frame.yz * point.y);
    }
}

// 0x800A8274 (1472 bytes). Turns the cross section into the frame of the point.
void RotateShape__7CSwooshFR8CPosType(CSwoosh* self, CPosType& point) {
    const vector3* shape = 0;
    switch (self->definition->shape) {
    case kShapeTube:
        shape = sTubes[self->definition->verts - 3];
        break;
    case kShapeRibbon:
        if (self->swipeMode != kSwipeNone)
            shape = sSwipes[self->swipeMode - 1];
        else
            shape = sRibbons[self->definition->verts / 2 - 1];
        break;
    }
    float sine = 0.0f, cosine = 0.0f;
    int rotate;
    if (self->definition->useRotate && point.angle > 0.0001f) {
        rotate = 1;
        x_sincos__FfRfRf(point.angle, sine, cosine);
    } else {
        rotate = 0;
    }
    vector2 corner;
    vector3* result = point.verts;
    vector3* end = result + self->definition->verts;
    if (self->definition->useScale) {
        float scaleX = point.scale.x * point.scale.z;
        float scaleY = point.scale.y * point.scale.z;
        if (rotate) {
            for (; result != end; ++result, ++shape) {
                corner.Set(shape->x * scaleX, shape->y * scaleY);
                PlaceTurned(self, *result, corner, sine, cosine);
            }
        } else {
            for (; result != end; ++result, ++shape) {
                corner.Set(shape->x * scaleX, shape->y * scaleY);
                Place(self, *result, corner);
            }
        }
    } else if (rotate) {
        for (; result != end; ++result, ++shape) {
            corner.Set(shape->x, shape->y);
            PlaceTurned(self, *result, corner, sine, cosine);
        }
    } else {
        for (; result != end; ++result, ++shape) {
            corner.Set(shape->x, shape->y);
            PlaceCopy(self, *result, corner, *shape);
        }
    }
}

// 0x800A8834 (544 bytes): AdvanceSegments__7CSwooshFf. Returns 0 when the trail has ended.
int AdvanceSegments__7CSwooshFf(CSwoosh* self, float time) {
    if (self->points.size() <= 1)
        return 1;
    PointList::iterator other = self->otherPoints.begin();
    PointList::iterator it, next;
    it = self->points.begin();
    next = it;
    ++next;
    // INFERRED, approved exception (see AGENTS.md): retail shows that a condition stood here and left no instructions. The test of useHotpoint is
    // well supported, the body is a guess. It only moves a local iterator that nothing reads, so a port can drop the block.
    if (self->useHotpoint) {
        PointList::iterator otherNext = other;
        ++otherNext;
    }
    int useHotpoint = self->useHotpoint;
    time -= self->startTime;
    float rate = 1.0f / self->definition->timeEndSeg;
    float sizeStart = self->definition->sizeStart;
    float sizeEnd = self->definition->sizeEnd;
    float timeFade = self->definition->timeFadeSeg;
    float ended = time - self->definition->timeEndSeg;
    float totalLength = self->totalLength;
    float textureDistance = self->textureDistance;
    PointList::iterator end = self->points.end();
    while (next != end) {
        CPosType& point = *it;
        point.age = (time - point.birth) * rate;
        if (point.age > 1.0f) {
            totalLength -= point.length;
            textureDistance += point.length;
            it = self->points.erase(it);
            ++next;
            if (useHotpoint)
                other = self->otherPoints.erase(other);
            if (self->points.size() <= 1) {
                self->totalLength = totalLength;
                self->textureDistance = textureDistance;
                return 0;
            }
        } else {
            point.size = point.age * (sizeEnd - sizeStart) + sizeStart;
            float left = point.birth - ended;
            if (left < timeFade)
                point.alpha = left / timeFade;
            ++it;
            ++next;
            if (useHotpoint)
                ++other;
        }
    }
    self->totalLength = totalLength;
    self->textureDistance = textureDistance;
    return 1;
}

// 0x800A8A54 (552 bytes): Render__7CSwooshFv
void Render__7CSwooshFv(CSwoosh* self) {
    if (self->dead || self->points.size() <= 1 || !self->visible)
        return;
    if (self->alignScreen)
        CalcRibbon__7CSwooshFv(self);
    PointList::iterator it = self->points.begin();
    PointList::iterator end = self->points.end();
    CPosType& start = *it;
    ++it;
    CPosType from = start;
    --end;
    float distance = 0.0f;
    float scale = 1.0f / self->totalLength;
    unsigned int index = 0;
    int first = 1;
    while (it != end) {
        CPosType& to = *it;
        ++it;
        from.fraction = distance * scale;
        to.fraction = (distance + from.length) * scale;
        if (!AddOk__18CRenderSwooshTableFv(self->system->table)) {
            from.verts = 0;
            return;
        }
        RenderSegment__7CSwooshFiR8CPosTypeR8CPosTypefUi(self, first, from, to, distance, index);
        first = 0;
        distance += from.length;
        from = to;
        ++index;
    }
    from.verts = 0;
}

// 0x800A8C7C (756 bytes): RenderEdge__7CSwooshFR18CRenderSwooshPointRC8CPosTypeRC8CPosTypeUii
void RenderEdge__7CSwooshFR18CRenderSwooshPointRC8CPosTypeRC8CPosTypeUii(CSwoosh* self, CRenderSwooshPoint& point, const CPosType& from, const CPosType& to, unsigned int index,
                 int first) {
    int vert = index % self->definition->verts;
    SwooshEdge& edge = point.edges[point.edgeCount];
    vector3 start, end;
    if (self->alignScreen) {
        start = from.verts[vert];
        end = to.verts[vert];
    } else {
        start = from.position + from.verts[vert] * from.size;
        end = to.position + to.verts[vert] * to.size;
    }
    if (self->definition->texType != 2) {
        float v = 0.0f;
        switch (self->definition->shape) {
        case kShapeTube:
            v = static_cast<float>(index) / static_cast<float>(self->definition->verts);
            break;
        case kShapeRibbon:
            if (vert >= self->definition->verts / 2)
                v = 1.0f;
            break;
        }
        edge.texture.Set(from.u, to.u, v);
    }
    edge.colors[0] = SetEdgeColor__7CSwooshFRC8CPosTypeUi(self, from, vert);
    edge.colors[1] = SetEdgeColor__7CSwooshFRC8CPosTypeUi(self, to, vert);
    edge.from = start;
    edge.to = end;
    edge.firstOfRing = first;
    ++point.edgeCount;
}

struct ColorF {
    float blue, green, red, alpha;
    ColorF(float blue_, float green_, float red_, float alpha_) : blue(blue_), green(green_), red(red_), alpha(alpha_) {}
};
static inline void Between(float& result, const float* from, const float* to, const CPosType& point) {
    if (*from == *to)
        result = *from;
    else
        result = *from + point.fraction * (*to - *from);
}

// 0x800A8F70 (488 bytes): SetEdgeColor__7CSwooshFRC8CPosTypeUi
SwooshColor SetEdgeColor__7CSwooshFRC8CPosTypeUi(CSwoosh* self, const CPosType& point, unsigned int index) {
    UNREF__FRC8CPosType(point);
    ignore_arena_count__FRCUi(index);
    ColorF color(255.0f, 255.0f, 255.0f, 255.0f);
    const CSwooshDefinition* definition = self->definition;
    if (definition->useColor) {
        const float* endRed = definition->endRed + index;
        const float* startRed = definition->startRed + index;
        const float* endGreen = definition->endGreen + index;
        const float* startGreen = definition->startGreen + index;
        const float* endBlue = definition->endBlue + index;
        const float* startBlue = definition->startBlue + index;
        Between(color.blue, endBlue, startBlue, point);
        Between(color.green, endGreen, startGreen, point);
        Between(color.red, endRed, startRed, point);
    }
    if (self->definition->useVertAlpha) {
        const float* endAlpha = self->definition->endAlpha + index;
        const float* startAlpha = self->definition->startAlpha + index;
        Between(color.alpha, endAlpha, startAlpha, point);
    }
    if (self->fadeAll)
        color.alpha *= self->alpha;
    color.alpha *= point.alpha;
    return SwooshColor(color.blue, color.green, color.red, color.alpha);
}

// 0x800A9158 (724 bytes): TexturePick__7CSwooshFf. Returns -1 when the swoosh has no texture.
int TexturePick__7CSwooshFf(CSwoosh* self, float time) {
    int current = self->currentTexture;
    unsigned int count = self->definition->textureCount;
    if (count == 0 || count > MAX_TEXTURES__8CPartDef) {
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, "Swoosh [%s] has invalid texture count",
                              self->definition->name);
        return -1;
    }
    if (!self->started) {
        self->texture52 = -1;
        switch (self->definition->playType) {
        case 1:
        case 3:
        case 5:
        case 6:
        case 7:
            return x_irand__Fii(0, count - 1);
        case 0:
        case 2:
        case 4:
            return 0;
        }
        return 0;
    }
    unsigned int frame = time * self->definition->texFps + self->startTexture;
    int texture;
    switch (self->definition->playType) {
    case 0:
    case 1:
        texture = static_cast<unsigned int>(time * self->definition->texFps + self->startTexture) % count;
        break;
    case 2:
    case 3:
        texture = count - 1;
        if (texture > frame)
            texture = frame;
        break;
    case 4:
    case 5:
        // Forward and back.
        texture = count == 1 ? 0 : frame % (count * 2 - 2);
        if (texture >= count)
            texture = count * 2 - 1 - (texture + 1);
        break;
    case 6:
        if (frame != static_cast<unsigned int>(self->time176 * self->definition->texFps + self->startTexture)) {
            texture = x_irand__Fii(0, count - 1);
            break;
        }
        // Falls through.
    case 7:
        texture = self->currentTexture;
        break;
    default:
        texture = 0;
        break;
    }
    if (current != texture)
        self->texture52 = -1;
    return texture;
}

// 0x800A942C (884 bytes): CalcRibbon__7CSwooshFv. Turns a flat trail to the camera.
void CalcRibbon__7CSwooshFv(CSwoosh* self) {
    PointList::iterator it = self->points.begin();
    PointList::iterator next = self->points.begin();
    ++next;
    while (!(next == self->points.end())) {
        vector3 direction, side, toCamera;
        CPosType& point = *it;
        direction = (*next).direction;
        direction.Normalize();
        toCamera = self->system->GetCameraPos() - point.position;
        side = direction.Cross(toCamera);
        side.Normalize();
        float size = point.size;
        if (self->definition->useScale)
            size *= point.scale.x * point.scale.z;
        point.verts[0].Set(point.position.x - size * side.x, point.position.y - size * side.y,
                           point.position.z - size * side.z);
        point.verts[1].Set(point.position.x + size * side.x, point.position.y + size * side.y,
                           point.position.z + size * side.z);
        ++it;
        ++next;
    }
}
}

// The inline functions after this point belong to this file: normal globals in .text after the static initializer, not linkonce copies.
#pragma implementation
#pragma interface

// 0x800A981C (100 bytes)
inline CSwooshSystem::CSwooshSystem(unsigned int maxPoints_, CSwooshManager* manager_, CLoadParticle* loader_, float time) {
    InitShapes__7CSwooshFv();
    maxPoints = maxPoints_;
    manager = manager_;
    loader = loader_;
    time12 = time;
}

// 0x800A9880 (76 bytes)
inline CSwooshSystem::~CSwooshSystem() { KillAll__13CSwooshSystemFv(this); }

// 0x800A98CC (8 bytes)
inline void CSwooshSystem::Initialise(CRenderSwooshTable* table_) { table = table_; }

extern "C" {
// 0x800A98D4 (148 bytes): KillAll__13CSwooshSystemFv
inline void KillAll__13CSwooshSystemFv(CSwooshSystem* self) {
    while (!self->swooshes.empty()) {
        CSwoosh* swoosh = self->swooshes.front();
        self->swooshes.pop_front();
        delete swoosh;
    }
}

// 0x800A9968 (140 bytes): NewSwoosh__13CSwooshSystemFPCcP7vector3PfP7vector3fP6CActor
inline CSwoosh* NewSwoosh__13CSwooshSystemFPCcP7vector3PfP7vector3fP6CActor(CSwooshSystem* self, const char* name, vector3* position, float* angle, vector3* scale, float time,
                     CActor* actor) {
    CSwoosh* swoosh = new CSwoosh(self, name, position, angle, scale, time, actor);
    if (swoosh != 0)
        self->swooshes.push_back(swoosh);
    return swoosh;
}

// 0x800A99F4 (148 bytes)
inline void ObDied__13CSwooshSystemFP7CSwoosh(CSwooshSystem* self, CSwoosh* swoosh) {
    for (x_std::list<CSwoosh*>::iterator it = self->swooshes.begin(); it != self->swooshes.end(); ++it) {
        if (swoosh == *it) {
            swoosh->position = 0;
            return;
        }
    }
}

// 0x800A9A88 (272 bytes): RenderSwooshes__13CSwooshSystemFR7matrix4
inline void RenderSwooshes__13CSwooshSystemFR7matrix4(CSwooshSystem* self, const matrix4& camera) {
    self->camera = camera;
    self->table->Clear();
    for (x_std::list<CSwoosh*>::iterator it = self->swooshes.begin(); it != self->swooshes.end(); ++it) {
        CSwoosh* swoosh = *it;
        if (swoosh->started)
            Render__7CSwooshFv(swoosh);
    }
    RenderSwooshTable__FR18CRenderSwooshTable(self->table);
}

// 0x800A9B98 (340 bytes): RenderSegment__7CSwooshFiR8CPosTypeR8CPosTypefUi
inline void RenderSegment__7CSwooshFiR8CPosTypeR8CPosTypefUi(CSwoosh* self, int first, CPosType& from, CPosType& to, float distance, unsigned int index) {
    CRenderSwooshTable* table = self->system->table;
    CRenderSwooshPoint& point = table->points[table->count];
    point.swoosh = self;
    point.edgeCount = 0;
    if (self->definition->texType != 2)
        GetSegUV__7CSwooshFiRfRfffUi(self, first, from.u, to.u, distance, from.length, index);
    if (self->definition->shape == kShapeTube) {
        int count = self->definition->verts + 1;
        RenderEdge__7CSwooshFR18CRenderSwooshPointRC8CPosTypeRC8CPosTypeUii(self, point, from, to, 0, 1);
        for (int i = 1; i < count; ++i)
            RenderEdge__7CSwooshFR18CRenderSwooshPointRC8CPosTypeRC8CPosTypeUii(self, point, from, to, i, 0);
    } else {
        int half = self->definition->verts / 2;
        for (int i = 0; i < half; ++i) {
            RenderEdge__7CSwooshFR18CRenderSwooshPointRC8CPosTypeRC8CPosTypeUii(self, point, from, to, i, 1);
            RenderEdge__7CSwooshFR18CRenderSwooshPointRC8CPosTypeRC8CPosTypeUii(self, point, from, to, i + half, 0);
        }
    }
    ++self->system->table->count;
}

// 0x800A9CEC (452 bytes): GetSegUV__7CSwooshFiRfRfffUi
inline void GetSegUV__7CSwooshFiRfRfffUi(CSwoosh* self, int first, float& u0, float& u1, float distance, float length, unsigned int index) {
    switch (self->definition->type) {
    case 0:
        // Over the whole trail.
        if (first)
            u0 = 0.0f;
        u1 = 1.0f;
        if (self->totalLength > 0.0f) {
            if (first)
                u0 = distance / self->totalLength * self->definition->tiles;
            u1 = (distance + length) / self->totalLength * self->definition->tiles;
        }
        break;
    case 2:
        // The same part for each segment.
        if (first)
            u0 = index / ((self->points.size() - 1) * self->definition->tiles);
        u1 = (index + 1) / ((self->points.size() - 1) * self->definition->tiles);
        break;
    case 1:
        // Fixed width.
        if (first)
            u0 = (self->textureDistance + distance) / self->definition->texWidth;
        u1 = (self->textureDistance + distance + length) / self->definition->texWidth;
        break;
    }
}
}

// String of the inline functions that wait for a resource.
extern const char lbl_80266190[] = "Blocking on an async load for CRC=%x.\n";
// Constants that no function here reads: they belong to a function that the original linker removed (probably the separate copy of GetCurrentHotpoint).
extern const float lbl_802661B8[] = {0.0f, 1.0f};
