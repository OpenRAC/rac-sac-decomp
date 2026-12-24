/* PostMovement__10StrafeBack -- 452 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Undoes a step off a ledge, restores the player's facing spring, plays the
 * strafe animation that fits the speed (or the idle one) and turns the
 * player to face along the camera direction. As in the retail code, the y
 * component of the direction is stored and then overwritten with zero, and
 * its w component is cleared twice.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct SPRING_V4 {
    VEC4 pos;                   /* 0x00 */
    VEC4 target;                /* 0x10 */
    VEC4 velocity;              /* 0x20 */
    float params[3];            /* 0x30 */
} SPRING_V4;

typedef struct StrafeBackData {
    VEC4 startPos;              /* 0x00 */
    SPRING_V4 forward;          /* 0x10 */
} StrafeBackData;

typedef struct AnimState {
    char pad_00[0x10];
    float rate;                 /* 0x10 */
} AnimState;

typedef struct Moby {
    char pad_00[0x48];
    AnimState *anim;            /* 0x48 */
} Moby;

typedef struct PLAYER {
    char pad_000[0xBC];
    SPRING_V4 travel;           /* 0x0BC */
    SPRING_V4 forward;          /* 0x0F8 */
    char pad_134[0x164 - 0x134];
    float unk_164;              /* 0x164 */
    char pad_168[0x260 - 0x168];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x3BC - 0x264];
    unsigned int anim;          /* 0x3BC */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0xC];
    StrafeBackData *data;       /* 0x0C */
    PLAYER *player;             /* 0x10 */
} StateMachine;

typedef struct StrafeBackConfig {
    int unk_00;
    float unk_04;               /* 0x04 */
    unsigned int idleAnim;      /* 0x08 */
    char pad_0C[0x20 - 0x0C];
    float unk_20;               /* 0x20 */
} StrafeBackConfig;

typedef struct StrafeBack {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
    char pad_08[0x0C - 0x08];
    StrafeBackConfig *config;   /* 0x0C */
} StrafeBack;

extern unsigned char g_cam_HasBeenUpdated;
extern float g_cam_worldMat[4][4];
extern float sqrtf(float x);
extern void PreventWalkoff__10StrafeBack(StrafeBack *self);
extern void GU_CopySpring_V4__FP9SPRING_V4T0b(SPRING_V4 *dst, SPRING_V4 *src, int copyAll);
extern int PLAYER_FindAppropriateGroundAnim__FP6PLAYERPC19PLAYER_GROUND_MOVESffi(
    PLAYER *player, const void *moves, float a, float b, int c);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(
    Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void PLAYER_SlerpForwardGainDamp__FP6PLAYER(PLAYER *player);

static __inline__ float *GetCameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return g_cam_worldMat[0];
    }
    return 0;
}

static __inline__ void SetDirection(VEC4 *out, const float *in)
{
    out->x = in[0];
    out->y = in[1];
    out->z = in[2];
    out->w = 0.0f;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        scale = 1.0f / sqrtf(lengthSq);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

void PostMovement__10StrafeBack(StrafeBack *self)
{
    PLAYER *player = self->machine->player;
    StrafeBackData *data = self->machine->data;
    SPRING_V4 *forward = &player->forward;

    PreventWalkoff__10StrafeBack(self);
    GU_CopySpring_V4__FP9SPRING_V4T0b(&player->travel, forward, 0);
    GU_CopySpring_V4__FP9SPRING_V4T0b(forward, &data->forward, 0);
    if (!PLAYER_FindAppropriateGroundAnim__FP6PLAYERPC19PLAYER_GROUND_MOVESffi(
            player, self->config, self->config->unk_20, self->config->unk_04, 1)) {
        player->anim = self->config->idleAnim;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, player->anim, 0.2f, 0, 1, 0.0f);
        player->moby->anim->rate = 1.0f;
    }
    SetDirection(&forward->target, GetCameraMatrix() + 8);
    forward->target.y = 0.0f;
    Normalize(&forward->target);
    forward->target.w = 0.0f;
    player->unk_164 = 1.0f;
    PLAYER_SlerpForwardGainDamp__FP6PLAYER(player);
}
