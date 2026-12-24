/* ArenaReaperBeast_Update__FP4Mobyf -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the beast's state machine; the large form of the beast is brought back to
 * normal scale during the update.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id; /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms; /* 0x04 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;     /* 0x00 */
    MobyType *type;     /* 0x40 */
    unsigned char form; /* 0x44 */
    char pad_45[0x13];
    struct ArenaReaperBeast *state; /* 0x58 */
} Moby;

typedef struct ArenaReaperBeast {
    char pad_00[0x88];
    int machine; /* 0x88 */
} ArenaReaperBeast;

extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *matrix, float x, float y, float z);
extern void Update__17ArenaStateMachinef(void *machine, float dt);

void ArenaReaperBeast_Update__FP4Mobyf(Moby *moby, float dt)
{
    ArenaReaperBeast *beast = moby->state;
    int large = moby->type->forms[moby->form].id == 0x93DC5219;

    if (large)
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &moby->matrix, 0.625f, 0.625f, 0.625f);
    Update__17ArenaStateMachinef(&beast->machine, dt);
    if (large)
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &moby->matrix, 1.6f, 1.6f, 1.6f);
}
