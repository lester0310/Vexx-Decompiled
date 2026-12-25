

#include "game/player.hpp"

extern "C" {
extern float fPLAYER_COLL_SPHERE_FEET_RADIUS;
extern float fPLAYER_COLL_SPHERE_MIDDLE_RADIUS;
extern float fPLAYER_COLL_SPHERE_HEAD_RADIUS;
extern float lbl_802A7A2C;
extern float lbl_802A7A38;

void AddSphereParts__18CCollisionGeometryFif(void*, int, float);
void SetPlayer__17CVexxFireBallModeFP13CPlayerObject(void*, void*);

extern vector3 lbl_8031E3A8;
extern vector3 vPLAYER_COLL_SPHERE_MIDDLE_POS;
extern vector3 lbl_8031E3C0;
extern vector3 vPLAYER_COLL_SPHERE_GRABTEST_POS;
extern vector3 lbl_8031E3E4;
extern float lbl_8031E3F0;
extern vector3 lbl_8031E3F4;

}

void CPlayerObject::InitializeCollisionSpheres() {
    vector3 temp;
    CCollisionGeometry* r164 = m_collision.Get();
    AddSphereParts__18CCollisionGeometryFif(r164, 9, 0.0f);

    CCollisionPart** arr = m_collision.Get()->m_parts.m_first;
    CCollisionPart* o0 = arr[0];
    CCollisionPart* o1 = arr[1];
    CCollisionPart* o2 = arr[2];
    CCollisionPart* o3 = arr[3];
    CCollisionPart* o4 = arr[4];

    o0->SetRadius(fPLAYER_COLL_SPHERE_FEET_RADIUS);
    o0->m_info.m_position = lbl_8031E3A8;
    o0->m_isSolid = 1;
    o0->m_isActive = 1;

    o1->SetRadius(fPLAYER_COLL_SPHERE_MIDDLE_RADIUS);
    o1->m_info.m_position = vPLAYER_COLL_SPHERE_MIDDLE_POS;
    o1->m_isSolid = 1;
    o1->m_isActive = 1;

    o2->SetRadius(fPLAYER_COLL_SPHERE_HEAD_RADIUS);
    o2->m_info.m_position = lbl_8031E3C0;
    o2->m_isSolid = 1;
    o2->m_isActive = 1;

    o3->SetRadius(lbl_802A7A2C);
    o3->m_info.m_position = vPLAYER_COLL_SPHERE_GRABTEST_POS;
    o3->m_isActive = 1;
    o3->m_isSolid = 0;

    o4->SetRadius(lbl_802A7A38);
    o4->m_info.m_position = lbl_8031E3E4;
    o4->m_isSolid = 0;
    o4->m_isActive = 0;

    CCollisionPart** arr2 = m_collision.Get()->m_parts.m_first;
    CCollisionPart* o5 = arr2[5];
    CCollisionPart* o6 = arr2[6];
    CCollisionPart* o7 = arr2[7];

    o5->SetRadius(fPLAYER_COLL_SPHERE_FEET_RADIUS);
    o5->m_isSolid = 0;
    o5->m_isActive = 0;
    temp = lbl_8031E3A8;
    {
        float y = temp.y;
        temp.y = temp.z;
        temp.z = -y;
    }
    o5->m_info.m_position = temp;

    o6->SetRadius(fPLAYER_COLL_SPHERE_MIDDLE_RADIUS);
    o6->m_isSolid = 0;
    o6->m_isActive = 0;
    temp = vPLAYER_COLL_SPHERE_MIDDLE_POS;
    {
        float y = temp.y;
        temp.y = temp.z;
        temp.z = -y;
    }
    o6->m_info.m_position = temp;

    o7->SetRadius(fPLAYER_COLL_SPHERE_HEAD_RADIUS);
    o7->m_isSolid = 0;
    o7->m_isActive = 0;
    temp = lbl_8031E3C0;
    {
        float z = temp.z;
        temp.z = -temp.y;
        temp.y = z;
    }
    o7->m_info.m_position = temp;

    CCollisionPart* o8 = m_collision.Get()->m_parts.m_first[8];
    o8->SetRadius(lbl_8031E3F0);
    o8->m_info.m_position = lbl_8031E3F4;
    o8->m_isSolid = 0;
    o8->m_isActive = 0;
    unknown14460 = 0.0f;

    SetPlayer__17CVexxFireBallModeFP13CPlayerObject(m_gauntlets, this);
}
