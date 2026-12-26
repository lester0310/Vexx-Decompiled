#ifndef GAME_AMBIENT_VOLUME_MANAGER_HPP
#define GAME_AMBIENT_VOLUME_MANAGER_HPP
// CAmbientVolumeManager: the light that surrounds the actors of a level, from a grid of values. AmbientVolumeManager.cpp writes the class table.
// scene_materials_types.hpp includes this after the vectors and CVolumeNode. INFERRED: the names of the parameters and of most members.
#pragma interface

class CLevel;
struct AmbientVolumeInfo;
enum mesh_type { mesh_type0 };

class CAmbientVolumeManager;
typedef int (*IndexFunction)(CAmbientVolumeManager* self, int* data, int x, int y, int z);

class CAmbientVolumeManager {
public:
    int isEnabled;
    float unknown4;
    vector3 ambient;                        // 8
    vector3 direction;                      // 20
    int lightCount;                         // 32
    vector3 scale;                          // 36
    int id;                                 // 48
    int* volume;                            // 52
    vector3 lower;                          // 56
    vector3 upper;                          // 68
    float cellX, cellY, cellZ;              // 80
    int width;                              // 92
    int height;                             // 96
    int depth;                              // 100
    unsigned long long updateTime;          // 104
    vector4 lowerColor;                     // 112
    vector4 upperColor;                     // 128
    vector3 position;                       // 144
    int unknown156;
    CVolumeNode* root;                      // 160
    IndexFunction index;                    // 164
    // 168: table of virtual functions

    CAmbientVolumeManager();
    virtual ~CAmbientVolumeManager();                        // 1
    virtual void SetAmbientVolume();                 // 2
    virtual void SetAmbientVolume(const uint* volume, const vector4* colors);  // 3
    virtual void SetAmbientLight(mesh_type type, const vector3* color);        // 4
    virtual void UpdateAmbientVolume(AmbientVolumeInfo* info, const vector3* position, const vector3* direction, float time);  // 5
    virtual int InitVolume();                        // 6
    virtual void DefaultVolume();                    // 7
    void DefaultVolume(int id);
};

#endif
