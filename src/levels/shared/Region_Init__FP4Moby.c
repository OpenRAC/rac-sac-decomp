/* Region_Init__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the region's trigger and, during the first initialization, registers it
 * with a mask built from the region's 64 enable bytes.
 */

struct Trigger;

typedef struct TriggerLink {
    struct Trigger *trigger;        /* 0x00 */
} TriggerLink;

typedef struct RegionParams {
    unsigned char enabled[64];      /* 0x00 */
    TriggerLink link;               /* 0x40 */
} RegionParams;

typedef struct Moby {
    char pad_00[0x54];
    RegionParams *params;           /* 0x54 */
} Moby;

extern unsigned char g_moby_firstInit;

extern int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern int LEVEL_AddRegion__FP7TriggerUl(struct Trigger *trigger, unsigned long mask);

static __inline__ unsigned long GetMask(Moby *self)
{
    RegionParams *params = self->params;
    unsigned long mask = 0;
    unsigned int i;

    for (i = 0; i < 64; i++) {
        if (params->enabled[i]) {
            mask |= 1UL << i;
        }
    }
    return mask;
}

int Region_Init__FP4Moby(Moby *self)
{
    RegionParams *params = self->params;

    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->link)) {
        return 0;
    }
    if (g_moby_firstInit) {
        LEVEL_AddRegion__FP7TriggerUl(params->link.trigger, GetMask(self));
    }
    return 1;
}
