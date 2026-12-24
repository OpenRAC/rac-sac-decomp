/* MOVERMOBY_Init__FP4MobyP9MoverMobyPC15MoverMobyConfig -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Links a mover to its moby and configuration and records the frame it started.
 */

typedef struct Moby Moby;
typedef struct MoverMobyConfig MoverMobyConfig;

typedef struct MoverMoby {
    int unk_00;                    /* 0x00 */
    char pad_04[0x60];
    unsigned int startFrame;       /* 0x64 */
    Moby *moby;                    /* 0x68 */
    const MoverMobyConfig *config; /* 0x6C */
} MoverMoby;

typedef struct FrameCounter {
    unsigned int value;
} FrameCounter;

extern FrameCounter g_frameCount;

void MOVERMOBY_Init__FP4MobyP9MoverMobyPC15MoverMobyConfig(
    Moby *moby, MoverMoby *mover, const MoverMobyConfig *config)
{
    mover->moby = moby;
    mover->unk_00 = 0;
    mover->startFrame = g_frameCount.value;
    mover->config = config;
}
