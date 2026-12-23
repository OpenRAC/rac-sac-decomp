/* SpecialBreakable_Init__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the object if the current form of its type has a model with collision data;
 * returns whether it could.
 */

typedef struct FormPart {
    char pad_00[4];
    int unk_04;                             /* 0x04 */
} FormPart;

typedef struct MobyForm {
    char pad_00[4];
    void *unk_04;                           /* 0x04 */
    char pad_08[0x10];
    FormPart *part;                         /* 0x18 */
    char pad_1C[0x18];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0x1F];
    unsigned int flags;                     /* 0x64 */
    unsigned int unk_68;                    /* 0x68 */
} Moby;

int SpecialBreakable_Init__FP4Moby(Moby *moby)
{
    MobyForm *form = &moby->type->forms[moby->form];

    if (form == 0 || form->unk_04 == 0 || form->part == 0 || form->part->unk_04 == 0) {
        return 0;
    }
    moby->unk_68 = 0xFEFFFFFF;
    moby->flags |= 0x40;
    return 1;
}
