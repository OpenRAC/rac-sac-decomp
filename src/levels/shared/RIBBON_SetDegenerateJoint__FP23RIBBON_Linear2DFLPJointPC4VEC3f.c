/* RIBBON_SetDegenerateJoint__FP23RIBBON_Linear2DFLPJointPC4VEC3f -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a ribbon joint from a position and the time, with zero tangent and
 * normal vectors and zero offset and width.
 *
 * Adapted from rac-sac-decomp src/levels/shared/RIBBON_SetJoint__FP23RIBBON_Linear2DFLPJointPC23RIBBON_Linear2DFLPPointfPC23RIBBON_Linear2DSettings.c.
 */

struct Vec3 {
    float x, y, z;
};

struct Joint {
    float time;                 /* 0x00 */
    struct Vec3 position;       /* 0x04 */
    struct Vec3 tangent;        /* 0x10 */
    struct Vec3 normal;         /* 0x1C */
    float offset;               /* 0x28 */
    float width;                /* 0x2C */
};

extern struct Vec3 G_ZeroVector;

static __inline__ void CopyVec3(struct Vec3 *out, const struct Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void RIBBON_SetDegenerateJoint__FP23RIBBON_Linear2DFLPJointPC4VEC3f(struct Joint *joint, const struct Vec3 *point, float time)
{
    joint->time = time;
    CopyVec3(&joint->position, point);
    CopyVec3(&joint->tangent, &G_ZeroVector);
    CopyVec3(&joint->normal, &G_ZeroVector);
    joint->offset = 0.0f;
    joint->width = 0.0f;
}
