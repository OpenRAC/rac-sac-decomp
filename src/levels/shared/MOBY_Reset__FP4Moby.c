/* MOBY_Reset__FP4Moby -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts an object back to its backed-up state, keeping its active bit, runs the reset and
 * init handlers of its type and activates it when the init handler agrees.
 */

typedef struct Moby Moby;

typedef struct MobyClass {
    char pad_00[0x24];
    void (*reset)(Moby *);              /* 0x24 */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *klass;                   /* 0x10 */
    int (*init)(Moby *);                /* 0x14 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                     /* 0x40 */
    char pad_44[0x20];
    unsigned int active : 1;            /* 0x64 */
    unsigned int flags : 31;
};

extern int G_nActiveMobys;

extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int immediate);
extern void LEVEL_RestoreBackupMoby__FP4Moby(Moby *moby);
extern void func_L01_05DBC8(Moby *moby);
extern void MOBY_SetActive__FP4Mobyb(Moby *moby, int active);

void MOBY_Reset__FP4Moby(Moby *moby)
{
    unsigned int active;

    MOBY_DestroyMobyCompletely__FP4Mobyb(moby, 0);
    active = moby->active;
    LEVEL_RestoreBackupMoby__FP4Moby(moby);
    moby->active = active;
    if (moby->type->klass->reset != 0) {
        moby->type->klass->reset(moby);
    }
    func_L01_05DBC8(moby);
    if (moby->type->init(moby)) {
        MOBY_SetActive__FP4Mobyb(moby, 1);
        G_nActiveMobys++;
    }
}
