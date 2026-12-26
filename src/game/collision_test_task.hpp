#ifndef GAME_COLLISION_TEST_TASK_HPP
#define GAME_COLLISION_TEST_TASK_HPP
// CSimpleTask: something that a level does over some time, and CCollisionTestTask: one test for a collision between two points. Class and method names
// are from the PS2 build. Member names are descriptive. The compiler makes both method tables, each in the file of its class.

class CActor;
class CLevel;

class CSimpleTask {
public:
    CSimpleTask(const void* identifier = 0);
    virtual ~CSimpleTask();
    virtual void Begin();
    virtual void Restart();
    virtual void End();
    virtual void Update(float elapsed);

    const void* m_identifier;  // 0
    float m_time;              // 4
    float unknown8;
    int m_hasEnded;            // 12
    // 16: the method table
};

struct vector3 {
    float x, y, z;
    vector3() {}
    void Set(float x_, float y_, float z_) {
        z = z_;
        y = y_;
        x = x_;
    }
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
};
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator*(const vector3& a, float scale) { return vector3(a.x * scale, a.y * scale, a.z * scale); }

struct CCollision;
struct ActorPtr {
    int words[2];
    CActor* target;
    ActorPtr();
    int IsNull() const { return !target; }
    CActor* Link(CActor* actor) __asm__("link__t8safe_ptr1Z6CActorP6CActor");
    CActor* Get() const __asm__("__opP6CActor__Ct8safe_ptr1Z6CActor");
    CActor* operator->() const __asm__("__rf__17safe_ptrCFv");
};

// A point, on an actor or fixed in the world.
struct Anchor {
    ActorPtr actor;                 // 0
    int followsActor;               // 12
    vector3 offset;                    // 16
    void Set(CActor* actor_, const vector3& offset_) {
        actor.Link(actor_);
        offset = offset_;
    }
};

class CCollisionTestTask : public CSimpleTask {
public:
    CCollisionTestTask();
    virtual void Restart();
    virtual void Update(float elapsed);
    virtual ~CCollisionTestTask();  // the compiler made it; it is in another file
    void Set(CLevel* level, CActor* fromActor, const vector3& from, CActor* toActor, const vector3& to, float radius, int flags);

    CLevel* level;     // 20
    Anchor from;       // 24
    Anchor to;         // 52
    float radius;      // 80
    char unknown84[20];
    float hitTime;     // 104
    char unknown108[80];
    CCollision* hit;   // 188
    int flags;         // 192
};

#endif
