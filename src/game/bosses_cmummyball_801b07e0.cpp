class CActor;

namespace Bosses {
class CMummyBall {
public:
    void AdvanceBounceMode(float time);
    static void AdvanceBounce(CActor& actor, float time);
};

void CMummyBall::AdvanceBounce(CActor& actor, float time) {
    reinterpret_cast<CMummyBall&>(actor).AdvanceBounceMode(time);
}
}
