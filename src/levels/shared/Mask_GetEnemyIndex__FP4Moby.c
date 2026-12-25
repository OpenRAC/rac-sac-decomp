/* Mask_GetEnemyIndex__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the entry for an enemy in the table of mask placements, by its type and the
 * model of its current form; an entry without a model fits every form. Returns -1 when there is none.
 */

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int modelHash;         /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x28];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

typedef struct MaskPlacement {
    unsigned int typeId;            /* 0x00 */
    unsigned int modelHash;         /* 0x04 */
    char pad_08[0x14];
} MaskPlacement;

extern const MaskPlacement D_L01_002ACDA8[55];

int Mask_GetEnemyIndex__FP4Moby(const Moby *moby)
{
    unsigned int typeId = moby->type->id;
    unsigned int modelHash = moby->type->forms[moby->form].modelHash;
    unsigned int i;

    for (i = 0; i < 55; i++) {
        if (D_L01_002ACDA8[i].typeId == typeId
            && (D_L01_002ACDA8[i].modelHash == modelHash || D_L01_002ACDA8[i].modelHash == 0)) {
            return i;
        }
    }
    return -1;
}
