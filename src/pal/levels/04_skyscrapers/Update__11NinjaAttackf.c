/* Update__11NinjaAttackf -- 56 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts the delay between two bursts of sparks down by one frame, then updates
 * the melee attack.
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

extern void Update__10BasicMeleef(NinjaAttack *self, float dt);

void Update__11NinjaAttackf(NinjaAttack *self, float dt)
{
    self->machine->data->sparkDelay -= 1.0f / 25.0f;
    Update__10BasicMeleef(self, dt);
}
