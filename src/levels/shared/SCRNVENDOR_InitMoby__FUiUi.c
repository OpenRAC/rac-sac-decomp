/* SCRNVENDOR_InitMoby__FUiUi -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the moby type and the form with the given ids and makes that form the
 * one the vendor screen shows.  Returns whether it was found.
 * The last test, of the form just stored, is always true; the retail code computes it too.
 */

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;            /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x28];
    unsigned int id;            /* 0x30 */
    char pad_34[0x14];
    unsigned char numForms;     /* 0x48 */
    char pad_49[0x7];
} MobyType;

typedef struct UberBOG {
    char pad_00[0x34];
    MobyType *types;            /* 0x34 */
    int numTypes;               /* 0x38 */
} UberBOG;

extern UberBOG *G_UberBOG;
extern MobyForm *D_L01_003A99F8;

int SCRNVENDOR_InitMoby__FUiUi(unsigned int typeId, unsigned int formId)
{
    MobyType *type;
    MobyType *typeEnd;
    MobyForm *form;
    MobyForm *formEnd;

    if (typeId == 0)
        return 0;

    type = G_UberBOG->types;
    typeEnd = type + G_UberBOG->numTypes;
    while (1) {
        if (type == typeEnd)
            return 0;
        if (type->id == typeId)
            break;
        type++;
    }

    form = type->forms;
    if (form == 0)
        return 0;
    formEnd = form + type->numForms;
    while (1) {
        if (form == formEnd)
            return 0;
        if (form->id == formId)
            break;
        form++;
    }
    D_L01_003A99F8 = form;
    return D_L01_003A99F8 != 0;
}
