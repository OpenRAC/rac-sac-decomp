/* OperaLever_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pulls the lever when it is hit for the first time: it turns around when the
 * source of the hit stands behind it, starts its animation and plays its sound.
 * The handle that the sound call returns is not used.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x2A];
    float timer;                    /* 0x70 */
} Moby;

extern float sqrtf(float x);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos,
    float volume, float pitch, int flag, float f2, float f3, float f4);

/* Gives a vector a new length on the ground plane, unless it is almost zero, and
 * returns the length it had. The local scale holds the squared length first. */
static __inline__ float SetLength(VEC2 *v, float newLength)
{
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367432e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = newLength / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

static __inline__ float Normalize(VEC2 *v)
{
    return SetLength(v, 1.0f);
}

/* The flat product of a flat vector and a direction. */
static __inline__ float DotFlat(const VEC2 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->z;
}

/* Turns a direction around on the ground plane. */
static __inline__ void Reverse(VEC4 *v)
{
    v->x = -v->x;
    v->z = -v->z;
}

static __inline__ void SetMode(Moby *self, int mode)
{
    self->timer = 0.0f;
    self->mode = mode;
}

int OperaLever_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type,
    int strength, const VEC4 *position, const VEC4 *direction, Moby *source)
{
    const VEC3 *pos;

    if (self->mode != 0) {
        return 0;
    }
    pos = &self->pos;

    if (source != 0) {
        VEC2 toSource;

        toSource.x = source->pos.x - pos->x;
        toSource.y = source->pos.z - pos->z;
        Normalize(&toSource);
        if (DotFlat(&toSource, &self->forward) < 0.0f) {
            Reverse(&self->forward);
            Reverse(&self->right);
        }
    }
    MOBY_SnapMobyAnim__FP4MobyUif(self, 1, 4.0f / 3.0f);
    SetMode(self, 1);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x9B8157D4, pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    return 0;
}
