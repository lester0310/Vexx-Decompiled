#ifndef GAME_TERRAIN_AVOIDANCE_CONE_HPP
#define GAME_TERRAIN_AVOIDANCE_CONE_HPP

// Rays from a camera to a ring of points around what it looks at. Class and function names are from the PS2 build; member names are descriptive.
// The file that includes this needs a complete vector3 first. The files have their own forms of that class.
class CLevel;

class CTerrainAvoidanceCone {
public:
    CTerrainAvoidanceCone();
    void SetParameters(float radius, int isUnshifted, int count, int isAgainstTerrain);
    void SetBaseRadius(float radius);
    void SetApexRadius(float radius);
    int GetAverageBasePoint(vector3& point);
    void SetDebug(int isShown) { debug = isShown; }
    void SetAxis(vector3 newApex, vector3 newBase) {
        apex = newApex;
        base = newBase;
    }

    const CLevel* level;
    vector3 apex;                           // 4
    vector3 base;                           // 16
    float baseRadius;                       // 28
    float apexRadius;                       // 32
    int againstTerrain;                     // 36
    int unshifted;                          // 40
    int count;                              // 44
    vector3 points[32];                     // 48
    int debug;                              // 432
    int mask;                               // 436
};

#endif
