/* Lvl02Controller_FixLinks__FP4Moby -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the level controller and, once the bot challenges are done,
 * moves the continue point to the linked object.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int id;                /* 0x5C */
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct ControllerParams {
    MobyLink players[5];            /* 0x00, one per challenge */
    MobyLink continuePoint;         /* 0x14 */
    MobyLink carSpawner;            /* 0x18 */
} ControllerParams;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern int LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(MATRIX4 *matrix, unsigned int *id,
                                                    unsigned char *index);
extern void LEVEL_SetContinuePoint__FPC7MATRIX4UcUib(const MATRIX4 *matrix, unsigned char index,
                                                     unsigned int id, int save);

void Lvl02Controller_FixLinks__FP4Moby(Moby *self)
{
    ControllerParams *params = self->params;
    unsigned int i;

    for (i = 0; i < 5; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->players[i], 0);
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->continuePoint, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->carSpawner, 0);
    if (GLOBAL_GetFlag__FUiUc(0xA9, 0xFF) == 1) {
        MATRIX4 matrix;
        unsigned char index;
        unsigned int id;

        if (!LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(&matrix, &id, &index)
            || id != params->continuePoint.moby->id) {
            LEVEL_SetContinuePoint__FPC7MATRIX4UcUib(&params->continuePoint.moby->matrix, 0,
                                                     params->continuePoint.moby->id, 0);
        }
    }
}
