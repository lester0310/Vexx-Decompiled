// Video actor, 0x800EED68 - 0x800EF35C.
// INFERRED: the file name, from the class.

#pragma implementation "video_actor.hpp"
#include "game/video_actor.hpp"
#include "game/property_parser.hpp"
#include "game/streaming_video_manager.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026A040[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026A06C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026A088[] = "Filename not saved in release builds.";
}

int x_strncmp(const char* first, const char* second, int count);
class CGame {
public:
    void GetDataFileName(const char* name, char* result) const;
    void LogWarning(const char* format, ...);
};
extern CGame* _g_Game;
struct Material {
    char unknown0[20];
    unsigned int m_flags;       // 20
};
class CMaterialManager {
public:
    void AddFlags(int number, unsigned int flags) {
        if (number >= 0) {
            Material* material = m_materials[number];
            if (material) material->m_flags |= flags;
        }
    }

    char unknown0[5136];
    Material* m_materials[1];   // 5136
};
extern CMaterialManager* _g_pMaterialManager;

extern "C" {
extern const char lbl_8026A0B0[] = "";
}
const CProperty CVideoActor::m_memberProperties[] = {
    {"v_ord", 4, 0x268, 0},
    {"v_mov", 15, 0x26C, 0},
    {"v_rpt", 4, 0x270, 0},
    {"v_del", 8, 0x274, 0},
    {0, 0, 0, 0},
};

// 0x800EED68
int CVideoActor::ParseProperty(CTextFileParser& parser) {
    int parsed = parser.GetProperty(this, m_memberProperties);
    if (!parsed) parsed = CActor::ParseProperty(parser);
    else if (parser == "v_ord") {
        int order = m_order;
        if (order < -128 || order > 126) {
            if (order < -128) m_order = -128;
            else if (order <= 126) m_order = 127;
            _g_Game->LogWarning("DATA ERROR: actor: '%s'\r\n'%s'\r\n  render order changed from %d to %d\n", m_name.c_str(), ClassName(), order, m_order);
        }
        SetRenderOrder(m_order);
    } else if (parser == "v_mov") {
        if (m_film.length()) {
            char name[512];
            _g_Game->GetDataFileName(m_film.c_str(), name);
            m_film = name;
        }
    }
    return parsed;
}

// 0x800EEEC4
void CVideoActor::Setup() {
    CActor::Setup();
    if (g_pStreamingVideoManager && _g_pMaterialManager && m_geometry && m_geometry->m_mesh) {
        g_pStreamingVideoManager->SetPlaybackMode(CStreamingVideoManager::kOnMaterial);
        int material = m_geometry->m_mesh->GetMaterial(0);
        _g_pMaterialManager->AddFlags(material, 0x1000);
    }
}

extern "C" {
extern const char lbl_8026A16C[] = "Could not play video: %s";
}

static inline void SetEndFunction(CStreamingVideoManager& videos, CActor* actor, void (*function)(void*)) {
    videos.m_endFunction = function;
    videos.m_endObject = actor;
}

// 0x800EEF94
void CVideoActor::HandleEndOfVideoStream(int isStopped) {
    if (IsMyMoviePlaying() && g_pStreamingVideoManager) {
        if (!isStopped && (m_repeats == -1 || --m_repeats >= 0)) {
            g_pStreamingVideoManager->Play(m_film.c_str(), 1.0f);
            SetEndFunction(*g_pStreamingVideoManager, this, HandleEndOfVideoStream);
        } else {
            SetEndFunction(*g_pStreamingVideoManager, 0, 0);
            g_pStreamingVideoManager->Stop();
            if (m_level) m_level->HandleEndOfVideoStream();
            if (m_endsWithFilm) End();
        }
    }
}

// 0x800EF094
CActor* CVideoActor::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CVideoActor(name, className, geometryFileName);
}

// String of the inline functions that wait for a resource.
extern "C" {
extern const char lbl_8026A18C[] = "Blocking on an async load for CRC=%x.\n";
}

// 0x800EF0DC
CVideoActor::CVideoActor(const char* name, const char* className, const char* geometryFileName) : CActor(name, className, geometryFileName) {
    Initialize();
}

// 0x800EF12C
CVideoActor::~CVideoActor() {
    HandleEndOfVideoStream(1);
    Initialize();
}

// 0x800EF19C
void CVideoActor::Initialize() {
    m_order = 0;
    m_film = &lbl_8026A0B0[0];
    m_repeats = 0;
    m_endsWithFilm = 0;
}

// 0x800EF1E4
void CVideoActor::Begin() {
    if (m_film.length()) {
        if (g_pStreamingVideoManager && g_pStreamingVideoManager->Play(m_film.c_str(), 1.0f)) {
            g_pStreamingVideoManager->m_endFunction = HandleEndOfVideoStream;
            g_pStreamingVideoManager->m_endObject = this;
        } else _g_Game->LogWarning(&lbl_8026A16C[0], m_film.c_str());
    }
}

// 0x800EF274
void CVideoActor::HandleEndOfVideoStream(void* actor) {
    if (actor) static_cast<CVideoActor*>(actor)->HandleEndOfVideoStream(0);
}

// 0x800EF2A0
bool CVideoActor::IsMyMoviePlaying() const {
    bool isPlaying = false;
    CStreamingVideoManager* videos = g_pStreamingVideoManager;
    if (videos && this == videos->m_endObject) {
        const char* file = m_film.c_str();
        int length = m_film.length();
        if (length) isPlaying = !x_strncmp(file, videos->m_fileName, length - 3);  // without the extension
    }
    return isPlaying;
}

// 0x800EF304
void CVideoActor::Render() {
    if (g_pStreamingVideoManager && g_pStreamingVideoManager->m_state == 1 && (m_film.length() || g_pStreamingVideoManager->m_isPlaying)) CActor::Render();
}
