/* DamPowerup_SpawnInWave__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the powerup's kind as present in the level, or removes the powerup when
 * one of its kind is already there. Kinds 2 and 3 may appear any number of times.
 */

typedef struct Moby {
    char pad_00[0x44];
    unsigned char form;             /* 0x44 */
} Moby;

extern int D_L27_003424C8[];            /* powerup kind of each form */
extern unsigned char D_L27_003424D8[4]; /* kinds that are in the level now */

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void DamPowerup_SpawnInWave__FP4Moby(Moby *self)
{
    int kind = D_L27_003424C8[self->form];

    if (kind != 2 && kind != 3) {
        if (D_L27_003424D8[kind]) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        } else {
            D_L27_003424D8[kind] = 1;
        }
    }
}
