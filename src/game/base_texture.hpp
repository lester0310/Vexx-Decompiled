#ifndef GAME_BASE_TEXTURE_HPP
#define GAME_BASE_TEXTURE_HPP
// CBaseTexture: the pictures of a texture, one for each frame. MaterialManager.cpp writes the class tables.
// materials_textures_types.hpp includes this after x_bitmap and CAnimTimer.
#pragma interface

class CBaseTexture : public CGameClassAllocator {
public:
    x_std::string name;                     // 4
    CAnimTimer* timer;                      // 8
    int bitmapCount : 10;                   // 12
    uint format : 3;
    uint unowned : 1;                       // the bitmap belongs to somebody else
    int references : 18;
    BitmapHandles handles;                  // 16
    x_bitmap* bitmaps;                      // 32
    CMeshResource* meshResource;            // 36
    // 40: table of virtual functions

    CBaseTexture(CMeshResource* resource = 0);
    CBaseTexture(x_bitmap* bitmap);
    virtual ~CBaseTexture();                                                // 1
    virtual int Load(const char* path, int mode);                           // 2
    virtual void Activate(int stage, float time, const CAnimTimer*, int);   // 3

    int Load(const char** paths, int count);
    x_bitmap* Bitmap(int index);
    int GetFrameInfo(float time, const CAnimTimer*, int& blend, int& next, float& fraction) const;
    void CreateTimer(float rate, int flags);
    static void LoadedCallback(void* data);

    // The bitmap, after it is registered in video memory. Keep this as one function: split into helpers, the compiler tests the pointer again.
    x_bitmap* ReadyBitmap(int index);
    bool IsLoaded() const;
    void AddReference();
};
class CRenderTargetTexture : public CBaseTexture {
public:
    CRenderTargetTexture();
    virtual ~CRenderTargetTexture();
};

// Retail has no separate copies of these functions
#pragma interface "base_texture_inlines"
inline x_bitmap* CBaseTexture::ReadyBitmap(int index) {
    x_bitmap* bitmap = 0;
    if (index >= 0 && index < bitmapCount) {
        if (bitmaps)
            bitmap = &bitmaps[index];
        else
            bitmap = handles[index].Get();
    }
    if (bitmap && bitmap->textureId == -1 && !g_bDontDoThatStupidRegisterDammit)
        VRAM_Register__FR8x_bitmap(bitmap);
    return bitmap;
}
inline bool CBaseTexture::IsLoaded() const {
    if (bitmaps)
        return true;
    for (int i = 0; i < bitmapCount; ++i) {
        if (i >= handles.size())
            return false;
        if (handles[i].IsLoaded() != 1)
            return false;
    }
    return true;
}
inline void CBaseTexture::AddReference() { ++references; }
#pragma interface

#endif
