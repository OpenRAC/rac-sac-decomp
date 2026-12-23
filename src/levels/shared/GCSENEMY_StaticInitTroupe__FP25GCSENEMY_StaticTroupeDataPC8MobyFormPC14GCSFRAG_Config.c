/* GCSENEMY_StaticInitTroupe__FP25GCSENEMY_StaticTroupeDataPC8MobyFormPC14GCSFRAG_Config -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the shared data of a static enemy troupe: a plain material and the
 * model file built from the form's geometry.
 */

typedef struct LWMODEL_Material {
    int handle;                             /* 0x00 */
} LWMODEL_Material;

typedef struct LWMODEL_File {
    char pad_00[0x1C];
} LWMODEL_File;

typedef struct GCSENEMY_StaticTroupeData {
    LWMODEL_Material material;              /* 0x00 */
    LWMODEL_File model;                     /* 0x04 */
} GCSENEMY_StaticTroupeData;

typedef struct MobyForm {
    int unk_00;                             /* 0x00 */
    const void *geom;                       /* 0x04 */
} MobyForm;

extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(LWMODEL_Material *material,
    unsigned int a, unsigned int b, int c);
extern void LWMODEL_MaterialReset__FP16LWMODEL_Material(LWMODEL_Material *material);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(LWMODEL_File *file,
    const void *geom);

void GCSENEMY_StaticInitTroupe__FP25GCSENEMY_StaticTroupeDataPC8MobyFormPC14GCSFRAG_Config(
    GCSENEMY_StaticTroupeData *data, const MobyForm *form, const void *fragConfig)
{
    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(&data->material, 0xFFFFFFFF, 0xFFFFFFFF, 0);
    LWMODEL_MaterialReset__FP16LWMODEL_Material(&data->material);
    LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(&data->model, form->geom);
}
