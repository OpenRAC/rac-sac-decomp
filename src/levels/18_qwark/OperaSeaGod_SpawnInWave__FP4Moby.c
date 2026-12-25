/* OperaSeaGod_SpawnInWave__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears two flags of the eight parts of the sea god, puts it back into its
 * first mode and restarts its timer.
 */

#define NUM_PARTS 8

typedef struct SeaGodParams {
    char pad_00[0x10];
    struct Moby *parts[NUM_PARTS];  /* 0x10 */
} SeaGodParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    SeaGodParams *params;           /* 0x54 */
    char pad_58[0xC];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

void OperaSeaGod_SpawnInWave__FP4Moby(Moby *self)
{
    SeaGodParams *params = self->params;
    unsigned int i;

    for (i = 0; i < NUM_PARTS; i++) {
        params->parts[i]->flags &= ~0x20;
        params->parts[i]->flags &= ~0x10;
    }
    self->mode = 0;
    self->timer = 0.0f;
}
