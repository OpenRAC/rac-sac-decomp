/* GadgetBotController_PostReset__FP8MobyType -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After a reset, removes the objects that belong to a gadget bot challenge other than the
 * active one and opens the challenge menu when a challenge is active.
 */

struct MobyType;

typedef struct Moby {
    char pad_00[0x7B];
    unsigned char challengeId;      /* 0x7B */
    char pad_7C[4];
} Moby;

typedef struct UberBOG {
    char pad_00[0x44];
    Moby *mobys;                    /* 0x44 */
    int numMobys;                   /* 0x48 */
} UberBOG;

extern int G_levelId;
extern UberBOG *G_UberBOG;
extern int D_L04_00289C9C;          /* id of the active challenge, 0 for none */

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void SCRNCHALLMENU_EnableGadgetBot__Fv(void);

void GadgetBotController_PostReset__FP8MobyType(struct MobyType *type)
{
    Moby *moby;
    Moby *end;

    if (G_levelId != 4 && D_L04_00289C9C == 0) {
        moby = G_UberBOG->mobys;
        end = moby + G_UberBOG->numMobys;
        for (; moby < end; moby++) {
            if (moby->challengeId != 0) {
                MOBY_DestroyMoby__FP4MobybN21(moby, 0, 0, 0);
            }
        }
    } else if (D_L04_00289C9C != 0) {
        moby = G_UberBOG->mobys;
        end = moby + G_UberBOG->numMobys;
        for (; moby < end; moby++) {
            if (moby->challengeId != 0 && moby->challengeId != D_L04_00289C9C) {
                MOBY_DestroyMoby__FP4MobybN21(moby, 0, 0, 0);
            }
        }
        SCRNCHALLMENU_EnableGadgetBot__Fv();
    }
}
