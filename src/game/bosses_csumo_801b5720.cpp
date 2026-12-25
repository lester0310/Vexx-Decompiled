extern "C" {
void* Player__6CLevelCFi(void*, int);
void BounceAndDamage__9CCreatureFR6CActor(void*, void*);
}

namespace Bosses {
class CSumo {
public:
    char pad[0x58];
    void* m_level;

    void BouncePlayer();
};

void CSumo::BouncePlayer() {
    void* player = Player__6CLevelCFi(m_level, 0);
    BounceAndDamage__9CCreatureFR6CActor(this, player);
}
}
