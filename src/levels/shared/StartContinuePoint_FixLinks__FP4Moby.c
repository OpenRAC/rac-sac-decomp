/* StartContinuePoint_FixLinks__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * On the first start or a reset of the level, makes the linked moby the continue
 * point.
 */

typedef struct ContinuePointParams ContinuePointParams;

typedef struct Moby {
    float matrix[4][4];             /* 0x00 */
    char pad_40[0x14];
    ContinuePointParams *params;    /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

struct ContinuePointParams {
    MobyLink link;                  /* 0x00 */
    unsigned char index;            /* 0x04 */
};

extern unsigned char g_moby_firstInit;
extern unsigned char g_moby_resetInit;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void LEVEL_SetContinuePoint__FPC7MATRIX4UcUib(const void *matrix, unsigned char index,
                                                     unsigned int door, int save);

void StartContinuePoint_FixLinks__FP4Moby(Moby *self)
{
    if (g_moby_firstInit || g_moby_resetInit) {
        ContinuePointParams *params = self->params;

        if (MOBY_InitMobyLink__FP8MobyLinkb(&params->link, 0)) {
            Moby *point = params->link.moby;

            LEVEL_SetContinuePoint__FPC7MATRIX4UcUib(point->matrix, params->index, point->door, 0);
        }
    }
}
