// Vexx (GJXP51) - 0x8019A790 - 0x8019AA64 (size 0x2D4)
// CRex::Patrol (name suggested by the PS2 build, medium confidence)
//
// Steers toward a target, following the navigation path when it lies in
// another node.
// Built with -mps-float. Owns .rodata 0x8027D4F0-0x8027D4F8, so the float
// constants must stay literals.

extern "C" float x_1oversqrt__Ff(float);

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    float LengthSquared() const { return x * x + y * y + z * z; }
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    bool Normalize() {
        float lengthSquared = LengthSquared();
        bool valid = lengthSquared >= 1e-25f;
        if (valid) {
            *this *= x_1oversqrt__Ff(lengthSquared);
        }
        return valid;
    }
};

struct CNavNode {
    char pad0[104];
    float m_radius; // 104
};

struct CNavData;

struct CActor {
    char pad0[72];
    vector3 m_position; // 72
    const vector3& Position() const { return m_position; }
    float FlatDistanceSquared(const vector3& p) const {
        float dx = m_position.x - p.x;
        float dz = m_position.z - p.z;
        return dx * dx + dz * dz;
    }
};

struct CLevel {
    char pad0[260];
    CNavData* m_navData; // 260
};

struct CRex {
    char pad0[88];
    CLevel* m_level;     // 88
    char pad5C[616 - 92];
    CActor* m_actor;     // 616
    char pad26C[648 - 620];
    vector3 m_direction; // 648
    char pad294[716 - 660];
    int m_targetNode;    // 716
    int m_pathTarget;    // 720
    int m_path[4];       // 724

    void Face(const vector3& target) {
        const vector3& position = m_actor->Position();
        m_direction.Set(target.x - position.x, 0.0f, target.z - position.z);
        m_direction.Normalize();
    }
};

extern "C" {
int GetClosestNode__8CNavDataCFRC7vector3(CNavData*, const vector3&);
CNavNode* CNavData_GetNode(CNavData*, int);
const vector3& CNavNode_Position(const CNavNode*);
void ClearPathfindData__8CNavDataFv(CNavData*);
void AddGoalNode__8CNavDataFi(CNavData*, int);
int DoAStarPathfind__8CNavDataFiP6CActor(CNavData*, int, CRex*);
void FillPathfindList__8CNavDataFPii(CNavData*, int*, int);
}

static inline float Square(float v) { return v * v; }

extern "C" void fn_8019A790(CRex* self, const vector3& target) {
    CNavData* nav = self->m_level->m_navData;
    int node = GetClosestNode__8CNavDataCFRC7vector3(nav, self->m_actor->Position());
    if (node == self->m_targetNode) {
        self->Face(target);
    } else if (self->m_path[0] != -1 && self->m_pathTarget == self->m_targetNode) {
        CNavNode* next = CNavData_GetNode(nav, self->m_path[0]);
        self->Face(CNavNode_Position(next));
        float reach = Square(next->m_radius);
        CActor* actor = self->m_actor;
        if (actor->FlatDistanceSquared(CNavNode_Position(next)) <= reach) {
            for (int i = 1; i < 4; i++) {
                self->m_path[i - 1] = self->m_path[i];
            }
            self->m_path[3] = -1;
        }
    } else {
        ClearPathfindData__8CNavDataFv(nav);
        AddGoalNode__8CNavDataFi(nav, self->m_targetNode);
        DoAStarPathfind__8CNavDataFiP6CActor(nav, node, self);
        FillPathfindList__8CNavDataFPii(nav, self->m_path, 4);
        self->m_pathTarget = self->m_targetNode;
        self->Face(CNavNode_Position(CNavData_GetNode(nav, self->m_path[0])));
    }
}
