/* Arena4Drain_IsMobyCaught__FP4MobyT0 -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 1 when the given moby is one of the entries in the caught-moby table
 * of the object's state block, otherwise 0.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_079BD0.c.
 */
struct Moby;

struct CaughtState {
    unsigned char pad00[0x10];
    void *ids[12];         /* 0x10 */
    unsigned int count;    /* 0x40 */
};

struct Moby {
    unsigned char pad00[0x58];
    struct CaughtState *state_58; /* 0x58 */
};

int Arena4Drain_IsMobyCaught__FP4MobyT0(struct Moby *self, struct Moby *value)
{
    struct CaughtState *s;
    unsigned int i;

    s = self->state_58;
    for (i = 0; i < s->count; i++) {
        if (value == s->ids[i]) {
            return 1;
        }
    }
    return 0;
}
