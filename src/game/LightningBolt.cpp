// Lightning between two actors, 0x800E0D24 - 0x800E2014. A main branch of up to 200 nodes runs from one actor to the other and
// can grow side branches. Each branch is drawn as a swoosh.
// INFERRED: the member names. The class and most function names come from the PS2 build.
#pragma implementation "lightning.hpp"
#include "game/lightning.hpp"

extern "C" {
float x_1oversqrt__Ff(float);
float x_sin__Ff(float);
float x_frand__Fff(float low, float high);
int x_irand__Fii(int low, int high);
float x_round__Fff(float value, float step);
}
// INFERRED: the names of these functions
inline void Negate(vector3& v) {
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
}
// Without the second try for a very short vector.
inline bool NormalizeFast(vector3& v) {
    float square = v.LengthSquared();
    bool valid = square >= 1e-25f;
    if (valid)
        v *= x_1oversqrt__Ff(square);
    return valid;
}
// Scales a very short vector up before the second try. Returns 0 when there is no direction.
inline int Normalize(vector3& v) {
    float square = v.LengthSquared();
    float scale;
    if (square >= 1e-7f) {
        scale = x_1oversqrt__Ff(square);
        v *= scale;
        return 1;
    }
    float bigX = v.x * 1e6f;
    float bigY = v.y * 1e6f;
    float bigZ = v.z * 1e6f;
    square = bigX * bigX + bigY * bigY + bigZ * bigZ;
    if (square >= 1e-7f) {
        scale = x_1oversqrt__Ff(square);
        v.Set(bigX * scale, bigY * scale, bigZ * scale);
        return 1;
    }
    return 0;
}
inline vector3 PositionOf(const matrix4& matrix) { return vector3(matrix.M[3][0], matrix.M[3][1], matrix.M[3][2]); }
inline float x_abs(float value) { return value < 0.0f ? -value : value; }

namespace x_std {
template <class Iterator, class Function> Function for_each(Iterator first, Iterator last, Function function);
template <class Iterator, class Test> Iterator find_if(Iterator first, Iterator last, Test test);
template <class T> const T& max(const T& a, const T& b);
}

class CSwoosh {
public:
    char field0[84];
    int dead;                               // 84
    char field58[292];
    int paused;                             // 380
    void DropInNewPoint(float time, const vector3& position, float angle, const vector3& scale);
};
class CParticle {
public:
    char field0[280];
    CSwoosh* swoosh;                        // 280
    void SetIsAlive(int alive);
};
extern "C" {
CParticle* SpawnParticle__6CActorFPCcQ26CActor24ParticleRelationshipTypeiiiiRC7vector3RC7radian3iUi(
    CActor*, const char* name, int relationship, int, int, int, int, const vector3& position, const vector3& angles, int, unsigned int);

// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80268A58[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80268A84[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80268AA0[] = "Filename not saved in release builds.";
extern const char lbl_80268AC8[] = "";
// Default values. The constructor has its own copies; link_events_part2 reads these.
extern const float lbl_80268ACC[] = {1.0f};
extern const float lbl_80268AD0[] = {1.0471976f};
extern const float lbl_80268AD4[] = {0.35f};
extern const float lbl_80268AD8[] = {0.15f};
extern const int DEFAULT_MIN_BLEND_FRAMES__10CLightning[] = {5};
extern const int DEFAULT_SPAWNED_BRANCH_MIN_LIFETIME__10CLightning[] = {20};
extern const int DEFAULT_SPAWNED_BRANCH_MAX_LIFETIME__10CLightning[] = {120};
extern const int DEFAULT_SPAWNED_BRANCH_MIN_SEGMENTS__10CLightning[] = {20};
extern const int DEFAULT_SPAWNED_BRANCH_MAX_SEGMENTS__10CLightning[] = {80};
}
const CProperty CLightning::MemberProperties[] = {{0, 0, 0, 0}};

x_std::list<CLightning*> CLightning::instances;
static vector3 sOne(1.0f, 1.0f, 1.0f);
static vector3 sZero(0.0f, 0.0f, 0.0f);
static vector3 sZeroAngles(0.0f, 0.0f, 0.0f);

// 0x800E0D24 (384 bytes)
CLightning::CLightning(const char* name, const char* className, const char* geometryFileName)
    : CActor(name, className, geometryFileName), fromHotPoint(-1), toHotPoint(-1), fromPosition(0.0f, 0.0f, 0.0f), toPosition(0.0f, 0.0f, 0.0f),
      waveHeight(1.0f), spread(x_sin__Ff(1.0471976f)), length(0.35f), lengthSpread(0.15f), minSteps(5), spawnedCount(0),
      minLifetime(20), maxLifetime(120), minNodes(20), maxNodes(80), spawnBranches(0) {
    instances.push_back(this);
    branches.push_back(CBranch(200));
}

// 0x800E0EA4 (840 bytes)
void CLightning::Update(float time) {
    bool ended = false;
    if (from.target == 0 || to.target == 0 || branches.empty())
        ended = true;
    if (ended) {
        End();
        return;
    }
    SetPosition(from->m_position);
    CBranch& main = branches.front();
    if (fromHotPoint >= 0) {
        matrix4 matrix;
        from->GetHotPoint(fromHotPoint, matrix);
        fromPosition = PositionOf(matrix);
    }
    if (toHotPoint >= 0) {
        matrix4 matrix;
        to->GetHotPoint(toHotPoint, matrix);
        toPosition = PositionOf(matrix);
    }
    main.direction = To();
    main.direction -= From();
    NormalizeFast(main.direction);
    x_std::list<CBranch>::iterator it = branches.begin();
    x_std::list<CBranch>::iterator end = branches.end();
    while (it != end) {
        CBranch& branch = *it;
        if (branch.lifetime == 0 || branch.node >= main.count) {
            it = branches.erase(it);
            if (branch.node >= 0)
                --spawnedCount;
            else
                main.count = -1;
            KillSwoosh(branch);
        } else {
            UpdateBranch(branch);
            SwooshifyBranch(time, branch);
            if (branch.lifetime > 0)
                --branch.lifetime;
            ++it;
        }
    }
    CActor::Update(time);
}

// INFERRED helper: the reference parameters give retail's order of the two loads.
inline float Quotient(const float& a, const float& b) { return a / b; }

// 0x800E11EC (1732 bytes)
void CLightning::UpdateBranch(CBranch& branch) {
    static const float turn = x_sin__Ff(0.17453292f);
    int last = branch.nodes.size();
    CBranch::CBranchNode* first = branch.nodes.begin();
    if (branch.node < 0) {
        first->position = From();
        last = branch.nodes.size() - 1;
    } else {
        first->position = branches.front().nodes[branch.node].position;
        branch.direction = branches.front().direction;
    }
    vector3 back = branch.direction;
    Negate(back);
    float plane = -To().Dot(back);
    float distance = 0.0f;                  // INFERRED: nothing reads the 0, but retail keeps the address of the constant here
    int i;
    for (i = 1; i < last; ++i) {
        CBranch::CBranchNode& node = branch.nodes[i];
        if (spawnBranches && branch.node < 0 && spawnedCount <= 2 && x_irand__Fii(0, 99) <= 4) {
            int count = x_irand__Fii(minNodes, maxNodes);
            int lifetime = x_irand__Fii(minLifetime, maxLifetime);
            CBranch spawned(count, count, lifetime, i, branch.direction);
            branches.push_back(spawned);
            ++spawnedCount;
        }
        float x, y, z;                      // the random target first, then the new offset
        if (node.steps == 0) {
            x = x_frand__Fff(-spread, spread);
            y = x_frand__Fff(-spread, spread);
            z = x_frand__Fff(-spread, spread);
            float changeX = x - node.offset.x;
            float changeY = y - node.offset.y;
            float changeZ = z - node.offset.z;
            float most = x_std::max(x_abs(changeX), x_std::max(x_abs(changeY), x_abs(changeZ)));
            float steps = x_std::max(x_std::max(x_round__Fff(Quotient(most, turn), 1.0f), 1.0f), (float)minSteps);
            float scale = 1.0f / steps;
            node.offsetStep.x = changeX * scale;
            node.offsetStep.y = changeY * scale;
            node.offsetStep.z = changeZ * scale;
            distance = length + x_frand__Fff(-lengthSpread, lengthSpread);
            if (node.length < 1e-5f) {
                node.length = distance;
                node.lengthStep = 0.0f;
            } else
                node.lengthStep = (distance - node.length) * scale;
            node.steps = (int)steps;
        }
        x = node.offset.x + node.offsetStep.x;
        y = node.offset.y + node.offsetStep.y;
        z = node.offset.z + node.offsetStep.z;
        vector3 step = branch.direction;
        step.x += x;
        step.y += y;
        step.z += z;
        Normalize(step);
        distance = node.length + node.lengthStep;
        step *= distance;
        node.position = branch.nodes[i - 1].position;
        node.position += step;
        --node.steps;
        if (node.position.Dot(back) < -plane)
            break;
        node.offset.Set(x, y, z);
        node.length = distance;
    }
    if (branch.node < 0) {
        branch.nodes[i].position = To();
        branch.count = i + 1;
    } else
        branch.count = i;
}

// 0x800E18B0 (448 bytes)
void CLightning::SwooshifyBranch(float time, CBranch& branch) {
    KillSwoosh(branch);
    branch.particle = SpawnParticle__6CActorFPCcQ26CActor24ParticleRelationshipTypeiiiiRC7vector3RC7radian3iUi(
        this, swooshName.c_str(), 1, 0, 0, 0, 0, sZero, sZeroAngles, -1, 0);
    if (branch.particle) {
        branch.swoosh = branch.particle->swoosh;
        branch.swoosh->paused = 1;
        float angle = 0.0f;
        float now = m_level->m_time;
        float step = 3.1415927f / branch.count;
        int i;
        for (i = 0; i < branch.count; ++i) {
            if (branch.node < 0 && waveHeight != 0.0f) {
                branch.nodes[i].position.y += x_sin__Ff(angle) * waveHeight;
                angle += step;
            }
            now += time;
            branch.swoosh->DropInNewPoint(now, branch.nodes[i].position, 0.0f, sOne);
        }
        branch.swoosh->DropInNewPoint(now + time, branch.nodes[i - 1].position, 0.0f, sOne);
    }
}

// String of the inline functions that wait for a resource.
extern "C" { extern const char lbl_80268B4C[] = "Blocking on an async load for CRC=%x.\n"; }

// The inline functions after this point belong to this file: normal globals in .text after the static initializer, not linkonce copies.
#pragma implementation
#pragma interface

// INFERRED: the first word is not read by any code in retail; it probably belonged to an inline function that the original linker removed.
// A static array is written after the constants of the static initializer, which is retail's order.
static const float sNodeZero[2] = {0.0f, 0.0f};

// 0x800E1BA4 (76 bytes)
inline CLightning::CBranch::CBranchNode::CBranchNode() {
    float zero = sNodeZero[1];
    position.Set(zero, zero, zero);
    offset.Set(zero, zero, zero);
    offsetStep.Set(zero, zero, zero);
    length = zero;
    lengthStep = zero;
    steps = 0;
}

// 0x800E1BF0 (152 bytes)
inline CLightning::~CLightning() { instances.remove(this); }

// 0x800E1C88 (72 bytes)
inline CLightning* CLightning::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CLightning(name, className, geometryFileName);
}

// 0x800E1CD0 (104 bytes)
inline int CLightning::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, MemberProperties))
        found = 1;
    else if (CActor::ParseProperty(parser))
        found = 1;
    return found;
}

// 0x800E1D38 (64 bytes)
inline void CLightning::Begin() {
    CActor::Begin();
    SetPosition(from->m_position);
}

// 0x800E1D78 (132 bytes)
inline void CLightning::End() {
    from.link(0);
    to.link(0);
    x_std::for_each(branches.begin(), branches.end(), KillSwoosh);
    CActor::End();
}

// 0x800E1DFC (160 bytes)
inline CLightning* CLightning::FindFirstInstance(const CActor* actor) {
    x_std::list<CLightning*>& all = instances;
    x_std::list<CLightning*>::iterator end = all.end();
    x_std::list<CLightning*>::iterator it = x_std::find_if(all.begin(), end, CConnects(actor));
    return it != end ? *it : 0;
}

// 0x800E1E9C (64 bytes)
inline void CLightning::SetActors(CActor* newFrom, CActor* newTo) {
    from.link(newFrom);
    to.link(newTo);
}

// 0x800E1EDC (12 bytes)
inline void CLightning::SetSpawnedBranchLifetimeRange(int low, int high) {
    minLifetime = low;
    maxLifetime = high;
}

// 0x800E1EE8 (12 bytes)
inline void CLightning::SetSpawnedBranchNumSegmentRange(int low, int high) {
    minNodes = low;
    maxNodes = high;
}

// 0x800E1EF4 (80 bytes)
inline void CLightning::KillSwoosh(CBranch& branch) {
    if (branch.particle) {
        branch.particle->SetIsAlive(0);
        branch.swoosh->dead = 1;
        branch.particle = 0;
    }
}

// 0x800E1F44 (120 bytes). Ends the swooshes when the argument is 0.
// Name INFERRED (not recovered): describes what the code does.
inline void CLightning::HandleChangeInUpdateStatus(int isUpdated) {
    if (!isUpdated)
        x_std::for_each(branches.begin(), branches.end(), KillSwoosh);
    CActor::HandleChangeInUpdateStatus(isUpdated);
}
