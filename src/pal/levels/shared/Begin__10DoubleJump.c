/* Begin__10DoubleJump -- 200 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the second jump: clears the rocket data, sets the speeds of the jump
 * and its strafe animations.
 */

typedef struct PLAYER {
    char pad_00[0xB0];
    float verticalSpeed;                    /* 0x00B0 */
    char pad_B4[0xA4C];
    float field_B00;                        /* 0x0B00 */
    char pad_B04[0x608];
    float field_110C;                       /* 0x110C */
    float field_1110;                       /* 0x1110 */
    unsigned char field_1114;               /* 0x1114 */
    char pad_1115[0xA7];
    float field_11BC;                       /* 0x11BC */
    char pad_11C0[0x31];
    unsigned char field_11F1;               /* 0x11F1 */
} PLAYER;

typedef struct ClankRocketData {
    int field_00;                           /* 0x00 */
    int field_04;                           /* 0x04 */
    int field_08;                           /* 0x08 */
    int field_0C;                           /* 0x0C */
    int field_10;                           /* 0x10 */
    int field_14;                           /* 0x14 */
} ClankRocketData;

typedef struct DoubleJumpData {
    ClankRocketData rockets;                /* 0x00 */
    int framesLeft;                         /* 0x18 */
} DoubleJumpData;

typedef struct StateMachine {
    char pad_00[0xC];
    DoubleJumpData *data;                   /* 0x0C */
    PLAYER *player;                         /* 0x10 */
} StateMachine;

typedef struct DoubleJump {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[4];
    float timer;                            /* 0x0C */
} DoubleJump;

typedef struct StrafeAnimations StrafeAnimations;

typedef struct LevelId {
    int value;                              /* 0x00 */
} LevelId;

extern LevelId G_levelId;
extern const StrafeAnimations D_L01_002AB4A8;
extern void PLAYER_SetStrafeAnim__FP6PLAYERPC16StrafeAnimations(PLAYER *player, const StrafeAnimations *anims);

void Begin__10DoubleJump(DoubleJump *self)
{
    DoubleJumpData *data = self->machine->data;
    PLAYER *player;

    data->rockets.field_00 = 0;
    data->rockets.field_04 = 0;
    data->rockets.field_08 = 0;
    data->rockets.field_0C = 0;
    data->rockets.field_10 = 0;
    data->rockets.field_14 = 0;
    player = self->machine->player;
    player->verticalSpeed = 0.073f;
    self->timer = 0.0f;
    player->field_B00 = 20.0f;
    player->field_11BC = 0.003f;
    PLAYER_SetStrafeAnim__FP6PLAYERPC16StrafeAnimations(player, &D_L01_002AB4A8);
    data->framesLeft = 4;
    if (G_levelId.value != 30) {
        player->field_1114 = 1;
        player->field_110C = -0.2f;
        player->field_1110 = 0.0f;
    }
    player->field_11F1 = 0;
}
