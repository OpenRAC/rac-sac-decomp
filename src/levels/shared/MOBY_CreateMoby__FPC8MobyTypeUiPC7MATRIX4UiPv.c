/* MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv -- 616 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a free moby of the given type and form from the type's pool, places it
 * and initializes it. Returns null when there is none or it fails to start.
 */

typedef struct { float elements[16]; } MATRIX4;

typedef struct MobyForm {
    char pad_00[8];
    int field_08;                           /* 0x08 */
    char pad_0C[0x14];
    unsigned int id;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct Moby;

typedef struct MobyType {
    int field_00;
    MobyForm *forms;                        /* 0x04 */
    int field_08;
    struct Moby *mobys;                     /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                           /* 0x3C */
    char pad_40[8];
    unsigned char numForms;                 /* 0x48 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0x1F];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0x18];
} Moby;

extern const MATRIX4 g_identityMatrix;
extern int MOBY_ChangeForm__FP4MobyUi(Moby *moby, unsigned int form);
extern int MOBY_InitializeMoby__FP4MobyPC7MATRIX4UiPv(Moby *moby, const MATRIX4 *matrix, unsigned int mode, void *params);

Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int form, const MATRIX4 *matrix, unsigned int mode, void *params)
{
    int anyForm = 1;
    unsigned int index = 0;
    Moby *end = type->mobys + type->numMobys;
    Moby *moby;

    if (type->numForms != 0) {
        unsigned int numForms = type->numForms;
        const MobyForm *forms = type->forms;

        for (; index < numForms; index++) {
            if (forms[index].id == form) {
                anyForm = forms[index].field_08 == 0;
                break;
            }
        }
        if (index == numForms) {
            return 0;
        }
    }
    for (moby = type->mobys; moby != end; moby++) {
        if ((moby->flags & 7) == 0 && moby->type != 0 && (anyForm || moby->form == index)) {
            moby->form = index;
            if (moby->type->forms != 0) {
                if (matrix != 0) {
                    moby->matrix = *matrix;
                } else {
                    moby->matrix = g_identityMatrix;
                }
                MOBY_ChangeForm__FP4MobyUi(moby, moby->type->forms[moby->form].id);
            }
            if (!MOBY_InitializeMoby__FP4MobyPC7MATRIX4UiPv(moby, matrix, mode, params)) {
                break;
            }
            return moby;
        }
    }
    return 0;
}
