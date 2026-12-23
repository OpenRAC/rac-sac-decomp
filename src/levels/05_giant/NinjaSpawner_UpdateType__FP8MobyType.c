/* NinjaSpawner_UpdateType__FP8MobyType -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the finished ninjas and, when few are left, has the spawners make new ones;
 * shows the help line as long as no capacitor has been damaged.
 */

typedef struct Moby {
    char pad_00[0x54];
    unsigned char *params;          /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

extern unsigned char D_L05_00203550;
extern MobyType *D_L05_00203548;
extern void NinjaSpawner_HeyMakeMeANinja__FP4Moby(Moby *moby);
extern int ZillaBotCapacitor_IsDamaged__FP4Moby(Moby *moby);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int time, int a3, int a4);

void NinjaSpawner_UpdateType__FP8MobyType(MobyType *self)
{
    if (D_L05_00203550) {
        unsigned int count = 0;
        unsigned int total = self->numMobys;
        MobyType *type = D_L05_00203548;
        Moby *moby;
        Moby *end;
        MobyType *capacitors;
        int damaged;

        moby = type->mobys;
        end = moby + type->numMobys;
        for (; moby != end; moby++) {
            count += moby->flags & 1;
        }
        if (count == total) {
            return;
        }
        if (count == 0) {
            moby = self->mobys;
            end = moby + total;
            for (; moby != end; moby++) {
                NinjaSpawner_HeyMakeMeANinja__FP4Moby(moby);
            }
        } else if (count < 3) {
            moby = self->mobys;
            end = moby + total;
            for (; moby != end; moby++) {
                if (*moby->params != 0) {
                    NinjaSpawner_HeyMakeMeANinja__FP4Moby(moby);
                }
            }
        } else {
            return;
        }
        damaged = 0;
        capacitors = MOBY_GetType__FUi(0x6A1829C9);
        moby = capacitors->mobys;
        end = moby + capacitors->numMobys;
        for (; moby != end; moby++) {
            if (ZillaBotCapacitor_IsDamaged__FP4Moby(moby)) {
                damaged = 1;
            }
        }
        if (!damaged) {
            HUDHELP_ForgetHelpWasShown__Fi(-0xC);
            HUDHELP_showHelp__FPCciUibT3("ht_giant_qwark_ninja_hit", -0xC, 0xFFFFFFFF, 1, 0);
        }
    }
}
