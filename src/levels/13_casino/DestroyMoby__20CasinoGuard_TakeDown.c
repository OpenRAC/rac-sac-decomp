/* DestroyMoby__20CasinoGuard_TakeDown -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the takedown once in the skill point data while the byte at 0x0C there is
 * between 1 and 63, then either fakes the death of the guard or destroys its moby.
 */

typedef struct Navigate {
    char pad_00[0x46];
    unsigned char fakeDeath; /* 0x46 */
} Navigate;

typedef struct GuardData {
    char pad_00[0xE0];
    unsigned char counted; /* 0xE0 */
} GuardData;

typedef struct Moby {
    char pad_00[0x54];
    Navigate *nav;      /* 0x54 */
    GuardData *data;    /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;         /* 0x10 */
} StateMachine;

typedef struct CasinoGuard_TakeDown {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
} CasinoGuard_TakeDown;

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char takedowns; /* 0x08 */
    char pad_09[3];
    unsigned char unk_0C;   /* 0x0C */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;
extern void CasinoGuard_FakeDeath__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void DestroyMoby__20CasinoGuard_TakeDown(CasinoGuard_TakeDown *self)
{
    Moby *moby = self->machine->moby;
    Navigate *nav = moby->nav;
    GuardData *data = moby->data;

    if (!data->counted && (g_skillPointTempData.unk_0C > 0 && g_skillPointTempData.unk_0C < 0x40)) {
        data->counted = 1;
        g_skillPointTempData.takedowns++;
    }
    if (nav->fakeDeath)
        CasinoGuard_FakeDeath__FP4Moby(moby);
    else
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
