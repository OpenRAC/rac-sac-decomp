/* RIBBON_SetDegenerateJoint__FP18RIBBON_LinearJointPC4VEC3f -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places a ribbon joint at a point and a time with no tangent and no width, so that the
 * ribbon collapses to that point.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct RIBBON_LinearJoint {
    float time;                             /* 0x00 */
    VEC3 position;                          /* 0x04 */
    VEC3 tangent;                           /* 0x10 */
    float width;                            /* 0x1C */
    float offset;                           /* 0x20 */
} RIBBON_LinearJoint;

extern VEC3 G_ZeroVector;

static __inline__ void CopyVec3(VEC3 *to, const VEC3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

void RIBBON_SetDegenerateJoint__FP18RIBBON_LinearJointPC4VEC3f(RIBBON_LinearJoint *joint, const VEC3 *position, float time)
{
    joint->time = time;
    CopyVec3(&joint->position, position);
    CopyVec3(&joint->tangent, &G_ZeroVector);
    joint->width = 0.0f;
    joint->offset = 0.0f;
}
