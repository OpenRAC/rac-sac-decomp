/* BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_02E488.c (commit 3470a58cb).
 */

typedef struct Tbl {
    void *value;
    unsigned int shift;
    int mask;
    int power;
    int pad10[2];
    int other;
    unsigned int shift2;
    int extra;
} Tbl;
extern void BALLPHYSICS_DispatcherReset__FP22BALLPHYSICS_Dispatcher(void *table);

static __inline__ unsigned int HighestBit(unsigned int v)
{
    unsigned int bit = 0x1f;

    if (((v >> 0x1f) ^ 1) != 0) {
        do {
            bit--;
        } while (bit != 0 && (((v >> bit) ^ 1) & 1));
    }
    return bit;
}

void BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(Tbl *t, void *value, unsigned int first, int other, unsigned int second, int extra)
{
    unsigned int shift1;
    unsigned int shift2;
    int power;

    shift1 = HighestBit(first);
    shift2 = HighestBit(second);
    t->value = value;
    power = 1 << shift1;
    t->mask = power - 1;
    t->power = power;
    t->other = other;
    t->shift2 = shift2;
    t->extra = extra;
    t->shift = shift1;
    BALLPHYSICS_DispatcherReset__FP22BALLPHYSICS_Dispatcher(t);
}
