#ifndef GAME_ACTOR_LIFECYCLE_HPP
#define GAME_ACTOR_LIFECYCLE_HPP

// Actor lifecycle, links, event state and interaction dispatch.
struct LifeActor;
struct Interaction {
    short offset, reserved;
    int (*invoke)(void*, LifeActor*);
};
struct MessageHandler {
    short offset, reserved;
    int (*invoke)(void*, LifeActor*, int, const void*, const void*);
};
struct LifeMethods {
    char field0[104];
    short eventOffset, reserved;
    void (*event)(void*, int, LifeActor*, void*);
    char field70[320];
    MessageHandler message;
    char field1B8[128];
    Interaction receive, send;
};
struct LifeMesh {
    int field0;
    void* mesh;
    void* getMesh() { return mesh; }
};
struct LifeEvents {
    char field0[20];
    int mode;
    float previous, current, duration, animationStart, animationEnd;
};
struct LifeTimers { char field0[12]; float timer; };
struct LifeHealth { int field0; float current, maximum; };
struct LifeComponent { char field0[252]; int value; };
struct LifeActor {
    char field0[46];
    unsigned char active, field2F, ended;
    char field31[3];
    unsigned flags;
    char field38[12];
    unsigned options;
    char field48[16];
    void* level;
    char field5C[52];
    LifeMesh* geometry;
    char field94[324];
    void* links;
    char field1DC[28];
    void* sounds;
    LifeComponent* component;
    LifeHealth* health;
    LifeTimers* timers;
    char field208[16];
    LifeEvents* events;
    char field21C[68];
    LifeMethods* methods;

    void notify(int id, LifeActor* other) {
        methods->event(reinterpret_cast<char*>(this) + methods->eventOffset, id, other, 0);
    }
    int has(unsigned mask) const {
        if (!(flags & mask)) return 0;
        return 1;
    }
    LifeHealth* getHealth() { if (!health) return 0; return health; }
    int handleMessage(LifeActor* from, int id, const void* first, const void* second) {
        return methods->message.invoke(reinterpret_cast<char*>(this) + methods->message.offset, from, id, first, second);
    }
    void* mesh() {
        if (geometry) return geometry->getMesh();
        return 0;
    }
    float maxHealth() const { return health ? health->maximum : 0.0f; }
};

extern "C" void* __nw__19CGameClassAllocatorUi(unsigned);

#endif
