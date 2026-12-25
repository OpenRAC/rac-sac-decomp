/* OperaButterfly_SpawnInWave__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a butterfly, and destroys it again when its controller had no place left.
 */

typedef struct ButterflyContent {
    char pad_00[0x30];
    int controllerIndex;            /* 0x30 */
} ButterflyContent;

typedef struct Moby {
    char pad_00[0x58];
    ButterflyContent *content;      /* 0x58 */
} Moby;

extern void OperaShared_SpawnInWave__FP4Moby(Moby *self);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void OperaButterfly_SpawnInWave__FP4Moby(Moby *self)
{
    ButterflyContent *content = self->content;

    OperaShared_SpawnInWave__FP4Moby(self);
    if (content->controllerIndex == 0xFF)
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
