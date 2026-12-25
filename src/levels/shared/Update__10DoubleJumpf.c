/* Update__10DoubleJumpf -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the update shared by the falling states with the strafe animations of the double
 * jump.
 */

struct StrafeAnimations;

typedef struct Player {
    char pad_00[0xB98];
    char fall[4];                           /* 0xB98 */
} Player;

typedef struct StateMachine {
    char pad_00[0x10];
    Player *player;                         /* 0x10 */
} StateMachine;

typedef struct DoubleJump {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} DoubleJump;

extern struct StrafeAnimations D_L01_002AB4A8;
extern void SharedUpdate__4FallfPC16StrafeAnimations(void *fall, float dt, const struct StrafeAnimations *animations);

void Update__10DoubleJumpf(DoubleJump *self, float dt)
{
    SharedUpdate__4FallfPC16StrafeAnimations(self->machine->player->fall, dt, &D_L01_002AB4A8);
}
