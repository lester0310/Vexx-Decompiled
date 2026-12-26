// Vexx (GJXP51) - TransformBox: the box around a box that is turned and moved
// Range: 0x802088D4 - 0x80208A08 (1 function). Owns .rodata 0x80289B94-0x80289C34. INFERRED: the file name, from its only function, and the borders, see BlockPool.cpp.
#include "game/blend_backdrop_hud_types.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build. Retail keeps one copy for each source file.
extern const char lbl_80289B94[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80289BC0[] = "OS HALTED in DebugHalt()\n";

// Constants that no function here reads: they belong to functions that the original linker removed. What those did is not known
extern const float lbl_80289BDC[] = {0.0f, 1.0f, 3.0f, 0.0f, 1.0f, 0.16666667f, 3.0f, 2.0f, 4.0f, 6.0f, 0.5f,
                                     0.0f, 0.0f, 1.5f, 0.0f, 1.0f, 0.5f, 3.1415927f, 180.0f, 0.0f, -1.0f, -2.0f};

// 0x802088D4: box around a transformed box
// Name INFERRED (not recovered): describes what the code does.
void TransformBox__FRC7matrix4R7vector3R7vector3(const matrix4& matrix, vector3& low, vector3& high) {
    vector3 oldLow, oldHigh;
    oldLow = low;
    oldHigh = high;
    low = matrix.GetTranslation();
    high = matrix.GetTranslation();
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            float a = matrix.m[j][i] * (&oldLow.x)[j];
            float b = matrix.m[j][i] * (&oldHigh.x)[j];
            if (a < b) {
                low[i] += a;
                high[i] += b;
            } else {
                low[i] += b;
                high[i] += a;
            }
        }
    }
}
}
