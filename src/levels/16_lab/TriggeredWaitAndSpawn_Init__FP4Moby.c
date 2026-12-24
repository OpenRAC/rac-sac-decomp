/* TriggeredWaitAndSpawn_Init__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the wait before the spawn; fails when the trigger or the moby to spawn
 * is not set.
 */

typedef struct {
    int trigger;                    /* 0x00 */
    float delay;                    /* 0x04 */
    int target;                     /* 0x08 */
} Params;

typedef struct {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    Params *params;                 /* 0x54 */
    char pad_58[0x18];
    float timer;                    /* 0x70 */
} Moby;

int TriggeredWaitAndSpawn_Init__FP4Moby(Moby *moby)
{
    Params *params = moby->params;

    if (params->trigger == 0)
        return 0;
    if (params->target == 0)
        return 0;
    moby->phase = 0;
    moby->timer = params->delay;
    return 1;
}
