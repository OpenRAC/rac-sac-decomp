/* Begin__13HBA_EnterJump -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the jump animation with no fall speed and sets the henchbot's draw
 * distance to its highest value.
 */

typedef struct Moby {
    char pad_00[0x76];
    unsigned char drawDistance;         /* 0x76 */
} Moby;

typedef struct StateOwner {
    float fallSpeed;                    /* 0x00 */
} StateOwner;

typedef struct StateMachine {
    char pad_00[0xC];
    struct StateOwner *owner;           /* 0x0C */
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;              /* 0x04 */
} State;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

void Begin__13HBA_EnterJump(State *self)
{
    Moby *moby = self->machine->moby;
    StateOwner *owner = self->machine->owner;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
    owner->fallSpeed = 0.0f;
    moby->drawDistance = 0xFF;
}
