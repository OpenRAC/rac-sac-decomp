/* Mask_InitType__FP8MobyType -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the troupes of the pumpkin and the snowman mask from the forms of the mask
 * type that hold their models.
 */

typedef struct ApeGeomDef ApeGeomDef;

typedef struct MobyForm {
    int unk_00;                     /* 0x00 */
    const ApeGeomDef *geomDef;      /* 0x04 */
    char pad_08[0x18];
    unsigned int modelHash;         /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms;         /* 0x48 */
} MobyType;

typedef struct MaskTroupe {
    char pad_00[0x1C];
    const ApeGeomDef *geomDef;      /* 0x1C */
    char pad_20[8];
} MaskTroupe;

extern MaskTroupe D_L01_003B24C8;
extern MaskTroupe D_L01_003B24F0;

extern void Mask_CreateTroupe__FP10MaskTroupePC10ApeGeomDef(MaskTroupe *self, const ApeGeomDef *geomDef);

void Mask_InitType__FP8MobyType(MobyType *type)
{
    int i;

    for (i = 0; i < type->numForms; i++) {
        if (type->forms[i].geomDef != 0) {
            if (type->forms[i].modelHash == 0x327FC1A3) {
                Mask_CreateTroupe__FP10MaskTroupePC10ApeGeomDef(&D_L01_003B24C8, type->forms[i].geomDef);
            } else if (type->forms[i].modelHash == 0xDC347665) {
                Mask_CreateTroupe__FP10MaskTroupePC10ApeGeomDef(&D_L01_003B24F0, type->forms[i].geomDef);
            }
        }
    }
}
