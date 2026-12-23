/* PostAnimCallback__10DoubleJumpP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the rocket flames of the backpack during the first frames of the jump.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct Moby;

typedef struct PLAYER {
    char pad_00[0x180];
    VEC4 field_180;                         /* 0x180 */
    char pad_190[0xD0];
    struct Moby *moby;                      /* 0x260 */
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

typedef struct ClankRocketConfig ClankRocketConfig;

extern const ClankRocketConfig D_L01_002AB3B0;
extern void CLANK_EmitRockets__FP4MobyP4VEC4P15ClankRocketDataPC17ClankRocketConfig(struct Moby *moby, VEC4 *velocity, ClankRocketData *data, const ClankRocketConfig *config);

void PostAnimCallback__10DoubleJumpP4Moby(DoubleJump *self, struct Moby *moby)
{
    DoubleJumpData *data = self->machine->data;

    if (--data->framesLeft >= 0) {
        PLAYER *player = self->machine->player;

        CLANK_EmitRockets__FP4MobyP4VEC4P15ClankRocketDataPC17ClankRocketConfig(player->moby, &player->field_180, &data->rockets, &D_L01_002AB3B0);
    }
}
