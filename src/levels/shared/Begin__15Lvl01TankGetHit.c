/* Begin__15Lvl01TankGetHit -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the basic hit reaction, stops the tank's navigation and plays the
 * animation at one and a half times its speed.
 */

typedef struct Navigate {
    char pad_00[0x8];
    float turnRateX;        /* 0x08 */
    float turnRateZ;        /* 0x0C */
    char pad_10[0xC];
    float speed;            /* 0x1C */
    float speedRate;        /* 0x20 */
    float fallSpeed;        /* 0x24 */
} Navigate;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;            /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;         /* 0x48 */
    char pad_4C[0x8];
    Navigate *params;       /* 0x54 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;             /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;  /* 0x04 */
} State;

extern void Begin__17ReallyBasicGetHit(State *state);

static __inline__ void StopNavigation(Navigate *nav)
{
    nav->speed = 0.0f;
    nav->fallSpeed = 0.0f;
    nav->speedRate = 0.0f;
    nav->turnRateX = 0.0f;
    nav->turnRateZ = 0.0f;
}

void Begin__15Lvl01TankGetHit(State *self)
{
    Begin__17ReallyBasicGetHit(self);
    StopNavigation(self->machine->moby->params);
    self->machine->moby->anim->speed = 1.5f;
}
