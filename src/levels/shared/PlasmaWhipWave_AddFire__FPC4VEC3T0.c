/* PlasmaWhipWave_AddFire__FPC4VEC3T0 -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves fire between two points of the wave, on a flat rectangle around the
 * line that joins them.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GENPAR_RectangleVolume {
    VEC3 sideA;                     /* 0x00 */
    VEC3 sideB;                     /* 0x0C */
    VEC3 normal;                    /* 0x18 */
    VEC3 center;                    /* 0x24 */
} GENPAR_RectangleVolume;

typedef struct GENPAR_PlasmaWhipFireConfig GENPAR_PlasmaWhipFireConfig;

typedef struct FireEmitter {
    const GENPAR_PlasmaWhipFireConfig *config; /* 0x00 */
    const GENPAR_RectangleVolume *volume;      /* 0x04 */
    const VEC3 *velocity;                      /* 0x08 */
} FireEmitter;

extern const VEC3 G_UpVector;
extern const VEC3 G_ZeroVector;

extern float sqrtf(float x);
extern const GENPAR_PlasmaWhipFireConfig *PlasmaWhipShared_GetConfig__Fv(void);
extern int PlasmaWhipShared_GetFireSysId__Fv(void);
extern void GENPAR_PlasmaWhipFireEmit__FiPC27GENPAR_PlasmaWhipFireConfigPC22GENPAR_RectangleVolumePC4VEC3iff(int system, const GENPAR_PlasmaWhipFireConfig *config, const GENPAR_RectangleVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Gives a vector a new length, unless it is almost zero. */
static __inline__ void SetLength(VEC3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367432e-07f)) {
        float scale = length / sqrtf(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void EmitFire(const FireEmitter *emitter, int count)
{
    GENPAR_PlasmaWhipFireEmit__FiPC27GENPAR_PlasmaWhipFireConfigPC22GENPAR_RectangleVolumePC4VEC3iff(PlasmaWhipShared_GetFireSysId__Fv(), emitter->config, emitter->volume, emitter->velocity, count, 0.0f, 0.0f);
}

void PlasmaWhipWave_AddFire__FPC4VEC3T0(const VEC3 *from, const VEC3 *to)
{
    FireEmitter emitter;
    GENPAR_RectangleVolume volume;
    VEC3 delta;

    emitter.config = PlasmaWhipShared_GetConfig__Fv();
    emitter.volume = &volume;
    emitter.velocity = &G_ZeroVector;
    Sub(&delta, to, from);
    Scale(&volume.sideA, &delta, 0.5f);
    Add(&volume.center, from, &volume.sideA);
    Copy(&volume.normal, &G_UpVector);
    Cross(&volume.sideB, &volume.normal, &volume.sideA);
    SetLength(&volume.sideB, 0.5f);
    EmitFire(&emitter, 2);
}
