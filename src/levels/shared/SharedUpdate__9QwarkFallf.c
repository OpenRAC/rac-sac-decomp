/* SharedUpdate__9QwarkFallf -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Common part of the falling states: strafes with the speed of the last frame, moves the
 * player and adds gravity to his fall speed down to a limit.
 */

typedef struct SPRING_V4 { float data[16]; } SPRING_V4;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct QWARK {
    char pad_000[0x80];
    VEC4 moveDir;                           /* 0x080 */
    float moveAmount;                       /* 0x090 */
    char pad_094[0x1C];
    float fallSpeed;                        /* 0x0B0 */
    char pad_0B4[0x54];
    VEC4 wantedDir;                         /* 0x108 */
    char pad_118[0x20];
    float speedTarget;                      /* 0x138 */
    char pad_13C[0x28];
    float stick;                            /* 0x164 */
    char pad_168[0xFC];
    unsigned int flags;                     /* 0x264 */
    char pad_268[0x84C];
    float gravityMod;                       /* 0xAB4 */
} QWARK;


typedef struct QwarkStates {
    char pad_00[0x10];
    struct QWARK *player;                   /* 0x10 */
} QwarkStates;

typedef struct QwarkFall {
    int unk_00;
    QwarkStates *states;                    /* 0x04 */
} QwarkFall;

extern int PLAYER_StrafeFallBeforeMovement__FP6PLAYERP9SPRING_V4b(QWARK *player, SPRING_V4 *saved, int strafe);
extern void QWARK_UpdateControlsNormal_Analog__FP5QWARK(QWARK *player);
extern void PLAYER_UpdateMovement__FP6PLAYER(QWARK *player);
extern void PLAYER_StrafeFallRestoreSpring__FP6PLAYERP9SPRING_V4(QWARK *player, SPRING_V4 *saved);

static __inline__ void SetVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void SharedUpdate__9QwarkFallf(QwarkFall *self, float time)
{
    VEC4 dir;
    SPRING_V4 saved;
    int restore;
    float gravity;
    QWARK *player = self->states->player;

    gravity = 0.016f - player->gravityMod;
    player->flags |= 0x20;
    dir = player->moveDir;
    player->stick = player->moveAmount;
    SetVec4(&player->wantedDir, &dir);
    restore = PLAYER_StrafeFallBeforeMovement__FP6PLAYERP9SPRING_V4b(player, &saved, 1);
    QWARK_UpdateControlsNormal_Analog__FP5QWARK(player);
    PLAYER_UpdateMovement__FP6PLAYER(player);
    if (restore) {
        PLAYER_StrafeFallRestoreSpring__FP6PLAYERP9SPRING_V4(player, &saved);
    }
    player->speedTarget = player->stick * 0.16f;
    player->fallSpeed -= gravity;
    if (player->fallSpeed < -1.48f) {
        player->fallSpeed = -1.48f;
    }
}
