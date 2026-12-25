/* Init__12ChuuninCloneb -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets how many times the enemy may still clone itself, none for a clone,
 * and forgets all children.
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

void Init__12ChuuninCloneb(ChuuninClone *self, int isClone)
{
    unsigned int i;

    if (isClone) {
        self->spawnsLeft = 0;
    } else {
        self->spawnsLeft = 3;
    }
    self->numChildren = 0;
    for (i = 0; i < 2; i++) {
        self->children[i] = 0;
    }
}
