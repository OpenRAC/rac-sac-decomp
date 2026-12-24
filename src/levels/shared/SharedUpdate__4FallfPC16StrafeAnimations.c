/* SharedUpdate__4FallfPC16StrafeAnimations -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves Clank through one frame of a fall: the pad controls, the movement with an
 * optional strafe spring, gravity down to a terminal speed and the new fall state.
 */

typedef struct State {
    int field_00;                           /* 0x00 */
    struct StateMachine *machine;           /* 0x04 */
} State;

typedef struct SPRING_V4 {
    float data[15];
} SPRING_V4;

typedef struct StrafeAnimations {
    int field_00;                           /* 0x00 */
} StrafeAnimations;

typedef struct CLANK {
    char pad_000[0xB0];
    float verticalSpeed;                    /* 0xB0 */
    char pad_0B4[0x84];
    float field_138;                        /* 0x138 */
    char pad_13C[0x28];
    float field_164;                        /* 0x164 */
    char pad_168[0xFC];
    unsigned int flags;                     /* 0x264 */
    char pad_268[0x154];
    int animation;                          /* 0x3BC */
    char pad_3C0[0xDFC];
    float lift;                             /* 0x11BC */
    char pad_11C0[0x31];
    unsigned char fallState;                /* 0x11F1 */
} CLANK;

typedef struct StateMachine {
    char pad_00[0x10];
    CLANK *owner;                           /* 0x10 */
} StateMachine;

extern int PLAYER_StrafeFallBeforeMovement__FP6PLAYERP9SPRING_V4b(CLANK *player, SPRING_V4 *spring, int checkCamera);
extern void CLANK_UpdateControlsNormal_Analog__FP5CLANK(CLANK *clank);
extern void PLAYER_UpdateMovement__FP6PLAYER(CLANK *player);
extern void PLAYER_StrafeFallRestoreSpring__FP6PLAYERP9SPRING_V4(CLANK *player, SPRING_V4 *spring);
extern int CLANK_GetFallState__FP5CLANKf(CLANK *clank, float distance);

void SharedUpdate__4FallfPC16StrafeAnimations(State *self, float deltaTime, const StrafeAnimations *animations)
{
    CLANK *clank = self->machine->owner;
    SPRING_V4 spring;
    float gravity = 0.0062f - clank->lift;
    int checkCamera = 0;
    int strafing;

    clank->flags |= 0x20;
    if (animations == 0 || clank->animation == animations->field_00) {
        checkCamera = 1;
    }
    strafing = PLAYER_StrafeFallBeforeMovement__FP6PLAYERP9SPRING_V4b(clank, &spring, checkCamera);
    CLANK_UpdateControlsNormal_Analog__FP5CLANK(clank);
    PLAYER_UpdateMovement__FP6PLAYER(clank);
    if (strafing) {
        PLAYER_StrafeFallRestoreSpring__FP6PLAYERP9SPRING_V4(clank, &spring);
    }
    clank->verticalSpeed -= gravity;
    clank->field_138 = clank->field_164 * 0.08f;
    if (clank->verticalSpeed < -0.23f) {
        clank->verticalSpeed = -0.23f;
    }
    clank->fallState = CLANK_GetFallState__FP5CLANKf(clank, 0.0f);
}
