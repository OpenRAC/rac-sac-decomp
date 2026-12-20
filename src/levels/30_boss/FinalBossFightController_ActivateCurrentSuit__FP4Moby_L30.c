/* FinalBossFightController_ActivateCurrentSuit__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Activates the suit selected by the controller's current suit index: zero
 * selects the klunk kingpin, one the nefarious suit and two the robo ratchet.
 */

typedef struct SuitSet {
    char pad_00[8];
    void *klunk;                    /* 0x08 */
    void *roboRatchet;              /* 0x0C */
    void *nefarious;                /* 0x10 */
} SuitSet;

typedef struct SuitOwner {
    char pad_00[4];
    int mode;                       /* 0x04 */
} SuitOwner;

typedef struct FinalBossFC {
    char pad_00[0x54];
    SuitSet *suits;                 /* 0x54 */
    SuitOwner *owner;               /* 0x58 */
} FinalBossFC;

extern void KlunkKingpin_SetSuitActive__FP4Mobyb(void *moby, int active);
extern void RoboRatchet_SetSuitActive__FP4Mobyb(void *moby, int active);
extern void Nefarious_SetSuitActive__FP4Mobyb(void *moby, int active);

void FinalBossFightController_ActivateCurrentSuit__FP4Moby(FinalBossFC *self)
{
    SuitSet *suits = self->suits;
    int mode = self->owner->mode;

    switch (mode) {
    case 0:
        KlunkKingpin_SetSuitActive__FP4Mobyb(suits->klunk, 1);
        break;
    case 2:
        RoboRatchet_SetSuitActive__FP4Mobyb(suits->roboRatchet, 1);
        break;
    case 1:
        Nefarious_SetSuitActive__FP4Mobyb(suits->nefarious, 1);
        break;
    }
}
