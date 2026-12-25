/* Begin__24MaceGladiator_ChargeSlam -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the gladiator's charging slam: resets its phase and its turning, then plays
 * its first animation.
 */

typedef struct AnimData {
    int anim;                       /* 0x00 */
    char pad_04[0xC];
} AnimData;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
} Moby;

typedef struct ArenaStateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} ArenaStateMachine;

typedef struct ChargeSlam {
    int unk_00;                     /* 0x00 */
    ArenaStateMachine *machine;     /* 0x04 */
} ChargeSlam;

typedef struct TurnState {
    float angle;                    /* 0x00 */
    float speed;                    /* 0x04 */
} TurnState;

extern TurnState D_L03_003DC7B8;
extern const AnimData D_L03_002D4F68;

extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ChargeSlam *self, const AnimData *anim, int restart, int loop, float time);

void Begin__24MaceGladiator_ChargeSlam(ChargeSlam *self)
{
    self->machine->moby->phase = 0;
    D_L03_003DC7B8.speed = D_L03_003DC7B8.angle = 0.0f;
    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, &D_L03_002D4F68, 0, 1, 0.0f);
}
