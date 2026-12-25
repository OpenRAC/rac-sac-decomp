/* Update__15QwarkStrafeBackf -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs one frame of Qwark's backward strafe: picks the target speed from the
 * stick, then moves and turns the player around the shared strafe steps.
 * The value returned by the turn is not used.
 */

typedef struct PLAYER {
    char pad_00[0x138];
    float targetSpeed;          /* 0x138 */
    char pad_13C[0x164 - 0x13C];
    float stick;                /* 0x164 */
    char pad_168[0x264 - 0x168];
    int flags;                  /* 0x264 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;             /* 0x10 */
} StateMachine;

typedef struct QwarkStrafeBack {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} QwarkStrafeBack;

extern float D_L11_002856AC;
extern float D_L11_002856C8;

extern void PreMovement__10StrafeBack(QwarkStrafeBack *self);
extern void PreventWalkoff__10StrafeBack(QwarkStrafeBack *self);
extern void PostMovement__10StrafeBack(QwarkStrafeBack *self);
extern void QWARK_UpdateControlsNormal_Analog__FP5QWARK(PLAYER *player);
extern void PLAYER_UpdateMovement__FP6PLAYER(PLAYER *player);
extern float PLAYER_SlerpForwardGainDamp__FP6PLAYER(PLAYER *player);

void Update__15QwarkStrafeBackf(QwarkStrafeBack *self, float dt)
{
    PLAYER *player = self->machine->player;

    player->flags |= 0x22;
    PreMovement__10StrafeBack(self);
    if (player->stick < 0.1f) {
        player->targetSpeed = 0.0f;
    } else if (player->stick < 1.0f) {
        player->targetSpeed = D_L11_002856AC;
    } else {
        player->targetSpeed = D_L11_002856C8;
    }
    QWARK_UpdateControlsNormal_Analog__FP5QWARK(player);
    PLAYER_UpdateMovement__FP6PLAYER(player);
    PreventWalkoff__10StrafeBack(self);
    PostMovement__10StrafeBack(self);
    PLAYER_SlerpForwardGainDamp__FP6PLAYER(player);
}
