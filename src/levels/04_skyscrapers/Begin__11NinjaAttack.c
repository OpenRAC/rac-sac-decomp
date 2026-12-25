/* Begin__11NinjaAttack -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the pending sparks and their delay, then begins the melee attack.
 */

typedef struct Moby Moby;

typedef struct NinjaAttackData {
    char pad_00[0xC];
    float sparkDelay;                       /* 0x0C */
    unsigned char sparkPending;             /* 0x10 */
} NinjaAttackData;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    NinjaAttackData *data;                  /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct NinjaAttack {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NinjaAttack;

extern void Begin__10BasicMelee(NinjaAttack *self);

void Begin__11NinjaAttack(NinjaAttack *self)
{
    NinjaAttackData *data = self->machine->data;

    data->sparkDelay = 0.0f;
    data->sparkPending = 0;
    Begin__10BasicMelee(self);
}
