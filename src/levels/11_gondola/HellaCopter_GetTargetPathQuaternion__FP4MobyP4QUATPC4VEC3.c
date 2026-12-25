/* HellaCopter_GetTargetPathQuaternion__FP4MobyP4QUATPC4VEC3 -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the orientation that makes the helicopter face a point of its path.
 * When it is already there, it keeps its present forward direction.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct QUAT {
    float x;
    float y;
    float z;
    float w;
} QUAT;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
} Moby;

extern float sqrtf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(QUAT *out, const MATRIX3 *m);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSq < 9.5367431640625e-07f) {
        Copy(v, fallback);
    } else {
        float inv = 1.0f / sqrtf(lengthSq);

        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    }
}

void HellaCopter_GetTargetPathQuaternion__FP4MobyP4QUATPC4VEC3(Moby *self, QUAT *out,
                                                             const VEC3 *target)
{
    MATRIX3 basis;

    Sub(&basis.row[2], target, &self->pos);
    NormalizeOr(&basis.row[2], &self->forward);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&basis.row[0], &basis.row[1], &basis.row[2]);
    Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(out, &basis);
}
