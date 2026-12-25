/* Begin__22MaceGladiator_JumpSlam -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the gladiator's jumping slam: forgets the previous shock wave, sets the
 * phase and the vertical speed of the jump, then begins like the charging slam.
 */

typedef struct ArenaMaceGladiatorContent {
    char pad_00[0x2C];
    int shockWave;                  /* 0x2C */
} ArenaMaceGladiatorContent;

typedef struct Moby {
    char pad_00[0x58];
    ArenaMaceGladiatorContent *state;   /* 0x58 */
} Moby;

typedef struct ArenaStateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} ArenaStateMachine;

typedef struct JumpSlam {
    int unk_00;                     /* 0x00 */
    ArenaStateMachine *machine;     /* 0x04 */
    char pad_08[0x1C];
    unsigned char phase;            /* 0x24 */
    float fallSpeed;                /* 0x28 */
} JumpSlam;

extern void Begin__24MaceGladiator_ChargeSlam(JumpSlam *self);

void Begin__22MaceGladiator_JumpSlam(JumpSlam *self)
{
    self->machine->moby->state->shockWave = 0;
    self->phase = 4;
    self->fallSpeed = 30.0f;
    Begin__24MaceGladiator_ChargeSlam(self);
}
