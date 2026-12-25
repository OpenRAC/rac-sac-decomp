/* ResetChildren__12ChuuninClone -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forgets all children of the enemy.
 */

struct Moby;

typedef struct State {
    int unk_00; /* 0x00 */
    struct StateMachine *machine; /* 0x04 */
    const void *vtbl; /* 0x08 */
} State;

/* The state that spawns copies of the enemy. */
typedef struct ChuuninClone {
    State base; /* 0x00 */
    struct ChuuninClone *parent; /* 0x0C */
    struct Moby *children[2]; /* 0x10 */
    unsigned char spawnsLeft; /* 0x18 */
    signed char numChildren; /* 0x19 */
} ChuuninClone;

void ResetChildren__12ChuuninClone(ChuuninClone *self)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        self->children[i] = 0;
    }
    self->numChildren = 0;
}
