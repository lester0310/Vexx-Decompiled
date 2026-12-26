#ifndef GAME_CDAMAGEINFO_HPP
#define GAME_CDAMAGEINFO_HPP

class CActor;
class CParticle;

class CDamageInfo {
    public:
    CDamageInfo(float,int);
    CDamageInfo(float,int,CActor*,CParticle*);

    float m_amount;         // 0
    int m_type;             // 4
    CActor* m_source;       // 8
    CParticle* m_particle;  // 12
    bool unknown16;
};

#endif
