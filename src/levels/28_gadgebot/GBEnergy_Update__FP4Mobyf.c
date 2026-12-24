/* GBEnergy_Update__FP4Mobyf -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits for exactly three living gadget bots, then becomes the active energy
 * manager; removes itself when there are more. Afterwards updates the bolts.
 * The retail code tests for fewer than four bots again after the loop, although
 * the loop has already returned at the fourth.
 */

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    struct GBEnergyContent *state;          /* 0x58 */
    char pad_5C[8];
    unsigned char flags;                    /* 0x64 */
    char pad_65[0x1B];
} Moby;

typedef struct GBEnergyContent {
    Moby *bots[4];                          /* 0x00 */
} GBEnergyContent;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys;                  /* 0x3C */
} MobyType;

extern Moby *D_L28_00204E4C;
extern MobyType *GadgetBot_GetType__Fv(void);
extern int GadgetBot_IsDead__FP4Moby(Moby *bot);
extern void GBEnergy_UpdateBotBolts__FP15GBEnergyContent(GBEnergyContent *content);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void GBEnergy_Update__FP4Mobyf(Moby *self, float dt)
{
    GBEnergyContent *content = self->state;

    if (self->phase == 0) {
        unsigned int count = 0;
        unsigned int i;

        for (i = 0; i < GadgetBot_GetType__Fv()->numMobys; i++) {
            Moby *bot = &GadgetBot_GetType__Fv()->mobys[i];

            if ((bot->flags & 1) && !GadgetBot_IsDead__FP4Moby(bot)) {
                content->bots[count] = bot;
                count++;
                if (count >= 4) {
                    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
                    return;
                }
            }
        }
        if (count >= 3) {
            if (count < 4) {
                D_L28_00204E4C = self;
                self->phase = 1;
            } else {
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
    } else {
        GBEnergy_UpdateBotBolts__FP15GBEnergyContent(content);
    }
}
