/* Begin__14Lvl01TankMelee -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the conditional melee attack, speeds up the tank's animation and stops
 * its navigation.
 */

typedef struct Navigate {
    char pad_00[0x1C];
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

extern void Begin__16ConditionalMelee(State *self);

void Begin__14Lvl01TankMelee(State *self)
{
    Moby *moby;
    Navigate *nav;

    Begin__16ConditionalMelee(self);
    moby = self->machine->moby;
    moby->anim->speed = 1.25f;
    nav = moby->params;
    nav->speed = 0.0f;
    nav->fallSpeed = 0.0f;
    nav->speedRate = 0.0f;
}
