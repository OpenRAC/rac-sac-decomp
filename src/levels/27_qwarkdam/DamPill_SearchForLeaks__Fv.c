/* DamPill_SearchForLeaks__Fv -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the first leak of the dam that can be plugged, or null.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45, the number of members in a collection */
    char pad_46[0xE];
    struct Moby **params;                   /* 0x54, the members of a collection */
} Moby;

extern Moby *DamController_GetLeaks__Fv(void);
extern int DamLeak_CanBePlugged__FP4Moby(Moby *leak);

static __inline__ Moby **At(Moby **members, unsigned int index)
{
    return &members[index];
}

Moby *DamPill_SearchForLeaks__Fv(void)
{
    unsigned int count = DamController_GetLeaks__Fv()->mode;
    unsigned int i;

    for (i = 0; i < count; i++) {
        Moby *leak = *At(DamController_GetLeaks__Fv()->params, i);

        if (DamLeak_CanBePlugged__FP4Moby(leak)) {
            return leak;
        }
    }
    return 0;
}
