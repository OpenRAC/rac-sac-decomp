/* Level04GondolaSegmentController_FixLinks__FP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the segment's three links on the first or a reset initialisation, then
 * sets the continue point: the first linked moby, or, once global flag 200 is set,
 * the second one with the door of the third. In that case it also selects Qwark's
 * segment of the chase.
 */

typedef struct MATRIX4 {
    float m[4][4];                  /* 0x00 */
} MATRIX4;

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

typedef struct SegmentLinks {
    MobyLink start;                 /* 0x00 */
    MobyLink point;                 /* 0x04 */
    MobyLink doorMoby;              /* 0x08 */
} SegmentLinks;

typedef struct PointParams {
    char pad_00[8];
    unsigned char continueId;       /* 0x08 */
} PointParams;

typedef struct PointVars {
    char pad_00[4];
    unsigned char unk_04;           /* 0x04 */
} PointVars;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    void *params;                   /* 0x54 */
    void *vars;                     /* 0x58 */
    unsigned int door;              /* 0x5C */
} Moby;

extern unsigned char g_moby_firstInit;
extern unsigned char g_moby_resetInit;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern void LEVEL_SetContinuePoint__FPC7MATRIX4UcUib(const MATRIX4 *matrix, unsigned char id, unsigned int door, int save);
extern void Lvl04GondolaChaseCtrl_SetQwarkSegment__Fv(void);

void Level04GondolaSegmentController_FixLinks__FP4Moby(Moby *self)
{
    if (g_moby_firstInit || g_moby_resetInit) {
        SegmentLinks *links = self->params;

        if (MOBY_InitMobyLink__FP8MobyLinkb(&links->start, 0)
            && MOBY_InitMobyLink__FP8MobyLinkb(&links->point, 0)
            && MOBY_InitMobyLink__FP8MobyLinkb(&links->doorMoby, 0)) {
            if (!GLOBAL_GetFlag__FUiUc(200, 0xFF)) {
                LEVEL_SetContinuePoint__FPC7MATRIX4UcUib(&links->start.moby->matrix, 0, links->start.moby->door, 0);
            } else {
                Moby *point = links->point.moby;
                PointParams *params = point->params;
                PointVars *vars = point->vars;

                LEVEL_SetContinuePoint__FPC7MATRIX4UcUib(&point->matrix, params->continueId, links->doorMoby.moby->door, 0);
                vars->unk_04 = 1;
                Lvl04GondolaChaseCtrl_SetQwarkSegment__Fv();
            }
        }
    }
}
