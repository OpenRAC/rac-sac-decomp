/* Chuunin_KillClone__FP4Mobyb -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows a clone up and removes it, telling its parent about the death if asked to.
 */

typedef struct ChuuninClone {
    int unk_00;                     /* 0x00 */
} ChuuninClone;

typedef struct ChuuninContent {
    char pad_00[0xA4];
    ChuuninClone clone;             /* 0xA4 */
} ChuuninContent;

typedef struct Moby {
    char pad_00[0x58];
    ChuuninContent *state;          /* 0x58 */
} Moby;

extern void NotifyParentOfDeath__12ChuuninClone(ChuuninClone *self);
extern void Chuunin_Explode__FP4Moby(Moby *self);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void Chuunin_KillClone__FP4Mobyb(Moby *self, int notifyParent)
{
    ChuuninContent *content = self->state;

    if (notifyParent)
        NotifyParentOfDeath__12ChuuninClone(&content->clone);
    Chuunin_Explode__FP4Moby(self);
    MOBY_DestroyMoby__FP4MobybN21(self, 0, 0, 0);
}
