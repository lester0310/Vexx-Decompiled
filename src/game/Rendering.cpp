// Vexx (GJXP51) - debug_line_segments
// INFERRED: the file name, from the class.
// Address: 0x80124704 - 0x80125B3C, 8 functions.

// Vexx (GJXP51) - Span 9: fog_debug_fonts_spatial_trees_suite
// Address: 0x801236B8 - 0x8013890C (size 0x15254, 86,612 bytes)
// Functions: 350 functions

namespace Rendering {
class CBufferedLineSegmentVertexes {
public:
    void Render();
};
}

extern "C" {
extern void __builtin_delete(void*);
 extern int RenderLines__9RenderingFiPC7vector3PC5colori(int, void*, void*, int);
}

struct LineVec {
    float x, y, z;
    LineVec() {}
    void Set(float a, float b, float c) {
        x = a;
        y = b;
        z = c;
    }
};

struct LineColor {
    int value;
    LineColor() {}
    LineColor(int v) : value(v) {}
};

// Inline view of Rendering::CBufferedLineSegmentVertexes: up to 50 vertices,
// flushed through RenderLines__9RenderingFiPC7vector3PC5colori when full and when the buffer is destroyed.
struct LineBuffer {
    int count;
    LineVec verts[50];
    LineColor colors[50];
    int mode;

    LineBuffer() {
        count = 0;
        mode = 1;
    }
    ~LineBuffer() { ((Rendering::CBufferedLineSegmentVertexes*)this)->Render(); }

    void Flush() {
        if (count > 0) {
            RenderLines__9RenderingFiPC7vector3PC5colori(count, verts, colors, mode);
            count = 0;
        }
    }

    void Add(float x, float y, float z, int color) {
        if (count > 49) {
            Flush();
        }
        verts[count].Set(x, y, z);
        colors[count] = LineColor(color);
        count++;
    }
};

extern "C" {
extern float x_sin__Ff(float);
extern float x_cos__Ff(float);
extern float x_sqrt__Ff(float);

// 0x80124704 (1904 bytes): RenderSphereWireFrame__9RenderingFRC7vector3f5colorf — draw a wire sphere as three axis circles.
void RenderSphereWireFrame__9RenderingFRC7vector3f5colorf(const float* center, const int* color, float radius, float segments) {
    float step = 6.2831855f / segments;
    int c = *color;
    LineBuffer lines;
    float count = segments * 2.0f;
    {
        float x, y, z;
        float angle = 0.0f;
        x = center[0];
        y = center[1] + radius;
        z = center[2];
        lines.Add(x, y, z, c);
        angle += step;
        for (int i = 1; (float)i < (segments - 1) * 2.0f; i += 2) {
            x = radius * x_sin__Ff(angle) + center[0];
            y = radius * x_cos__Ff(angle) + center[1];
            z = center[2];
            lines.Add(x, y, z, c);
            lines.Add(x, y, z, c);
            angle += step;
        }
        x = center[0];
        y = center[1] + radius;
        z = center[2];
        lines.Add(x, y, z, c);
    }
    {
        float x, y, z;
        float angle = 0.0f;
        x = center[0];
        y = center[1];
        z = center[2] + radius;
        lines.Add(x, y, z, c);
        angle += step;
        for (int i = 1; (float)i < count; i += 2) {
            x = center[0];
            y = radius * x_sin__Ff(angle) + center[1];
            z = radius * x_cos__Ff(angle) + center[2];
            lines.Add(x, y, z, c);
            lines.Add(x, y, z, c);
            angle += step;
        }
        x = center[0];
        y = center[1];
        z = center[2] + radius;
        lines.Add(x, y, z, c);
    }
    {
        float x, y, z;
        float angle = 0.0f;
        x = center[0];
        y = center[1];
        z = center[2] + radius;
        lines.Add(x, y, z, c);
        angle += step;
        for (int i = 1; (float)i < count; i += 2) {
            x = radius * x_sin__Ff(angle) + center[0];
            y = center[1];
            z = radius * x_cos__Ff(angle) + center[2];
            lines.Add(x, y, z, c);
            lines.Add(x, y, z, c);
            angle += step;
        }
        x = center[0];
        y = center[1];
        z = center[2] + radius;
        lines.Add(x, y, z, c);
    }
    lines.Flush();
}
}

struct RingPoint {
    float x, y, z;
    RingPoint() {}
    void Set(float px, float py, float pz) {
        x = px;
        y = py;
        z = pz;
    }
};

static inline float RingMax(float a, float b) { return a >= b ? a : b; }

extern "C" {
// 0x80124E74 (1828 bytes): RenderEllipsoidWireFrame__9RenderingFRC7vector3RC7vector35colorf — draw a wire ellipsoid as three axis rings.
void RenderEllipsoidWireFrame__9RenderingFRC7vector3RC7vector35colorf(const float* center, const float* size, const int* color, float segments) {
    float step = 6.2831855f / segments;
    int c = *color;
    LineBuffer lines;
    RingPoint first;
    float angle = 0.0f;
    float rx = size[0];
    float ry = size[1];
    float rz = size[2];
    first.Set(0.0f, 0.0f, 0.0f);
    for (int i = 0; (float)i < segments; i++) {
        float x = rx * x_cos__Ff(angle);
        float y = ry * x_sqrt__Ff(RingMax(1.0f - (x / rx) * (x / rx), 0.0f));
        float z = 0.0f;
        if (angle >= 3.1415927f) y = -y;
        x += center[0];
        y += center[1];
        z += center[2];
        lines.Add(x, y, z, c);
        if (i == 0) {
            first.x = x;
            first.y = y;
            first.z = z;
        } else {
            lines.Add(x, y, z, c);
        }
        angle += step;
    }
    lines.Add(first.x, first.y, first.z, c);
    angle = 0.0f;
    first.Set(0.0f, 0.0f, 0.0f);
    for (int i = 0; (float)i < segments; i++) {
        float x = 0.0f;
        float y = ry * x_cos__Ff(angle);
        float z = rz * x_sqrt__Ff(RingMax(0.0f, 1.0f - (y / ry) * (y / ry)));
        if (angle >= 3.1415927f) z = -z;
        x += center[0];
        y += center[1];
        z += center[2];
        lines.Add(x, y, z, c);
        if (i == 0) {
            first.x = x;
            first.y = y;
            first.z = z;
        } else {
            lines.Add(x, y, z, c);
        }
        angle += step;
    }
    lines.Add(first.x, first.y, first.z, c);
    angle = 0.0f;
    first.Set(0.0f, 0.0f, 0.0f);
    for (int i = 0; (float)i < segments; i++) {
        float x = rx * x_cos__Ff(angle);
        float y = 0.0f;
        float z = rz * x_sqrt__Ff(RingMax(0.0f, 1.0f - (x / rx) * (x / rx)));
        if (angle >= 3.1415927f) z = -z;
        x += center[0];
        y += center[1];
        z += center[2];
        lines.Add(x, y, z, c);
        if (i == 0) {
            first.x = x;
            first.y = y;
            first.z = z;
        } else {
            lines.Add(x, y, z, c);
        }
        angle += step;
    }
    lines.Add(first.x, first.y, first.z, c);
    lines.Flush();
}

// 0x80125598 (964 bytes): RenderCylinderWireFrame__9RenderingFRC7vector3RC7vector35colorf
void RenderCylinderWireFrame__9RenderingFRC7vector3RC7vector35colorf(const float* center, const float* size, const int* color, float segments) {
    float step = 6.2831855f / segments;
    int c = *color;
    LineBuffer lines;
    float angle = step;
    float halfY = size[1] * 0.5f;
    float halfX = size[0] * 0.5f;
    float halfZ = size[2] * 0.5f;
    float prevX = halfX;
    float prevZ = 0.0f;
    float bottom = -halfY;
    for (int i = 0; (float)i < segments; i++) {
        float s = x_sin__Ff(angle);
        float r = halfX * halfZ / x_sqrt__Ff((halfX * halfX - halfZ * halfZ) * s * s + halfZ * halfZ);
        float x = r * x_cos__Ff(angle) + center[0];
        float z = r * s + center[2];
        lines.Add(prevX, halfY, prevZ, c);
        lines.Add(x, halfY, z, c);
        lines.Add(x, halfY, z, c);
        lines.Add(x, bottom, z, c);
        lines.Add(x, bottom, z, c);
        lines.Add(prevX, bottom, prevZ, c);
        prevX = x;
        prevZ = z;
        angle += step;
    }
}

// 0x8012595C (52 bytes): __ct__Q29Rendering28CBufferedLineSegmentVertexesFv — two empty 50-iteration counter loops
// (li 50; mtctr; bdnz), then self[0] = 0 and self[804] = 1; returns self
// (mr r3,r11 between the stores).
void* __ct__Q29Rendering28CBufferedLineSegmentVertexesFv(void* self) {
    int i;
    for (i = 0; i < 50; i++) {
    }
    for (i = 0; i < 50; i++) {
    }
    int* p = (int*)self;
    p[0] = 0;
    p[201] = 1;
    return self;
}

// 0x80125990 (64 bytes): __dt__Q29Rendering28CBufferedLineSegmentVertexesFv — call Render(self), then delete self if
// the low bit of flags is set (retail: bl Render; andi. r30,1; beq; bl
// __builtin_delete). ProDG keeps self and flags in callee-saved r31/r30 across
// the call (stmw r30/lmw r30), matching retail without register pins.
void __dt__Q29Rendering28CBufferedLineSegmentVertexesFv(void* self, unsigned int flags) {
    ((Rendering::CBufferedLineSegmentVertexes*)self)->Render();
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}

// 0x801259D0 (76 bytes): Rendering::CBufferedLineSegmentVertexes::Render —
// if the vertex count at self[0] is > 0, emit the batch through RenderLines__9RenderingFiPC7vector3PC5colori
// (count, self+4, self+604, self[804]) and reset the count to zero. The
// loaded count doubles as the compare value and the call's first argument.
void Rendering::CBufferedLineSegmentVertexes::Render() {
    reinterpret_cast<LineBuffer*>(this)->Flush();
}

extern "C" {
// 0x80125A1C (176 bytes): Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color — CBufferedLineSegmentVertexes::Add:
// flush batch if count > 49, append (x, y, z) and *color, increment count.
void Add__Q29Rendering28CBufferedLineSegmentVertexesFfff5color(LineBuffer* self, float x, float y, float z, const int* color) { self->Add(x, y, z, *color); }
 extern unsigned int DRAW_SetMode__FUi(unsigned int);
 extern int DRAW_Lines__FiPC7vector3PC5color(int, void*, void*);
}

// 0x80125ACC (112 bytes): RenderLines__9RenderingFiPC7vector3PC5colori — guard on count and second arg;
// flag word differs by fourth arg, then forward the three args.
int RenderLines__9RenderingFiPC7vector3PC5colori(int a, void* b, void* c, int d) {
    if (a != 0 && b != 0) {
        if (d != 0) {
            DRAW_SetMode__FUi(0x05535535U);
        } else {
            DRAW_SetMode__FUi(0x05555533U);
        }
        return DRAW_Lines__FiPC7vector3PC5color(a, b, c);
    }
}

// No code of the game reads these
extern "C" {
extern const double lbl_8026EA28 = 4503601774854144.0;  // of the conversion from int to float
extern const float lbl_8026EA30 = 6.2831855f;
extern const float lbl_8026EA34 = 0.0f;
extern const float lbl_8026EA38 = 0.0f;
extern const float lbl_8026EA3C = 0.2617994f;
extern const float lbl_8026EA40 = 1.0f;
extern const char lbl_8026EA44[] = "?s33C0";
extern const unsigned int lbl_8026EA4C = 0x80000000;
extern const float lbl_8026EA50 = 0.0f;
extern const float lbl_8026EA54 = 0.5235988f;
extern const float lbl_8026EA58 = 2.0f;
extern const float lbl_8026EA5C = 1.0f;
extern const float lbl_8026EA60 = 0.95f;
extern const float lbl_8026EA64 = 0.0000001f;
extern const char lbl_8026EA68[] = "It$";
extern const float lbl_8026EA6C = 0.0f;
}
