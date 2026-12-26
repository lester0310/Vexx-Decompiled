// Alpha manager, 0x800F3958 - 0x800F413C.
// INFERRED: the file name, from the class.

#pragma implementation "alpha_manager.hpp"
#include "game/alpha_manager.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026A690[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026A6BC[] = "OS HALTED in DebugHalt()\n";
}
extern "C" {
void SMEM_StackPushMarker__Fv();
void* SMEM_StackAlloc__Fi(int size);
void SMEM_StackPopToMarker__Fv();
}
void DRAW_SetL2W(const matrix4* first, const matrix4* second);
void DRAW_Triangles(int count, const vector3* points, const struct color* colors, const vector2* texture, const vector3* normals);
int x_printf(const char* format, ...);

extern const char lbl_8026A6D8[] = "WARNING: TOO MANY ALPHA TRIANGLES IN THIS SCENE. SOME WILL BE DROPPED\n";

// 0x800F3958
CAlphaManager::CAlphaManager() : m_count(0), m_matrixCount(0), m_blinking(0), m_highest(0) {
    m_order = new SortTri[2048];
    m_sorted = new SortTri*[2048];
    m_buckets = new SortTri*[8 * 2048];
    m_depth = 0;
    m_level = 0;
    m_firstEntry[m_level] = m_count;
    m_firstMatrix[m_level] = m_matrixCount;
}
// The alpha manager of the game. INFERRED: `level_tail` passes it to `Push`, and it stands between the data of the neighbour units.
CAlphaManager* g_pAlphaManager;

// 0x800F3A08
void CAlphaManager::RadixSortTriangles(SortTri* triangles, int count) {
    int counts[8];
    int i, next, shift = 0;
    for (i = 0; i < count; ++i) m_sorted[i] = triangles++;
    int digit;
    for (int pass = 0; pass <= 7; ++pass) {
        for (digit = 0; digit < 8; ++digit) counts[digit] = 0;
        for (i = 0; i < count; ++i) {
            SortTri* triangle = m_sorted[i];
            digit = (triangle->m_depth >> shift) & 7;
            m_buckets[digit * 2048 + counts[digit]] = triangle;
            ++counts[digit];
        }
        next = 0;
        for (digit = 7; digit >= 0; --digit)
            for (i = 0; i < counts[digit]; ++i) m_sorted[next++] = m_buckets[digit * 2048 + i];
        shift += 3;
    }
}

static inline void Multiply(matrix4& out, const matrix4& a, const matrix4& b) {
    for (int i = 0; i < 4; ++i) {
        out.M[i][0] = b.M[0][0] * a.M[i][0] + b.M[1][0] * a.M[i][1] + b.M[2][0] * a.M[i][2] + b.M[3][0] * a.M[i][3];
        out.M[i][1] = b.M[0][1] * a.M[i][0] + b.M[1][1] * a.M[i][1] + b.M[2][1] * a.M[i][2] + b.M[3][1] * a.M[i][3];
        out.M[i][2] = b.M[0][2] * a.M[i][0] + b.M[1][2] * a.M[i][1] + b.M[2][2] * a.M[i][2] + b.M[3][2] * a.M[i][3];
        out.M[i][3] = b.M[0][3] * a.M[i][0] + b.M[1][3] * a.M[i][1] + b.M[2][3] * a.M[i][2] + b.M[3][3] * a.M[i][3];
    }
}

// 0x800F3B58
void CAlphaManager::PreProcess(const matrix4& view) {
    SMEM_StackPushMarker__Fv();
    matrix4* matrices = static_cast<matrix4*>(SMEM_StackAlloc__Fi(m_matrixCount * sizeof(matrix4)));
    for (int i = m_firstMatrix[m_level]; i < m_matrixCount; ++i) Multiply(matrices[i], m_matrices[i], view);
    for (int i = m_firstEntry[m_level]; i < m_count; ++i) {
        m_order[i - m_firstEntry[m_level]].m_entry = i;
        const vector3& center = m_entries[i].m_triangle->m_center;
        const matrix4& matrix = matrices[m_entries[i].m_matrix];
        m_order[i - m_firstEntry[m_level]].m_depth =
            (int)((matrix.M[0][2] * center.x + matrix.M[1][2] * center.y + matrix.M[2][2] * center.z + matrix.M[3][2]) * 10000.0f + 1.0e7f);
    }
    SMEM_StackPopToMarker__Fv();
    RadixSortTriangles(m_order, m_count - m_firstEntry[m_level]);
}

// 0x800F3DD0
void CAlphaManager::Push() {
    if (++m_depth <= 1) {
        m_level = m_depth;
        m_firstEntry[m_level] = m_count;
        m_firstMatrix[m_level] = m_matrixCount;
    }
}

// 0x800F3E14
void CAlphaManager::Pop() {
    if (m_depth > 0) {
        --m_depth;
        if (m_depth <= 1) m_level = m_depth;
    }
}

// 0x800F3E3C
CAlphaManager::~CAlphaManager() {
    delete[] m_buckets;
    delete[] m_order;
    delete[] m_sorted;
}

// 0x800F3EB8
void CAlphaManager::SetBlinkingStatus(int status) { m_blinking = status; }

// 0x800F3EC0
void CAlphaManager::AddAlphaTris(AlphaTri* triangles, int matrix, int count, int material, float time) {
    if (count + m_count < 2048) {
        for (int i = 0; i < count; ++i) {
            Entry& entry = m_entries[m_count];
            entry.m_triangle = triangles++;
            entry.m_matrix = matrix;
            entry.m_material = material;
            entry.m_time = time;
            ++m_count;
        }
    } else x_printf(lbl_8026A6D8);
}

// 0x800F3F40
void CAlphaManager::Render(const matrix4& view) {
    if (m_count > m_highest) m_highest = m_count;
    PreProcess(view);
    SystemDraw(view);
    m_count = m_firstEntry[m_level];
    m_matrixCount = m_firstMatrix[m_level];
}

// 0x800F3FD4
int CAlphaManager::RegisterMatrixForUse(const matrix4* matrix) {
    int index = m_matrixCount;
    if (index > 255) return 0;
    static_cast<matrix4&>(m_matrices[index]) = *matrix;
    ++m_matrixCount;
    return index;
}

// 0x800F4070
void CAlphaManager::SystemDraw(const matrix4& view) {
    int matrix = -1;
    for (int i = m_firstEntry[m_level]; i < m_count; ++i) {
        AlphaTri* triangle = m_entries[m_order[i].m_entry].m_triangle;
        if (matrix != triangle->m_matrix) {
            matrix = triangle->m_matrix;
            DRAW_SetL2W(&m_matrices[matrix], 0);
        }
        DRAW_Triangles(3, triangle->m_points, reinterpret_cast<const color*>(triangle->m_colors), triangle->m_texture, triangle->m_normals);
    }
    DRAW_SetL2W(0, 0);
}
