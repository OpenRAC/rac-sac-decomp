/* DirtTrail_SystemInit__Fv -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the dirt trail's model once, from the matching form of its moby type.
 */

typedef struct MobyForm {
    char pad_00[4];
    void *geom;                     /* 0x04 */
    char pad_08[0x18];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms;         /* 0x48 */
} MobyType;

extern unsigned char D_L27_0020C1B0;
extern char D_L27_00342888[];
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(void *file, const void *geom);

void DirtTrail_SystemInit__Fv(void)
{
    MobyType *type;
    unsigned int i;

    if (D_L27_0020C1B0)
        return;
    type = MOBY_GetType__FUi(0x69657FF4);
    if (type == 0)
        return;
    for (i = 0; i < type->numForms; i++) {
        if (type->forms[i].id == 0xF3EE9D3E) {
            D_L27_0020C1B0 = 1;
            LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(D_L27_00342888, type->forms[i].geom);
            break;
        }
    }
}
