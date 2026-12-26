#ifndef GAME_SOUND_INFO_HPP
#define GAME_SOUND_INFO_HPP
// CSoundInfo: which sound to play, and how. Class and function names are from the PS2 build. Member names are descriptive; a member unknownN (N is its
// byte offset) has no evidence for a name yet.
class CSoundInfo {
public:
    CSoundInfo();
    int Parse(const char* text);

    char unknown0[16];
    short m_number;  // 16: below 0 for none
    short unknown18;
    int unknown20[2];
};
#endif
