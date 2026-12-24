/* PlasmaWhip_RadicalEffects__FP4Moby -- 588 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves fire along the whip, one flat rectangle for each stretch between two
 * points of its line. The copy of the forward axis is never read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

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

typedef struct LinePoint {
    VEC3 pos;                       /* 0x00 */
    char pad_0C[0xC];
} LinePoint;

typedef struct WhipState {
    char pad_000[0x68];
    VEC3 tip;                       /* 0x068 */
    LinePoint points[18];           /* 0x074 */
} WhipState;

typedef struct Moby {
    char pad_00[0x58];
    WhipState *state;               /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern const VEC4 G_AtVector;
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

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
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

void PlasmaWhip_RadicalEffects__FP4Moby(Moby *self)
{
    WhipState *state = self->state;
    FireEmitter emitter;
    GENPAR_RectangleVolume volume;
    VEC4 forward;
    VEC3 last;
    unsigned int i = 0;

    emitter.config = PlasmaWhipShared_GetConfig__Fv();
    emitter.volume = &volume;
    emitter.velocity = &G_ZeroVector;
    Copy4(&forward, &G_AtVector);
    Copy(&last, &state->tip);
    do {
        Sub(&volume.sideA, &state->points[i].pos, &last);
        Scale(&volume.sideA, &volume.sideA, 0.5f);
        Add(&volume.center, &last, &volume.sideA);
        Copy(&volume.normal, &G_UpVector);
        Cross(&volume.sideB, &volume.normal, &volume.sideA);
        volume.center.y += 0.1f;
        SetLength(&volume.sideB, 0.25f);
        EmitFire(&emitter, 2);
        Copy(&last, &state->points[i].pos);
        i++;
    } while (i < 18);
}
