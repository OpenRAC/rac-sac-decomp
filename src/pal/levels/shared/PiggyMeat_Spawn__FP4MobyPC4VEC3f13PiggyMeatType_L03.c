/* PiggyMeat_Spawn__FP4MobyPC4VEC3f13PiggyMeatType -- 524 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Drops a piece of meat of the given kind out of a moby: sets its scale, start velocity, gravity,
 * height limit and life time. When no moby is free, the active piece nearest to the player is
 * destroyed and the creation is tried once more. Returns the new piece, or 0.
 * The search stores the difference to the player's position on the stack and never reads it back.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
struct Moby;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys;          /* 0x3C */
} MobyType;

typedef struct PiggyMeatState {
    char pad_00[0x30];
    int kind;                       /* 0x30 */
    VEC3 velocity;                  /* 0x34 */
    float gravity;                  /* 0x40 */
    float height;                   /* 0x44 */
} PiggyMeatState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    PiggyMeatState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern const unsigned int D_L03_002D7818[];
extern MobyType *D_L03_00295EB0;
extern PLAYER *g_pActivePlayer;
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int form, const MATRIX4 *matrix, unsigned char flag);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    VEC3 d;

    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

static __inline__ Moby *FindNearestMeat(void)
{
    float best = 1.0e30f;
    Moby *nearest = 0;
    Moby *mobys = D_L03_00295EB0->mobys;
    Moby *end = mobys + D_L03_00295EB0->numMobys;
    Moby *moby;

    for (moby = mobys; moby != end; moby++) {
        if ((moby->flags & 1) && moby->mode != 1) {
            float distance = DistanceSquared((VEC3 *)&moby->matrix.row[3], &g_pActivePlayer->pos);

            if (distance < best) {
                best = distance;
                nearest = moby;
            }
        }
    }
    return nearest;
}

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void InitMeat(Moby *meat, const VEC3 *velocity, float height, int kind)
{
    PiggyMeatState *state;

    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &meat->matrix, 1.5f, 1.5f, 1.5f);
    state = meat->state;
    CopyVec3(&state->velocity, velocity);
    state->height = height + 0.5f;
    state->gravity = 9.8f * (1.0f / 25.0f) * (1.0f / 25.0f);
    state->kind = kind;
    meat->timer = 1500.0f;
    meat->matrix.row[3].y += 0.5f;
}

static __inline__ void FreeMeat(void)
{
    Moby *old = FindNearestMeat();

    if (old != 0)
        MOBY_DestroyMoby__FP4MobybN21(old, 1, 1, 1);
}

Moby *PiggyMeat_Spawn__FP4MobyPC4VEC3f13PiggyMeatType(Moby *parent, const VEC3 *velocity, float height, int kind)
{
    unsigned int form = D_L03_002D7818[kind];
    Moby *meat = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x9E3074E5, form, &parent->matrix, 0);

    if (meat != 0) {
setup:
        InitMeat(meat, velocity, height, kind);
    } else {
        FreeMeat();
        meat = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x9E3074E5, form, &parent->matrix, 0);
        if (meat != 0)
            goto setup;
    }
    return meat;
}
