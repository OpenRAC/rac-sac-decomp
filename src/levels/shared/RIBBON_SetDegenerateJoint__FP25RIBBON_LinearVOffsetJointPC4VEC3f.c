/* RIBBON_SetDegenerateJoint__FP25RIBBON_LinearVOffsetJointPC4VEC3f -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places a ribbon joint at a point and a time with no offset, so that the
 * ribbon collapses to that point.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct RIBBON_LinearVOffsetJoint {
    float time;                             /* 0x00 */
    VEC3 position;                          /* 0x04 */
    VEC3 offset;                            /* 0x10 */
    float unk_1C;                           /* 0x1C */
} RIBBON_LinearVOffsetJoint;

extern VEC3 G_ZeroVector;

static __inline__ void CopyVec3(VEC3 *to, const VEC3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

void RIBBON_SetDegenerateJoint__FP25RIBBON_LinearVOffsetJointPC4VEC3f(RIBBON_LinearVOffsetJoint *joint, const VEC3 *position, float time)
{
    joint->time = time;
    CopyVec3(&joint->position, position);
    CopyVec3(&joint->offset, &G_ZeroVector);
    joint->unk_1C = 0.0f;
}
