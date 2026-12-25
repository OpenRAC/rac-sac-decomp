/* GADGET_GetsXP__FUiUib -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds experience to a gadget that can still gain a level. Unless the gadget
 * is a titan version, the amount grows with the square of the difference
 * between the rank of the current level (four higher in replay mode) and the
 * level of the gadget, up to a third of the threshold. Without the flag the
 * total stays below the threshold; past it the gadget levels up and keeps the
 * rest. Returns 1 when the gadget levelled up.
 *
 * Adapted from rac-sac-decomp src/levels/frontend/GADGET_GetsXP__FUiUib_FE.c.
 */

typedef struct GadgetData {
    char pad_00[0x3C];
    unsigned char levelRank[0x20];  /* 0x3C: one per game level */
    int powerLevel;                 /* 0x5C */
    char pad_60[4];
    unsigned int xp;                /* 0x64 */
} GadgetData;

typedef struct GadgetDef {
    char pad_00[0x34];
    unsigned int threshold;         /* 0x34 */
} GadgetDef;

extern int G_levelId;
extern int GADGET_CanGainLevel__FUi(unsigned int gadget);
extern int GADGET_IsTitan__FUi(unsigned int gadget);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern GadgetDef *GADGET_GetDefAtLevel__FUiUi(unsigned int gadget, unsigned int level);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void GADGET_IncrCurrentGadgetLevel__FUi(unsigned int gadget);

static __inline__ const int *Max(const int *a, const int *b)
{
    return *b < *a ? a : b;
}

static __inline__ int GetFactor(int rank, int least, const int *level)
{
    int difference = rank - *level;

    return *Max(&least, &difference);
}

static __inline__ void AtMost(unsigned int *value, unsigned int limit)
{
    if (*value > limit) {
        *value = limit;
    }
}

int GADGET_GetsXP__FUiUib(unsigned int gadget, unsigned int amount, int flag)
{
    GadgetData *data;
    unsigned int threshold;

    if (!GADGET_CanGainLevel__FUi(gadget)) {
        return 0;
    }
    data = GADGET_GetData__FUi(gadget);
    threshold = GADGET_GetDefAtLevel__FUiUi(gadget, GADGET_GetCurrentPowerLevel__FUi(gadget))->threshold;
    if (!GADGET_IsTitan__FUi(gadget)) {
        int rank = data->levelRank[G_levelId];
        int effectiveRank = GLOBALVARS_IsInReplayMode__Fv() ? rank + 4 : rank;
        int factor = GetFactor(effectiveRank, 1, &data->powerLevel);

        amount *= factor * factor;
        AtMost(&amount, (unsigned int)(threshold * 0.333333f));
    }
    if (!flag) {
        unsigned int room = threshold - data->xp - 1;

        if (amount > room) {
            amount = room;
        }
    }
    data->xp += amount;
    if (data->xp > threshold) {
        data->xp -= threshold;
        GADGET_IncrCurrentGadgetLevel__FUi(gadget);
        return 1;
    }
    return 0;
}
