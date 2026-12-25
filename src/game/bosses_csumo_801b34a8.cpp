class CActor;

namespace Bosses {
class CSumo {
public:
    void EnterBellyBounceMode();
    static void EnterBellyBounce(CActor& actor);
};

void CSumo::EnterBellyBounce(CActor& actor) {
    reinterpret_cast<CSumo&>(actor).EnterBellyBounceMode();
}
}
