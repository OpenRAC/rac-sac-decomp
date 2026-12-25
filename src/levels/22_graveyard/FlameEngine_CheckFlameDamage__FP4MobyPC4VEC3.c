/* FlameEngine_CheckFlameDamage__FP4MobyPC4VEC3 -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hurts the player when the point given is within two engine heights of him,
 * seen from above, and pushes him away from it. The direction's w is passed on
 * unset, and the result of the damage call is not used.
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
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    struct FlameEngineParams *params;   /* 0x54 */
    struct FlameEngineState *state; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
    char pad_76[0xA];
} Moby;

typedef struct FlameEngineState {
    char pad_00[8];
    float height;                   /* 0x08 */
} FlameEngineState;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x268];
    unsigned int stats;             /* 0x2A4 */
    char pad_2A8[0x20];
    VEC3 push;                      /* 0x2C8 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern float sqrtf(float x);
extern int ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(unsigned int target, unsigned int source,
                                                          unsigned int attack, VEC4 *pos,
                                                          VEC4 *direction, Moby *attacker);

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void SubtractXZ(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
    out->y = 0.0f;
}

static __inline__ void AddScaledXZ(VEC3 *out, const VEC4 *in, float s)
{
    out->x += in->x * s;
    out->z += in->z * s;
}

/* Gives a horizontal vector the length wanted and returns the length it had. */
static __inline__ float SetLengthXZ(VEC4 *v, float wanted)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 9.5367431640625e-07f)
        return 0.0f;
    length = sqrtf(scale);
    scale = wanted / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

void FlameEngine_CheckFlameDamage__FP4MobyPC4VEC3(Moby *self, const VEC3 *point)
{
    FlameEngineState *state = self->state;
    float reach = state->height * 2.0f;
    VEC4 direction;
    float distance;
    float force;

    if (DistanceSquaredXZ(point, &g_pActivePlayer.player->pos) <= reach * reach) {
        SubtractXZ(&direction, &g_pActivePlayer.player->pos, point);
        distance = SetLengthXZ(&direction, 1.0f);
        ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(g_pActivePlayer.player->stats, 0x152C6360,
                                                       0xBC44B9FA, &self->matrix.row[3],
                                                       &direction, self);
        force = state->height * 2.5f - distance;
        AddScaledXZ(&g_pActivePlayer.player->push, &direction, force);
    }
}
