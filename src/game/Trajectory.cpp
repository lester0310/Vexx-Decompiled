// Vexx (GJXP51) - the launch speed of a thrown object
// INFERRED: the file name, from the class.
// Range: 0x800BA00C - 0x800BA1C4 (440 bytes, 2 functions). Owns .rodata 0x80267524-0x80267598, so the constants must stay literals.
// A source file of its own in the original: its constants begin with the strings of x_debug.hpp. The name Trajectory.cpp is INFERRED.
struct vector3 { float x, y, z; };
extern "C" float x_sqrt__Ff(float);

inline float Absolute(float value) { return value < 0.0f ? (float)-value : value; }

extern "C" {
// Strings of the inline functions in x_debug.hpp. The code that used them is gone, but retail keeps one copy for each source file.
extern const char lbl_80267524[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80267550[] = "OS HALTED in DebugHalt()\n";

// 0x800BA00C (340 bytes): FindLaunchForPath__10TrajectoryFR7vector3RC7vector3fff
// The slope at the start of the curve through a point at a part of the distance and the end point
inline float StartSlope(float distance, float part, float end, float height) {
    float curve = (part * end - height * distance) / (distance - part) / part / distance;
    return (height - curve * part * part) / part;
}

// Trajectory::FindLaunchForPath: the speed that reaches an offset, with a given height at a fraction of the way
int FindLaunchForPath__10TrajectoryFR7vector3RC7vector3fff(vector3* out, const vector3* offset, float fraction, float height, float gravity) {
    const float tolerance = 0.001f;
    float distance = x_sqrt__Ff(offset->x * offset->x + offset->z * offset->z);
    float part = distance * fraction;
    float end = offset->y;
    float slope, drop;
    if (Absolute(part) < tolerance || Absolute(distance) < tolerance || Absolute(distance - part) < tolerance ||
        (drop = (slope = StartSlope(distance, part, end, height)) * distance - end) <= tolerance)
        return 0;
    float speed = distance * x_sqrt__Ff(gravity * 0.5f / drop);
    out->y = slope * speed;
    out->x = speed * offset->x / distance;
    out->z = speed * offset->z / distance;
    return 1;
}

// Constants that no function here reads: they belong to functions that the original linker removed.
extern const float lbl_80267578[] = {0.0f, 0.5f, 0.0f, 0.5f, 0.0f};

// 0x800BA160 (100 bytes): FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff
// Scales a vector by 1/s. A non-positive s zeroes the result.
void FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(vector3* out, const vector3* v, float s, float t) {
    if (s <= 0.0001f) {
        float zero = 0.0f;
        out->z = zero;
        out->y = zero;
        out->x = zero;
    } else {
        out->x = v->x / s;
        out->z = v->z / s;
        out->y = t * s * 0.5f + v->y / s;
    }
}
}
