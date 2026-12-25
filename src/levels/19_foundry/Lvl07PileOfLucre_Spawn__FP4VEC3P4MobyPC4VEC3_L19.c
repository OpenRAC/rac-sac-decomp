/* Lvl07PileOfLucre_Spawn__FP4VEC3P4MobyPC4VEC3 -- 876 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a pile of lucre with a random heading, records the moby that carries it
 * and scatters ten bolts of two kinds around it.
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

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    unsigned int unk_68;            /* 0x68 */
    char pad_6C[0xC];
    unsigned char frame;            /* 0x78 */
} Moby;

typedef struct PileOfLucreState {
    char pad_00[0x18];
    Moby *carrier;                  /* 0x18 */
    VEC3 travel;                    /* 0x1C */
    float lastFrame;                /* 0x28 */
    float travelled;                /* 0x2C */
} PileOfLucreState;

extern const VEC3 G_UpVector;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int form);
extern void BOLTACTOR_EmitResting__F16BOLTACTOR_FormIDPC4VEC3PC4Moby(int form, const VEC3 *pos, const Moby *moby);

static __inline__ float RandFloat(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    Set(out, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

/* Sets a direction on the ground plane with a random heading. */
static __inline__ void RandomHeading(VEC3 *out)
{
    float angle = RandFloat() * 2.0f * 3.14159265f;

    out->x = cosf(angle);
    out->z = sinf(angle);
    out->y = 0.0f;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    Set(out, a->x + b->x * scale, a->y + b->y * scale, a->z + b->z * scale);
}

Moby *Lvl07PileOfLucre_Spawn__FP4VEC3P4MobyPC4VEC3(VEC3 *position, Moby *carrier, const VEC3 *travel)
{
    MATRIX4 matrix;
    Moby *moby;

    RandomHeading((VEC3 *)&matrix.forward);
    Copy((VEC3 *)&matrix.up, &G_UpVector);
    Cross((VEC3 *)&matrix.right, (VEC3 *)&matrix.up, (VEC3 *)&matrix.forward);
    Copy((VEC3 *)&matrix.pos, position);
    matrix.right.w = 0.0f;
    matrix.up.w = 0.0f;
    matrix.forward.w = 0.0f;
    matrix.pos.w = 1.0f;
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x70BFD862, 0x70BFD862, &matrix, 0);
    if (moby != 0) {
        PileOfLucreState *state = moby->state;
        int total = 10;
        unsigned int count;
        unsigned int rest;
        VEC3 pos;

        state->carrier = carrier;
        state->lastFrame = carrier->frame;
        state->travelled = 0.0f;
        Copy(&state->travel, travel);
        moby->unk_68 = 0xFFFFFF;
        moby->flags |= 0x40;
        count = rand() % total;
        rest = total - count;
        {
            unsigned int i;

            for (i = 0; i < count; i++) {
                RandomHeading(&pos);
                AddScaled(&pos, (VEC3 *)&matrix.pos, &pos, RandFloat() * 0.25f + 0.25f);
                BOLTACTOR_EmitResting__F16BOLTACTOR_FormIDPC4VEC3PC4Moby(0, &pos, moby);
            }
        }
        {
            unsigned int i;

            for (i = 0; i < rest; i++) {
                RandomHeading(&pos);
                AddScaled(&pos, (VEC3 *)&matrix.pos, &pos, RandFloat() * 0.25f + 0.25f);
                BOLTACTOR_EmitResting__F16BOLTACTOR_FormIDPC4VEC3PC4Moby(1, &pos, moby);
            }
        }
    }
    return moby;
}
