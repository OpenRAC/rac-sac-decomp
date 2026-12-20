/* GCS_MissileInit__FPCPC8MobyForm -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks a pointer list and creates one LWMODEL file per entry, each in its
 * own 0x14-byte-stride row of a static table; the table is entered at its base.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0FB750.c.
 */

typedef struct MobyForm {
    char pad_00[4];
    const void *geom_04;
} MobyForm;

typedef struct LWFileSlot {
    char pad_00[0x14];
} LWFileSlot;

extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(LWFileSlot *file, const void *geom);
extern LWFileSlot D_L24_003A5A68[];

void GCS_MissileInit__FPCPC8MobyForm(const MobyForm *const *forms)
{
    int i;

    for (i = 0; i < 2; i++) {
        LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(&D_L24_003A5A68[i], forms[i]->geom_04);
    }
}
