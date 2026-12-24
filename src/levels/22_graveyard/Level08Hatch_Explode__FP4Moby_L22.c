/* Level08Hatch_Explode__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the hatch and starts its enemy wave, if it has one.
 */

typedef struct Moby Moby;

typedef struct HatchParams {
    Moby *back;                     /* 0x00 */
    Moby *wave;                     /* 0x04 */
} HatchParams;

struct Moby {
    char pad_00[0x54];
    HatchParams *params;            /* 0x54 */
};

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void EnemyWave_Start__FP4Mobyb(Moby *wave, int immediate);

void Level08Hatch_Explode__FP4Moby(Moby *self)
{
    HatchParams *params = self->params;

    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    if (params->wave != 0)
        EnemyWave_Start__FP4Mobyb(params->wave, 0);
}
