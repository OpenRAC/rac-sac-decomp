/* FireSnake_AddFire__FPC4VEC3T0 -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the fire of the plasma whip over a flat upright-facing rectangle that starts at a
 * position and reaches along a step of the snake.
 * The height of its center has a zero added to it. The configuration, the volume and the
 * velocity are stored in a local record and read back for the call.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GENPAR_RectangleVolume {
    VEC3 sideA;                             /* 0x00 */
    VEC3 sideB;                             /* 0x0C */
    VEC3 normal;                            /* 0x18 */
    VEC3 center;                            /* 0x24 */
} GENPAR_RectangleVolume;

/* What an emission needs besides its amount. */
typedef struct FireEmission {
    const void *config;                     /* 0x00 */
    const GENPAR_RectangleVolume *volume;   /* 0x04 */
    const VEC3 *velocity;                   /* 0x08 */
} FireEmission;

extern const VEC3 G_UpVector;
extern const VEC3 G_ZeroVector;

extern float sqrtf(float x);
extern const void *PlasmaWhipShared_GetConfig__Fv(void);
extern int PlasmaWhipShared_GetFireSysId__Fv(void);
extern void GENPAR_PlasmaWhipFireEmit__FiPC27GENPAR_PlasmaWhipFireConfigPC22GENPAR_RectangleVolumePC4VEC3iff(int system, const void *config, const GENPAR_RectangleVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void ScaleVec3(VEC3 *out, const VEC3 *in, float scale)
{
    SetVec3(out, in->x * scale, in->y * scale, in->z * scale);
}

static __inline__ void CrossVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    SetVec3(out, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.53674316e-07f)
        return;
    scale = length / sqrtf(lengthSq);
    SetVec3(v, v->x * scale, v->y * scale, v->z * scale);
}

void FireSnake_AddFire__FPC4VEC3T0(const VEC3 *pos, const VEC3 *step)
{
    FireEmission emission;
    GENPAR_RectangleVolume volume;

    emission.config = PlasmaWhipShared_GetConfig__Fv();
    emission.volume = &volume;
    emission.velocity = &G_ZeroVector;
    ScaleVec3(&volume.sideA, step, 0.5f);
    CopyVec3(&volume.normal, &G_UpVector);
    CrossVec3(&volume.sideB, &volume.normal, &volume.sideA);
    SetVec3(&volume.center, pos->x + volume.sideA.x, pos->y + volume.sideA.y + 0.0f, pos->z + volume.sideA.z);
    SetLength(&volume.sideB, 0.25f);
    GENPAR_PlasmaWhipFireEmit__FiPC27GENPAR_PlasmaWhipFireConfigPC22GENPAR_RectangleVolumePC4VEC3iff(PlasmaWhipShared_GetFireSysId__Fv(), emission.config, emission.volume, emission.velocity, 2, 0.0f, 0.0f);
}
