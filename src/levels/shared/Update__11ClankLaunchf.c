/* Update__11ClankLaunchf -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves Clank through a launch: starts the fall animation once the rise is over,
 * turns him along his horizontal velocity, applies gravity and moves him.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

struct Moby;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC3 forward;               /* 0x020 */
    char pad_02C[0x4];
    VEC3 pos;                   /* 0x030 */
    char pad_03C[0x70];
    VEC3 velocity;              /* 0x0AC */
    char pad_0B8[0x50];
    VEC3 direction;             /* 0x108 */
    char pad_114[0x50];
    float field_164;            /* 0x164 */
    char pad_168[0xF8];
    struct Moby *moby;          /* 0x260 */
    unsigned int flags;         /* 0x264 */
    char pad_268[0x154];
    int anim;                   /* 0x3BC */
    char pad_3C0[0xE31];
    unsigned char fallState;    /* 0x11F1 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;             /* 0x10 */
} StateMachine;

typedef struct ClankLaunch {
    char pad_00[0x4];
    StateMachine *machine;      /* 0x04 */
} ClankLaunch;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void PLAYER_SlerpForwardGainDamp__FP6PLAYER(PLAYER *player);
extern int CLANK_GetFallState__FP5CLANKf(PLAYER *player, float height);
extern float sqrtf(float x);

/* Scales a vector to length one; a vector near zero becomes the fallback. */
static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        v->x = fallback->x;
        v->y = fallback->y;
        v->z = fallback->z;
        return;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

static __inline__ void CopyXZ(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *delta)
{
    v->x += delta->x;
    v->y += delta->y;
    v->z += delta->z;
}

void Update__11ClankLaunchf(ClankLaunch *self, float deltaTime)
{
    PLAYER *player = self->machine->player;

    if (player->anim == 3) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1) || player->velocity.y < 0.0f) {
            player->anim = 4;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 4, 0.15f, 0, 1, 0.0f);
        }
    }
    player->flags |= 0x20;
    CopyXZ(&player->direction, &player->velocity);
    player->direction.y = 0.0f;
    NormalizeOr(&player->direction, &player->forward);
    player->field_164 = 1.0f;
    PLAYER_SlerpForwardGainDamp__FP6PLAYER(player);
    player->velocity.y -= 0.0062f;
    if (player->velocity.y < -0.23f) {
        player->velocity.y = -0.23f;
    }
    AddTo(&player->pos, &player->velocity);
    player->fallState = CLANK_GetFallState__FP5CLANKf(player, 0.0f);
}
