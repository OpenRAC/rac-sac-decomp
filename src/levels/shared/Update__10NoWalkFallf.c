/* Update__10NoWalkFallf -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the falling player along the direction kept by the state, levelled and made
 * unit length, with the strafe spring in place of the movement spring where needed;
 * then applies gravity up to the terminal speed and reads the fall state.
 * The result of PLAYER_SlerpForwardGainDamp is dropped.
 */

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct SPRING_V4 {
    VEC4 value;                             /* 0x00 */
    VEC4 target;                            /* 0x10 */
    char pad_20[0x1C];
} SPRING_V4;

typedef struct EasedValue {
    float value;                            /* 0x00 */
    float target;                           /* 0x04 */
    float speed;                            /* 0x08 */
    float acceleration;                     /* 0x0C */
    float deceleration;                     /* 0x10 */
    float maxSpeed;                         /* 0x14 */
} EasedValue;

typedef struct PLAYER {
    char pad_000[0xB0];
    float fallSpeed;                        /* 0x00B0 */
    char pad_0B4[0x44];
    SPRING_V4 movement;                     /* 0x00F8 */
    EasedValue moveSpeed;                   /* 0x0134 */
    char pad_14C[0x18];
    float controlStrength;                  /* 0x0164 */
    char pad_168[0x254];
    int strafeAnim;                         /* 0x03BC */
    char pad_3C0[0xDFC];
    float lift;                             /* 0x11BC */
    char pad_11C0[0x31];
    unsigned char fallState;                /* 0x11F1 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                         /* 0x10 */
} StateMachine;

typedef struct NoWalkFall {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x4];
    VEC4 direction;                         /* 0x0C */
} NoWalkFall;

typedef struct StrafeAnimations {
    int first;                              /* 0x00 */
} StrafeAnimations;

extern const StrafeAnimations D_L01_002AB4B8;
extern float sqrtf(float x);
extern int PLAYER_StrafeFallBeforeMovement__FP6PLAYERP9SPRING_V4b(PLAYER *player, SPRING_V4 *saved, int checkCamera);
extern void PLAYER_StrafeFallRestoreSpring__FP6PLAYERP9SPRING_V4(PLAYER *player, SPRING_V4 *saved);
extern void PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(PLAYER *player, VEC4 *direction, float speed);
extern float PLAYER_SlerpForwardGainDamp__FP6PLAYER(PLAYER *player);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed, float acceleration, float deceleration, float maxSpeed);
extern int CLANK_GetFallState__FP5CLANKf(PLAYER *player, float distance);

static __inline__ void Normalize(VEC4 *out, const VEC4 *in)
{
    float len2 = in->x * in->x + in->y * in->y + in->z * in->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
}

void Update__10NoWalkFallf(NoWalkFall *self, float deltaTime)
{
    PLAYER *player = self->machine->player;
    SPRING_V4 saved;
    int swapped;

    swapped = PLAYER_StrafeFallBeforeMovement__FP6PLAYERP9SPRING_V4b(player, &saved, player->strafeAnim == D_L01_002AB4B8.first);
    self->direction.y = 0.0f;
    Normalize(&player->movement.target, &self->direction);
    player->movement.target.w = 0.0f;
    player->moveSpeed.target = 0.08f;
    GU_AccelDescelFrameCorrect__FPffT0fff(&player->moveSpeed.value, player->moveSpeed.target, &player->moveSpeed.speed,
        player->moveSpeed.acceleration, player->moveSpeed.deceleration, player->moveSpeed.maxSpeed);
    PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(player, &player->movement.target, player->moveSpeed.value);
    if (swapped) {
        PLAYER_StrafeFallRestoreSpring__FP6PLAYERP9SPRING_V4(player, &saved);
    }
    player->controlStrength = 1.0f;
    PLAYER_SlerpForwardGainDamp__FP6PLAYER(player);
    player->fallSpeed -= 0.0062f - player->lift;
    if (player->fallSpeed < -0.23f) {
        player->fallSpeed = -0.23f;
    }
    player->fallState = CLANK_GetFallState__FP5CLANKf(player, 0.0f);
}
