/* AcidFountain_GetFormInfo__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the settings of the fountain's current form; an unknown form gets
 * the first entry.
 */

typedef struct AcidFountainFormInfo {
    unsigned int formId;            /* 0x00 */
    unsigned int textureAsset;      /* 0x04 */
    int texture;                    /* 0x08 */
    char pad_0C[0x4];
    int unk_10;                     /* 0x10 */
    char pad_14[0x30];
} AcidFountainFormInfo;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

extern AcidFountainFormInfo D_L07_0025AB48[2];

AcidFountainFormInfo *AcidFountain_GetFormInfo__FP4Moby(Moby *moby)
{
    unsigned int formId = moby->type->forms[moby->form].id;
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (D_L07_0025AB48[i].formId == formId)
            return &D_L07_0025AB48[i];
    }
    return D_L07_0025AB48;
}
