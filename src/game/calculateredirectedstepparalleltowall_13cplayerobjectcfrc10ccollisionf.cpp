struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A6B4; // 0.0f
extern const float lbl_8027A6B8; // 1e-07f
extern const float lbl_8027A6BC; // 1e+06f
extern const float lbl_8027A6C0; // 0.05f
extern const vector3 m_ZeroVector__6CActor;

void FaceNormal__10CCollisionCFv(vector3* out, const void* col);
void ForwardInWorld__6CActorCFv(vector3* out, const void* actor);
void UpwardInWorld__6CActorCFv(vector3* out, const void* actor);
float x_1oversqrt__Ff(float);
float x_sqrt__Ff(float);

vector3* CalculateRedirectedStepParallelToWall__13CPlayerObjectCFRC10CCollisionf(
    vector3* out, const void* self, const void* col, float dt)
{
    vector3 wallNormal;
    FaceNormal__10CCollisionCFv(&wallNormal, col);

    wallNormal.y = lbl_8027A6B4;
    if (wallNormal.x == lbl_8027A6B4 && wallNormal.z == lbl_8027A6B4) {
        wallNormal = *(const vector3*)((const char*)col + 36);
        wallNormal.y = lbl_8027A6B4;
        if (wallNormal.x == lbl_8027A6B4 && wallNormal.z == lbl_8027A6B4) {
            ForwardInWorld__6CActorCFv(out, self);
            return out;
        }
    }

    vector3 actorUp;
    UpwardInWorld__6CActorCFv(&actorUp, self);

    vector3 tangent;
    tangent.x = wallNormal.y * actorUp.z - wallNormal.z * actorUp.y;
    tangent.y = wallNormal.z * actorUp.x - wallNormal.x * actorUp.z;
    tangent.z = wallNormal.x * actorUp.y - wallNormal.y * actorUp.x;

    vector3 actorFwd;
    ForwardInWorld__6CActorCFv(&actorFwd, self);

    float dot = tangent.x * actorFwd.x + tangent.y * actorFwd.y + tangent.z * actorFwd.z;
    if (dot < lbl_8027A6B4) {
        tangent.x = -tangent.x;
        tangent.y = -tangent.y;
        tangent.z = -tangent.z;
    }

    float t_len_sq = tangent.x * tangent.x + tangent.y * tangent.y + tangent.z * tangent.z;
    if (t_len_sq > lbl_8027A6B8) {
        float inv = x_1oversqrt__Ff(t_len_sq);
        tangent.x *= inv;
        tangent.y *= inv;
        tangent.z *= inv;
    } else {
        float scale = lbl_8027A6BC;
        float sx = tangent.x * scale;
        float sy = tangent.y * scale;
        float sz = tangent.z * scale;
        float s_len_sq = sx * sx + sy * sy + sz * sz;
        if (s_len_sq > lbl_8027A6B8) {
            float inv = x_1oversqrt__Ff(s_len_sq);
            tangent.x = sx * inv;
            tangent.y = sy * inv;
            tangent.z = sz * inv;
        }
    }

    const char* floor = *(const char**)((const char*)self + 276);
    const vector3* floorNorm = floor ? (const vector3*)(floor + 28) : &m_ZeroVector__6CActor;
    vector3 moveDir = *floorNorm;

    int normalized = 0;
    float m_len_sq = moveDir.x * moveDir.x + moveDir.y * moveDir.y + moveDir.z * moveDir.z;
    if (m_len_sq > lbl_8027A6B8) {
        float inv = x_1oversqrt__Ff(m_len_sq);
        moveDir.x *= inv;
        moveDir.y *= inv;
        moveDir.z *= inv;
        normalized = 1;
    } else {
        float scale = lbl_8027A6BC;
        float sx = moveDir.x * scale;
        float sy = moveDir.y * scale;
        float sz = moveDir.z * scale;
        float s_len_sq = sx * sx + sy * sy + sz * sz;
        if (s_len_sq > lbl_8027A6B8) {
            float inv = x_1oversqrt__Ff(s_len_sq);
            moveDir.x = sx * inv;
            moveDir.y = sy * inv;
            moveDir.z = sz * inv;
            normalized = 1;
        }
    }

    if (!normalized) {
        vector3 fwd;
        ForwardInWorld__6CActorCFv(&fwd, self);
        moveDir = fwd;
    }

    float speed_scale = tangent.x * moveDir.x + tangent.y * moveDir.y + tangent.z * moveDir.z;

    const char* p276 = *(const char**)((const char*)self + 276);
    const vector3* pVel = p276 ? (const vector3*)(p276 + 28) : &m_ZeroVector__6CActor;
    float spd = x_sqrt__Ff(pVel->x * pVel->x + pVel->y * pVel->y + pVel->z * pVel->z);
    float desired_speed = spd * speed_scale;
    float target_dist = desired_speed * dt;

    float wall_len = x_sqrt__Ff(wallNormal.x * wallNormal.x + wallNormal.y * wallNormal.y + wallNormal.z * wallNormal.z);
    float scale_w = (wall_len > lbl_8027A6B4) ? (lbl_8027A6C0 / wall_len) : lbl_8027A6B4;
    wallNormal.x *= scale_w;
    wallNormal.y *= scale_w;
    wallNormal.z *= scale_w;

    tangent.x += wallNormal.x;
    tangent.y += wallNormal.y;
    tangent.z += wallNormal.z;

    float t_final_len = x_sqrt__Ff(tangent.x * tangent.x + tangent.y * tangent.y + tangent.z * tangent.z);
    float final_scale = (t_final_len > lbl_8027A6B4) ? (target_dist / t_final_len) : lbl_8027A6B4;

    tangent.x *= final_scale;
    tangent.y *= final_scale;
    tangent.z *= final_scale;

    *out = tangent;
    return out;
}
}
