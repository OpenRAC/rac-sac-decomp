/* EnemyWave_ActualStart__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the moby as started, then spawns each enemy wave entry of its
 * content record, one per index below the entry count.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_16F970.c.
 */

struct EnemyWaveContent;

typedef struct {
    char pad_00[0x45];
    unsigned char flag_45;
    char pad_46[0x58 - 0x46];
    struct EnemyWaveContent *content_58;
} Moby;

struct EnemyWaveContent {
    char pad_00[0x68];
    unsigned char count_68;
};

extern void EnemyWave_Spawn__FP16EnemyWaveContentUi(struct EnemyWaveContent *content, unsigned int index);

void EnemyWave_ActualStart__FP4Moby(Moby *self)
{
    struct EnemyWaveContent *content;
    unsigned char i;

    content = self->content_58;
    self->flag_45 = 3;
    if (content->count_68 != 0) {
        i = 0;
        do {
            EnemyWave_Spawn__FP16EnemyWaveContentUi(content, i);
            i = (unsigned char)(i + 1);
        } while (i < content->count_68);
    }
}
