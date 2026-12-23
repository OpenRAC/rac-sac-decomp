/* Begin__8PostJump -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects the strafe animations used after a jump and resets the eased height to
 * the current one.
 */

typedef struct EasedValue {
    float value;                            /* 0x00 */
    float target;                           /* 0x04 */
    float speed;                            /* 0x08 */
} EasedValue;

typedef struct PLAYER {
    char pad_000[0x34];
    float height;                           /* 0x034 */
    char pad_038[0x78];
    int unk_0B0;                            /* 0x0B0 */
    char pad_0B4[0x120];
    EasedValue easedHeight;                 /* 0x1D4 */
    char pad_1E0[0x1013];
    unsigned char unk_11F3;                 /* 0x11F3 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x0C];
    void *data;                             /* 0x0C */
    PLAYER *player;                         /* 0x10 */
} StateMachine;

typedef struct State {
    void *unk_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
    const void *config;                     /* 0x0C */
} State;

struct StrafeAnimations;
extern const struct StrafeAnimations D_L01_002AB4C8;
extern void PLAYER_SetStrafeAnim__FP6PLAYERPC16StrafeAnimations(PLAYER *player, const struct StrafeAnimations *anims);

void Begin__8PostJump(State *self)
{
    PLAYER *player = self->machine->player;

    PLAYER_SetStrafeAnim__FP6PLAYERPC16StrafeAnimations(player, &D_L01_002AB4C8);
    player->unk_0B0 = 0;
    player->easedHeight.value = player->easedHeight.target = player->height;
    player->easedHeight.speed = 0.0f;
    player->unk_11F3 = 0;
}
