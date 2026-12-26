#include<game/CDamageInfo.hpp>
#define NULL 0

CDamageInfo::CDamageInfo(float param_1, int param_2){
    m_amount = param_1;
    m_type = param_2;
    m_source = NULL;
    m_particle = NULL;
    unknown16 = 0;
    return;
};

CDamageInfo::CDamageInfo(float param_1, int param_2, CActor *param_3, CParticle *param_4){
    m_amount = param_1;
    m_type = param_2;
    m_source = param_3;
    m_particle = param_4;
    unknown16 = 0;
    return;
};
