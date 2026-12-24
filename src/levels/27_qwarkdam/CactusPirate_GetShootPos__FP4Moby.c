/* CactusPirate_GetShootPos__FP4Moby -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the first leak of the pirate's leak group that does not leak yet, or
 * null. The start index is first drawn at random and then set to 0 again by the
 * loop: the retail code draws it and never uses it.
 */

struct Moby;

typedef struct PirateParams {
    char pad_00[0x40];
    struct Moby *leakGroup;         /* 0x40 */
    int firstLeak;                  /* 0x44 */
} PirateParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
} Moby;

extern int rand(void);
extern int DamLeak_IsLeaking__FP4Moby(Moby *leak);

/* Index of a random leak of the group, 0 for an empty group. */
static __inline__ int RandomLeak(const Moby *group)
{
    unsigned int n = group->mode;

    if (n != 0)
        return rand() % n;
    return 0;
}

static __inline__ Moby **GetLeakSlot(Moby **leaks, unsigned int index)
{
    return leaks + index;
}

Moby *CactusPirate_GetShootPos__FP4Moby(Moby *moby)
{
    PirateParams *params = moby->params;

    if (params->leakGroup != 0) {
        unsigned int count = params->leakGroup->mode;
        unsigned int i;

        if (params->firstLeak < 0)
            i = RandomLeak(params->leakGroup);
        else
            i = 0;
        for (i = 0; i < count; i++) {
            Moby *leak = *GetLeakSlot(params->leakGroup->params, i);

            if (!DamLeak_IsLeaking__FP4Moby(leak))
                return leak;
        }
    }
    return 0;
}
