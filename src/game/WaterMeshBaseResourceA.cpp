// Vexx (GJXP51) - WaterMeshBaseResourceA
// Range: 0x8020D48C - 0x8020D7F0.
#include "game/mesh_base_types.hpp"
extern const char lbl_8028A090[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028A0BC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028A0D8[40] = "Filename not saved in release builds.";

// These three are also read by the water mesh resource at 0x801FB0C8.
extern const float lbl_8028A100 = 1.0f;
extern const float lbl_8028A104 = 0.5f;
// Height of the water at each phase: a cosine.
extern const float s_SineTable__22CWaterMeshBaseResource[256] = {
    1.0f, 0.999699f, 0.998795f, 0.99729f, 0.995185f, 0.99248f, 0.989177f, 0.985278f,
    0.980785f, 0.975702f, 0.970031f, 0.963776f, 0.95694f, 0.949528f, 0.941544f, 0.932993f,
    0.92388f, 0.91421f, 0.903989f, 0.893224f, 0.881921f, 0.870087f, 0.857729f, 0.844854f,
    0.83147f, 0.817585f, 0.803207f, 0.788346f, 0.77301f, 0.757209f, 0.740951f, 0.724247f,
    0.707107f, 0.68954f, 0.671559f, 0.653173f, 0.634393f, 0.615231f, 0.595699f, 0.575808f,
    0.55557f, 0.534997f, 0.514103f, 0.492898f, 0.471397f, 0.449611f, 0.427555f, 0.405241f,
    0.382684f, 0.359895f, 0.33689f, 0.313682f, 0.290285f, 0.266713f, 0.242981f, 0.219102f,
    0.195091f, 0.170962f, 0.146731f, 0.122411f, 0.0980178f, 0.0735653f, 0.0490685f, 0.0245421f,
    0.0f, -0.0245403f, -0.0490667f, -0.0735635f, -0.098016f, -0.12241f, -0.146729f, -0.170961f,
    -0.195089f, -0.2191f, -0.242979f, -0.266711f, -0.290283f, -0.31368f, -0.336888f, -0.359894f,
    -0.382682f, -0.40524f, -0.427554f, -0.44961f, -0.471395f, -0.492897f, -0.514102f, -0.534997f,
    -0.555569f, -0.575807f, -0.595698f, -0.615231f, -0.634392f, -0.653172f, -0.671558f, -0.68954f,
    -0.707106f, -0.724247f, -0.740951f, -0.757209f, -0.77301f, -0.788346f, -0.803207f, -0.817585f,
    -0.83147f, -0.844854f, -0.857729f, -0.870087f, -0.881921f, -0.893224f, -0.903989f, -0.91421f,
    -0.92388f, -0.932993f, -0.941544f, -0.949528f, -0.956941f, -0.963776f, -0.970031f, -0.975702f,
    -0.980785f, -0.985278f, -0.989177f, -0.99248f, -0.995185f, -0.997291f, -0.998796f, -0.999699f,
    -1.0f, -0.999699f, -0.998795f, -0.99729f, -0.995185f, -0.992479f, -0.989176f, -0.985277f,
    -0.980785f, -0.975702f, -0.970031f, -0.963775f, -0.95694f, -0.949527f, -0.941543f, -0.932992f,
    -0.923879f, -0.914209f, -0.903988f, -0.893223f, -0.88192f, -0.870086f, -0.857727f, -0.844852f,
    -0.831468f, -0.817583f, -0.803206f, -0.788344f, -0.773008f, -0.757207f, -0.740949f, -0.724245f,
    -0.707104f, -0.689538f, -0.671556f, -0.65317f, -0.63439f, -0.615229f, -0.595696f, -0.575805f,
    -0.555567f, -0.534994f, -0.514099f, -0.492894f, -0.471393f, -0.449607f, -0.427551f, -0.405237f,
    -0.382679f, -0.359891f, -0.336885f, -0.313677f, -0.29028f, -0.266708f, -0.242975f, -0.219096f,
    -0.195085f, -0.170957f, -0.146725f, -0.122405f, -0.0980117f, -0.0735591f, -0.0490621f, -0.0245356f,
    0.0f, 0.024547f, 0.0490735f, 0.0735705f, 0.0980231f, 0.122417f, 0.146737f, 0.170968f,
    0.195096f, 0.219107f, 0.242986f, 0.266719f, 0.290291f, 0.313688f, 0.336896f, 0.359901f,
    0.38269f, 0.405248f, 0.427561f, 0.449618f, 0.471403f, 0.492904f, 0.514109f, 0.535004f,
    0.555576f, 0.575814f, 0.595705f, 0.615238f, 0.634399f, 0.653179f, 0.671565f, 0.689546f,
    0.707112f, 0.724253f, 0.740957f, 0.757214f, 0.773016f, 0.788352f, 0.803213f, 0.81759f,
    0.831474f, 0.844858f, 0.857733f, 0.870091f, 0.881925f, 0.893228f, 0.903993f, 0.914213f,
    0.923883f, 0.932996f, 0.941547f, 0.949531f, 0.956943f, 0.963779f, 0.970034f, 0.975704f,
    0.980787f, 0.985279f, 0.989178f, 0.992481f, 0.995186f, 0.997291f, 0.998796f, 0.999699f};

extern "C" {
const unsigned char& fn_8025662C(const unsigned char&, const unsigned char&);
void* x_memcpy_pointer(void*, const void*, int);
float x_1oversqrt__Ff(float);

// 0x8020D48C: UpdateWaterPosition. The grid is 17 by 17; its last row and column repeat the first ones.
void UpdateWaterPosition__22CWaterMeshBaseResourceFf(CWaterMeshBaseResource* self, float time) {
    unsigned char step = fn_8025662C(1, static_cast<unsigned char>(time * self->speed * 256.0f));
    WaterVertex grid[17 * 17];
    int row, column;
    unsigned char* phase = self->phases;
    for (int i = 0; i < 256; ++i)
        *phase++ += step;

    // Every second point has its own phase.
    WaterVertex* vertex = grid;
    phase = self->phases;
    for (row = 0; row < 16; row += 2) {
        for (column = 0; column < 16; column += 2) {
            vertex[column].height = s_SineTable__22CWaterMeshBaseResource[*phase];
            phase += 2;
        }
        vertex[16].height = vertex[0].height;
        phase += 16;
        vertex += 34;
    }
    for (column = 0; column < 17; column += 2)
        vertex[column].height = grid[column].height;

    // The points between two of them on a row or a column.
    vertex = grid;
    for (row = 0; row < 16; ++row) {
        for (column = 1; column < 16; column += 2) {
            vertex[1].height = (vertex[0].height + vertex[2].height) * 0.5f;
            vertex += 2;
        }
        ++vertex;
        ++row;
        const WaterVertex* first = vertex;
        for (column = 0; column < 16; column += 2) {
            vertex[0].height = (vertex[-17].height + vertex[17].height) * 0.5f;
            vertex += 2;
        }
        vertex->height = first->height;
        ++vertex;
    }
    for (column = 1; column < 17; column += 2)
        vertex[column].height = grid[column].height;

    // The points between four of them.
    vertex = grid + 17;
    for (row = 1; row < 16; row += 2) {
        for (column = 1; column < 16; column += 2)
            vertex[column].height = (vertex[column - 18].height + vertex[column - 16].height + vertex[column + 16].height + vertex[column + 18].height) * 0.25f;
        vertex += 34;
    }

    WaterVertex* line = grid;
    int previousRow = 16 * 17;
    int nextRow;
    for (row = 0; row < 16 * 17; previousRow = row, row = nextRow) {
        nextRow = row + 17;
        int previousColumn = 16;
        int nextColumn;
        for (column = 0; column < 16; previousColumn = column, column = nextColumn) {
            nextColumn = column + 1;
            float x = grid[column + nextRow].height - grid[column + previousRow].height;
            float z = grid[nextColumn + row].height - grid[previousColumn + row].height;
            float scale = x_1oversqrt__Ff(x * x + z * z + 1.0f);
            line[column].normal.x = scale * x;
            line[column].normal.y = scale;
            line[column].normal.z = scale * z;
        }
        line[column] = line[0];
        line += 17;
    }
    x_memcpy_pointer(line, grid, 17 * sizeof(WaterVertex));
    self->SetVertices(grid);
}
}
