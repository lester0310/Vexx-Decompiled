// Vexx (GJXP51) - CBehaviour: something that an actor does for some time
// Range: 0x80100604 - 0x801006BC (184 bytes, 7 functions)
#include "game/behaviour.hpp"

extern "C" {
extern const float lbl_8026BAA8; // 0.0
}

CBehaviour::CBehaviour(CActor* actor, int id) : m_id(id), m_actor(actor), m_isActive(0), m_hasEnded(0), m_time(lbl_8026BAA8) {}

CBehaviour::~CBehaviour() {}

void CBehaviour::Start() {
    if (!m_hasEnded)
        m_isActive = 1;
}

void CBehaviour::Stop() { m_isActive = 0; }

void CBehaviour::End() {
    m_isActive = 0;
    m_hasEnded = 1;
}

int CBehaviour::ParseProperty(CTextFileParser&) { return 0; }

void CBehaviour::Update(float dt) { m_time += dt; }
