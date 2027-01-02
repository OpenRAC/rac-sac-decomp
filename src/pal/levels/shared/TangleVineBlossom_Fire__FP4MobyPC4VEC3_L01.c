/* TangleVineBlossom_Fire__FP4MobyPC4VEC3 -- 632 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Throws the blossom so that it lands on a point, adding the speed of the player.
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

typedef struct BlossomConfig {
    char pad_00[0x10];
    float gravity;                  /* 0x10 */
    float speed;                    /* 0x14 */
} BlossomConfig;

typedef struct PLAYER {
    char pad_000[0x3A8];
    VEC3 velocity;                  /* 0x3A8 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern const BlossomConfig G_tangleVineBlossomConfig;
extern const BlossomConfig G_tangleVineBlossomConfigFP;
extern float sqrtf(float x);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *other)
{
    v->x += other->x;
    v->y += other->y;
    v->z += other->z;
}

static __inline__ void ScaleXZ(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->z = scale * in->z;
}

static __inline__ void MultiplyXZ(VEC3 *v, float scale)
{
    v->x *= scale;
    v->z *= scale;
}

/* Makes the horizontal part of a vector one unit long and returns the length it had.
 * The factor holds the squared length first. */
static __inline__ float NormalizeXZ(VEC3 *v)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 9.5367431640625e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = 1.0f / length;
    ScaleXZ(v, v, scale);
    return length;
}

void TangleVineBlossom_Fire__FP4MobyPC4VEC3(Moby *self, const VEC3 *target)
{
    PLAYER *player = g_pActivePlayer.player;
    BlossomState *state = self->state;
    const BlossomConfig *config;
    float distance;
    float time;

    if ((unsigned char)FIRSTPERSON_IsActive__FP6PLAYER(player)) {
        config = &G_tangleVineBlossomConfigFP;
    } else {
        config = &G_tangleVineBlossomConfig;
    }
    Subtract(&state->velocity, target, &self->matrix.pos);
    distance = NormalizeXZ(&state->velocity);
    MultiplyXZ(&state->velocity, config->speed);
    time = distance / config->speed;
    if ((unsigned char)FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer.player)) {
        state->velocity.y += 0.75f;
    }
    state->velocity.y = state->velocity.y / time + config->gravity * 0.5f * time;
    state->velocity.y -= config->gravity * 0.5f;
    Add(&state->carriedVelocity, &player->velocity);
    state->scale = 1.0f;
    state->scaleSpeed = 4.0f / time;
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 1.0f, 1.0f, 1.0f);
    self->mode = 1;
    self->timer = 250.0f;
    state->unk_38 = 0;
    state->unk_3C = 0;
}
