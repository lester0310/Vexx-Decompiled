// Actor direction tests and relative heading and pitch.
struct DirectionVector {
    float x, y, z;
    DirectionVector(float x, float y, float z) : x(x), y(y), z(z) {}
    DirectionVector operator-(const DirectionVector& other) const {
        return DirectionVector(x - other.x, y - other.y, z - other.z);
    }
    float dot(const DirectionVector& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};
struct DirectionQuat { float x, y, z, w; };
extern "C" DirectionVector BuildAngles__15CSchizoRotationFRC10quaternion(const DirectionQuat&);
struct DirectionMethods {
    char field0[104];
    short eventOffset, field6A;
    void (*event)(void*, int, int, void*);
    char field70[120];
    short offset, fieldEA;
    int (*apply)(void*, int, int);
};
struct DirectionActor {
    char field0[72];
    DirectionVector position;
    char field54[148];
    DirectionVector orientation;
    int useQuat;
    DirectionQuat rotation;
    DirectionVector angles;
    char field114[332];
    DirectionMethods* methods;
    const DirectionVector& getOrientation() const { return orientation; }
    const DirectionVector& getPosition() const { return position; }
    DirectionVector getAngles() const {
        if (useQuat) return BuildAngles__15CSchizoRotationFRC10quaternion(rotation);
        return angles;
    }
};

extern "C" {
void fn_800D6524(DirectionActor*);
int Update__18CMachineConnectionFv(void*);
extern const float lbl_80267CA0, lbl_80267CA4;
extern DirectionVector m_Forward__6CActor;
DirectionVector LocalPosition__6CActorCFRC7vector3(const DirectionActor*, const DirectionVector&);
DirectionVector UnscaledWorldDirection__6CActorCFRC7vector3(const DirectionActor*, const DirectionVector&);
float fn_800D55C8(const DirectionActor*, float, float);
float fn_800D56A0(const DirectionActor*, float, float);
float WorldPitchTo__6CActorCFRC7vector3(const DirectionActor*, const DirectionVector&);
float x_MinAngleDiff__Fff(float, float);
float x_atan2__Fff(float, float);
float x_sqrt__Ff(float);

void HandleEndOfAnimation__6CActorFv(DirectionActor* a) {
    a->methods->event(reinterpret_cast<char*>(a) + a->methods->eventOffset, 16, 0, 0);
}
void HandleBeingAddedToLevel__6CActorFv() {}
void HandleBeingRemovedFromLevel__6CActorFv(DirectionActor* a) { fn_800D6524(a); }

int CanFacilitateNavigationLink__6CActorCFRC6CActorRC8CNavLinki(void*, DirectionActor* a, int first, int second) {
    return a->methods->apply(reinterpret_cast<char*>(a) + a->methods->offset, first, second);
}
int CanCrossNavigationLink__6CActorCFRC8CNavLinki() { return 0; }
int fn_800D5490(void*, void* other) { return Update__18CMachineConnectionFv(other); }

int IsFacing__6CActorCFRC7vector3(const DirectionActor* a, const DirectionVector& point) {
    return LocalPosition__6CActorCFRC7vector3(a, point).z < lbl_80267CA0;
}

int ApplyPosition__22CLinkEventToSpawnActorCFR7vector3PC6CActor(const DirectionActor* a, const DirectionVector& point) {
    DirectionVector forward = UnscaledWorldDirection__6CActorCFRC7vector3(a, m_Forward__6CActor);
    forward.y = lbl_80267CA4;
    return forward.dot(point - a->getPosition()) > lbl_80267CA4;
}

float fn_800D55A0(const DirectionActor* a, const DirectionVector& point) {
    return fn_800D55C8(a, point.x, point.z);
}
float fn_800D55C8(const DirectionActor* a, float x, float z) {
    float angle = fn_800D56A0(a, x, z);
    return x_MinAngleDiff__Fff(angle, a->getAngles().y + a->getOrientation().y);
}
float fn_800D5650(const DirectionActor* a, const DirectionActor* target) {
    return fn_800D55C8(a, target->position.x, target->position.z);
}
float fn_800D5678(const DirectionActor* a, const DirectionVector& point) {
    return fn_800D56A0(a, point.x, point.z);
}
float fn_800D56A0(const DirectionActor* a, float x, float z) {
    return x_atan2__Fff(a->getPosition().x - x, a->getPosition().z - z);
}
float PitchTo__6CActorCFRC7vector3(const DirectionActor* a, const DirectionVector& point) {
    return x_MinAngleDiff__Fff(WorldPitchTo__6CActorCFRC7vector3(a, point), a->getAngles().x);
}
float fn_800D574C(const DirectionActor* a, const DirectionActor* target) {
    return x_MinAngleDiff__Fff(WorldPitchTo__6CActorCFRC7vector3(a, target->position), a->getAngles().x);
}
float WorldPitchTo__6CActorCFRC7vector3(const DirectionActor* a, const DirectionVector& point) {
    float dx = point.x - a->getPosition().x;
    float dy = point.y - a->getPosition().y;
    float dz = point.z - a->getPosition().z;
    return x_atan2__Fff(dy, x_sqrt__Ff(dx * dx + dz * dz));
}
}
