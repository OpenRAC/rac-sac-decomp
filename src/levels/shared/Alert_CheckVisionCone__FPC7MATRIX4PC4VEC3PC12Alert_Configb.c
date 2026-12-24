/* Alert_CheckVisionCone__FPC7MATRIX4PC4VEC3PC12Alert_Configb -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the target lies in the enemy's vision cone, given by a height,
 * a range and an angle on the ground plane. The near cone has its own limits.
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
    VEC4 right;                  /* 0x00 */
    VEC4 up;                     /* 0x10 */
    VEC4 forward;                /* 0x20 */
    VEC4 pos;                    /* 0x30 */
} MATRIX4;

typedef struct Alert_Config {
    float nearCosAngle;          /* 0x00 */
    float nearRange;             /* 0x04 */
    float cosAngle;              /* 0x08 */
    float range;                 /* 0x0C */
    char pad_10[0x0C];
    float eyeOffset;             /* 0x1C */
    float height;                /* 0x20 */
    float touchRadius;           /* 0x24 */
    int (*canSeeHero)();         /* 0x28 */
} Alert_Config;

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

extern float sqrtf(float x);

/* Gives a vector the wanted length; one that is too short stays as it is. */
static __inline__ void SetLength(VEC2 *v, float wanted)
{
    float scale = v->x * v->x + v->y * v->y;

    if (scale < 9.53674316e-07f)
        return;
    scale = wanted / sqrtf(scale);
    v->x = scale * v->x;
    v->y = scale * v->y;
}

static __inline__ void SubtractXZ(VEC2 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ float DistanceSqXZ(const VEC4 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

int Alert_CheckVisionCone__FPC7MATRIX4PC4VEC3PC12Alert_Configb(const MATRIX4 *eye,
                                                               const VEC3 *target,
                                                               const Alert_Config *config,
                                                               int isNear)
{
    float cosAngle = isNear ? config->nearCosAngle : config->cosAngle;
    float range = isNear ? config->nearRange : config->range;
    float rangeSq = range * range;
    VEC2 dir;

    SubtractXZ(&dir, target, &eye->pos);
    SetLength(&dir, 1.0f);

    if (__builtin_fabsf(target->y - eye->pos.y) > config->height)
        return 0;
    if (DistanceSqXZ(&eye->pos, target) >= rangeSq)
        return 0;
    if (dir.x * eye->forward.x + dir.y * eye->forward.z >= cosAngle)
        return 1;
    return 0;
}
