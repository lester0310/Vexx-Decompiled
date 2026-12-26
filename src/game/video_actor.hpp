#ifndef GAME_VIDEO_ACTOR_HPP
#define GAME_VIDEO_ACTOR_HPP
// CVideoActor: a screen in the level that shows a film. Class and function names are from the PS2 build. Member names are descriptive; the
// property names are quoted. VideoActor.cpp writes the method table.
#include "game/x_std_string.hpp"
#pragma interface
#include "game/actor.hpp"

class CVideoActor : public CActor {
public:
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    static void HandleEndOfVideoStream(void* actor);
    CVideoActor(const char* name, const char* className, const char* geometryFileName);
    virtual void Render();                               // 5
    virtual int ParseProperty(CTextFileParser& parser);  // 46
    virtual void Setup();                                // 49
    virtual void Begin();                                // 50
    virtual ~CVideoActor();                              // 91
    void Initialize();
    void HandleEndOfVideoStream(int isStopped);
    bool IsMyMoviePlaying() const;

    static const struct CProperty m_memberProperties[];

    int m_order;             // 616: property "v_ord", the render order
    x_std::string m_film;    // 620: property "v_mov", the file name
    int m_repeats;           // 624: property "v_rpt"; -1 for no end
    int m_endsWithFilm;      // 628: property "v_del"
};

#endif
