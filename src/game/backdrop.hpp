#ifndef GAME_BACKDROP_HPP
#define GAME_BACKDROP_HPP

// CBackdrop: an actor that stays around the camera, such as the sky. Class names are from the PS2 build.
struct CLevel;
struct CBackdrop {
    char unknown0[88];
    CLevel* m_level;      // 88
    char unknown92[516];
    const void* m_table;  // 608: the method table
    int unknown612;
};

extern "C" {
void* __nw__FUi(unsigned int size);
void __ct__9CBackdropFPCcPCcPCc(CBackdrop* self, const char* name, const char* geometry, const char* parent);
void __dt__9CBackdropFv(CBackdrop* self, int mode);
void SetRenderOrder__6CActorFSc(CBackdrop* self, int flags);  // INFERRED: a setting of the actor; the sky uses 2, the stars 1
}

#endif
