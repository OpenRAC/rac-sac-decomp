/* Update__19ClankSuperKickBlastf -- 672 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the ground blast of Clank's super kick: pushes him back at the start of
 * the animation, then lets the stick steer him slowly, keeps him on the ground
 * and applies gravity.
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

/* Sixteen bytes copied as a block, with no alignment promised. */
typedef struct __attribute__((packed)) Block16 {
    long long lo;                   /* 0x00 */
    long long hi;                   /* 0x08 */
} Block16;

typedef union Direction {
    VEC4 v;
    Block16 block;
} Direction;

typedef struct Moby Moby;
struct PLR_FALL_STATUS;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC4 forward;                   /* 0x020 */
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x44];
    Direction stickDir;             /* 0x080 */
    float stickAmount;              /* 0x090 */
    char pad_094[0x1C];
    float fallSpeed;                /* 0x0B0 */
    char pad_0B4[0x54];
    VEC4 moveDir;                   /* 0x108 */
    char pad_118[0x20];
    float moveSpeed;                /* 0x138 */
    char pad_13C[0x28];
    float controlStrength;          /* 0x164 */
    char pad_168[8];
    VEC3 lastPos;                   /* 0x170 */
    char pad_17C[0x5C];
    float height;                   /* 0x1D8 */
    char pad_1DC[0x84];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x158];
    int anim;                       /* 0x3BC */
} PLAYER;

typedef struct CLANK {
    PLAYER player;                  /* 0x0000 */
    char pad_3C0[0xE31];
    unsigned char fallState;        /* 0x11F1 */
} CLANK;

typedef struct StateMachine {
    char pad_00[0x10];
    CLANK *clank;                   /* 0x10 */
} StateMachine;

typedef struct ClankSuperKickBlast {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} ClankSuperKickBlast;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern float sqrtf(float x);
extern void PLAYER_GainDampControlDirStr__FP6PLAYER(PLAYER *player);
extern void PLAYER_UpdateMovement__FP6PLAYER(PLAYER *player);
extern int PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
    PLAYER *player, float *ground, float top, float depth, float *slope,
    struct PLR_FALL_STATUS *status, VEC3 *normal);
extern int CLANK_GetFallState__FP5CLANKf(CLANK *clank, float height);

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ int Normalize(VEC4 *out, const VEC4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (square < 9.5367431640625e-07f)
        return 0;
    inv = 1.0f / sqrtf(square);
    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
    return 1;
}

void Update__19ClankSuperKickBlastf(ClankSuperKickBlast *self, float dt)
{
    CLANK *clank = self->machine->clank;
    PLAYER *player = &clank->player;
    float ground;

    if (player->anim == 0x70 && MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
        player->anim = 4;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 4, 0.15f, 0, 1, 0.0f);
    }

    if (player->anim == 0x70 && MOBY_GetMobyAnimTime__FPC4Moby(player->moby) <= 1.0f / 6.0f) {
        player->moveSpeed = -0.15f;
        CopyVec4(&player->moveDir, &player->forward);
    } else {
        Direction dir;

        player->moveSpeed = player->controlStrength * 0.08f;
        dir.block = player->stickDir.block;
        player->controlStrength = player->stickAmount;
        if (player->controlStrength != 0.0f) {
            dir.v.y = 0.0f;
            Normalize(&player->moveDir, &dir.v);
        } else {
            CopyVec4(&player->moveDir, &player->forward);
        }
    }

    PLAYER_GainDampControlDirStr__FP6PLAYER(player);
    PLAYER_UpdateMovement__FP6PLAYER(player);

    if (PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
            player, &ground, player->pos.y - player->height + 0.5f, 0.7f, 0, 0, 0)) {
        player->pos.x = player->lastPos.x;
        player->pos.z = player->lastPos.z;
    }

    player->fallSpeed -= 0.0062f;
    if (player->fallSpeed < -0.23f)
        player->fallSpeed = -0.23f;

    clank->fallState = CLANK_GetFallState__FP5CLANKf(clank, 0.0f);
}
