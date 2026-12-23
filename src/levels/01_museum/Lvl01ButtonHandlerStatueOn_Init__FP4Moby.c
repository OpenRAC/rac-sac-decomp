/* Lvl01ButtonHandlerStatueOn_Init__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Accepts the handler only when its statue arm and camera are set, and drops it when its
 * first button must not respawn.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    float posW;                             /* 0x3C */
    void *type;                             /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
} Moby;

typedef struct StatueOnParams {
    Moby *arm;                              /* 0x00 */
    Moby *button1;                          /* 0x04 */
    Moby *button2;                          /* 0x08 */
    Moby *camera;                           /* 0x0C */
} StatueOnParams;

extern int LEVEL_CheckDontRespawnMoby__FP4Moby(Moby *moby);

int Lvl01ButtonHandlerStatueOn_Init__FP4Moby(Moby *self)
{
    StatueOnParams *params = self->params;

    if (params->arm != 0 && params->camera != 0) {
        if (LEVEL_CheckDontRespawnMoby__FP4Moby(params->button1)) {
            return -1;
        }
        return 1;
    }
    return 0;
}
