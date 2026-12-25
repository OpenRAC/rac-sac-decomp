/* ArenaSpiderBot_Update__FP4Mobyf -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the state machine of the spider bot. The big variant is updated at two
 * thirds of its size and scaled back afterwards.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct EnemyData {
    char pad_00[0x20];
    unsigned int statsId;           /* 0x20 */
    char pad_24[0x10];
} EnemyData;

typedef struct MobyType {
    int unk_00;
    EnemyData *forms;               /* 0x04 */
} MobyType;

typedef struct SpiderBotState {
    char pad_000[0x128];
    char machine[4];                /* 0x128 */
} SpiderBotState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    SpiderBotState *state;          /* 0x58 */
} Moby;

extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *matrix, float x, float y, float z);
extern void Update__17ArenaStateMachinef(void *machine, float elapsed);

void ArenaSpiderBot_Update__FP4Mobyf(Moby *self, float elapsed)
{
    SpiderBotState *state = self->state;
    int isBig = self->type->forms[self->form].statsId == 0x678A6238;

    if (isBig)
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 2.0f / 3.0f, 2.0f / 3.0f, 2.0f / 3.0f);
    Update__17ArenaStateMachinef(state->machine, elapsed);
    if (isBig)
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 1.5f, 1.5f, 1.5f);
}
