/* Lvl02Sign_GetCollisionMotionBound__FP4VEC3T0PC4Moby -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bounds the motion of the falling sign: the box holds its collision center and
 * the point where the center lies once the sign has come down along its axis.
 * The local copy of the matrix is never read, the retail makes it all the same.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

extern int MOBY_GetCollisionCenter__FP4VEC3PC4Moby(VEC4 *center, const Moby *moby);
extern void MergeAABBWithPoint__FP4VEC3T0PC4VEC3(VEC4 *min, VEC4 *max, const VEC4 *point);

static __inline__ void SetMatrix(MATRIX4 *m, float fx, float fy, float fz, float fw, float rx, float ry, float rz, float rw, float ux, float uy, float uz, float uw, float px, float py, float pz, float pw)
{
    m->forward.x = fx;
    m->forward.y = fy;
    m->forward.z = fz;
    m->forward.w = fw;
    m->right.x = rx;
    m->right.y = ry;
    m->right.z = rz;
    m->right.w = rw;
    m->up.x = ux;
    m->up.y = uy;
    m->up.z = uz;
    m->up.w = uw;
    m->pos.x = px;
    m->pos.y = py;
    m->pos.z = pz;
    m->pos.w = pw;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    SetMatrix(out, in->forward.x, in->forward.y, in->forward.z, in->forward.w, in->right.x, in->right.y, in->right.z, in->right.w, in->up.x, in->up.y, in->up.z, in->up.w, in->pos.x, in->pos.y, in->pos.z, in->pos.w);
}

static __inline__ void CopyVector(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *base, const VEC4 *axis, float scale)
{
    out->x = base->x + axis->x * scale;
    out->y = base->y + axis->y * scale;
    out->z = base->z + axis->z * scale;
}

int Lvl02Sign_GetCollisionMotionBound__FP4VEC3T0PC4Moby(VEC4 *min, VEC4 *max, const Moby *self)
{
    MATRIX4 matrix;
    VEC4 center;
    VEC4 fallen;

    CopyMatrix(&matrix, &self->matrix);
    if (MOBY_GetCollisionCenter__FP4VEC3PC4Moby(&center, self)) {
        CopyVector(min, &center);
        CopyVector(max, &center);
        AddScaled(&fallen, &self->matrix.pos, &self->matrix.forward, center.y - self->matrix.pos.y);
        MergeAABBWithPoint__FP4VEC3T0PC4VEC3(min, max, &fallen);
        return 1;
    }
    return 0;
}
