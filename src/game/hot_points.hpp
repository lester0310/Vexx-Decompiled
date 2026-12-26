#ifndef GAME_HOT_POINTS_HPP
#define GAME_HOT_POINTS_HPP
// CHotPoint: a named place on the mesh of an actor, for example where a particle starts. Class and method names are from the PS2 build.
// Include it after vector3, CGameClassAllocator and x_std::string.
class CTextFileParser;

class CHotPoint : public CGameClassAllocator {
public:
    CHotPoint();
    CHotPoint(int bone, const vector3& position);
    static CHotPoint* CreateByParsing(CTextFileParser& parser);
    const char* Name() const { return m_name.c_str(); }

    x_std::string m_name;  // 4
    int m_bone;            // 8: or less than 0
    vector3 m_position;    // 12
};

#endif
