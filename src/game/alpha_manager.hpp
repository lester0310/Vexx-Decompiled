#ifndef GAME_ALPHA_MANAGER_HPP
#define GAME_ALPHA_MANAGER_HPP
// CAlphaManager: collects the transparent triangles of a scene, sorts them by their distance and draws them. The class for the console derives
// from it. Class and function names are from the PS2 build. Member names are descriptive. AlphaManager.cpp writes the method table.
#pragma interface
#include "game/actor_math.hpp"

struct vector2 {
    float x, y;
};

// A transparent triangle
struct AlphaTri {
    int unknown0;
    vector3 m_points[3];       // 4
    unsigned int m_colors[3];  // 40: r, g, b and a in a byte each
    vector2 m_texture[3];      // 52
    vector2 unknown76[3];
    vector3 m_normals[3];      // 100
    vector3 m_center;          // 136
    int unknown148;
    int m_matrix;              // 152
};

// INFERRED: the original matrix4 has this constructor. The name of the pragma keeps the compiler from writing a separate copy.
#pragma interface "alpha_manager_inlines"
struct CAlphaMatrix : public matrix4 {
    CAlphaMatrix() {}
};
#pragma interface

class CAlphaManager {
public:
    struct Entry {             // INFERRED: the name
        AlphaTri* m_triangle;
        int m_matrix;          // 4
        int m_material;        // 8
        float m_time;          // 12: INFERRED, from the game's time that a caller gives
    };
    // What the sort works on
    struct SortTri {
        int m_depth;
        int m_entry;           // 4
    };

    CAlphaManager();
    void Push();
    void Pop();
    void SetBlinkingStatus(int status);
    void AddAlphaTris(AlphaTri* triangles, int matrix, int count, int material, float time);
    void Render(const matrix4& view);
    int RegisterMatrixForUse(const matrix4* matrix);
    void PreProcess(const matrix4& view);
    void RadixSortTriangles(SortTri* triangles, int count);

    int m_count;               // 0
    int m_matrixCount;         // 4
    int m_blinking;            // 8
    int m_highest;             // 12: the most triangles so far
    Entry m_entries[2048];     // 16
    CAlphaMatrix m_matrices[256];   // 32784
    SortTri* m_order;          // 49168
    SortTri** m_sorted;        // 49172: from the back to the front
    SortTri** m_buckets;       // 49176: 8 lists of 2048
    int m_depth;               // 49180: of the calls of Push
    int m_level;               // 49184
    int m_firstEntry[2];       // 49188: of each level
    int m_firstMatrix[2];      // 49196
    // 49204: the virtual functions, in the order of the method table (0x802AF370)

    virtual void SystemDraw(const matrix4& view);  // 1
    virtual ~CAlphaManager();                      // 2
};

extern "C" CAlphaManager* g_pAlphaManager;

#endif
