/* TangleVineBlossom_Init__FP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the state of the blossom and gives it a static mover.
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

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next; /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct MoverMoby {
    char pad_00[0x70];
} MoverMoby;

typedef struct BlossomState {
    WorldGridTransientLink link;    /* 0x00 */
    VEC3 velocity;                  /* 0x18 */
    VEC3 carriedVelocity;           /* 0x24 */
    float scale;                    /* 0x30 */
    float scaleSpeed;               /* 0x34 */
    int unk_38;                     /* 0x38 */
    int unk_3C;                     /* 0x3C */
    struct AudioEvent *audio;       /* 0x40 */
    MoverMoby mover;                /* 0x44 */
    float wiltEmission;             /* 0xB4 */
    float idleEmission;             /* 0xB8 */
} BlossomState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    struct BlossomState *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

struct MoverMobyConfig;

extern const struct MoverMobyConfig G_moverMoby_defaultStaticMoverConfig;
extern void MOVERMOBY_Init__FP4MobyP9MoverMobyPC15MoverMobyConfig(
    Moby *moby, MoverMoby *mover, const struct MoverMobyConfig *config);

static __inline__ void InitLink(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

int TangleVineBlossom_Init__FP4Moby(Moby *self)
{
    BlossomState *state = self->state;

    self->flags |= 0x800000;
    InitLink(&state->link, self);
    state->audio = 0;
    state->wiltEmission = 0.0f;
    state->idleEmission = 0.0f;
    Set(&state->carriedVelocity, 0.0f, 0.0f, 0.0f);
    MOVERMOBY_Init__FP4MobyP9MoverMobyPC15MoverMobyConfig(
        self, &state->mover, &G_moverMoby_defaultStaticMoverConfig);
    return 1;
}
