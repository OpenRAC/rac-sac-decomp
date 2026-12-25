/* Update__15ClankStrafeBackf -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves Clank while he strafes backwards: picks the speed for the deflection of the
 * stick and for wading, then runs the controls, the movement and the ground checks.
 * The angle returned by the turn toward the wanted heading is not used.
 */

typedef struct PLAYER {
    char pad_000[0x138];
    float targetSpeed;              /* 0x138 */
    char pad_13C[0x28];
    float stick;                    /* 0x164 */
    char pad_168[0xFC];
    unsigned int flags;             /* 0x264 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

extern float D_L01_0026B34C;
extern float D_L01_0026B368;
extern float D_L01_0026B3A4;

extern void PreMovement__10StrafeBack(State *self);
extern void PostMovement__10StrafeBack(State *self);
extern void CLANK_UpdateControlsNormal_Analog__FP5CLANK(PLAYER *player);
extern void PLAYER_UpdateMovement__FP6PLAYER(PLAYER *player);
extern void CLANK_PreventWalkoff__FP5CLANK(PLAYER *player);
extern void CLANK_UpdateWade__FP5CLANK(PLAYER *player);
extern float PLAYER_SlerpForwardGainDamp__FP6PLAYER(PLAYER *player);
extern void CLANK_UpdateOnGround__FP5CLANK(PLAYER *player);

void Update__15ClankStrafeBackf(State *self, float dt)
{
    PLAYER *player = self->machine->player;

    PreMovement__10StrafeBack(self);
    if (player->stick < 0.1f)
        player->targetSpeed = 0.0f;
    else if (player->flags & 0x100)
        player->targetSpeed = D_L01_0026B3A4;
    else if (player->stick < 1.0f)
        player->targetSpeed = D_L01_0026B34C;
    else
        player->targetSpeed = D_L01_0026B368;
    CLANK_UpdateControlsNormal_Analog__FP5CLANK(player);
    PLAYER_UpdateMovement__FP6PLAYER(player);
    CLANK_PreventWalkoff__FP5CLANK(player);
    PostMovement__10StrafeBack(self);
    if (player->flags & 0x100)
        CLANK_UpdateWade__FP5CLANK(player);
    PLAYER_SlerpForwardGainDamp__FP6PLAYER(player);
    player->flags |= 0x22;
    CLANK_UpdateOnGround__FP5CLANK(player);
}
