/* Tear down the three embedded arrays. */

struct ApeArrayBase {
    unsigned char fields[0x14];
};

struct ApePointMassSolver {
    unsigned char prefix[4];
    struct ApeArrayBase arrays[3];
};

extern void Destroy__12ApeArrayBase(struct ApeArrayBase *array);
extern void _Free__6ApeMemPv10ApeMemPool(void *allocation, int pool);

void _$_18ApePointMassSolver(struct ApePointMassSolver *solver, int flags)
{
    Destroy__12ApeArrayBase(&solver->arrays[2]);
    Destroy__12ApeArrayBase(&solver->arrays[1]);
    Destroy__12ApeArrayBase(&solver->arrays[0]);
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(solver, 0);
}
