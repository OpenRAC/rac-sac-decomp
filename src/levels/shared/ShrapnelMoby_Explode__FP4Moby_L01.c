/* ShrapnelMoby_Explode__FP4Moby -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the object into its flying pieces, with a puff of smoke at each piece
 * when its kind asks for it, and destroys the object.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x44];
    unsigned char form;             /* 0x44 */
} Moby;

typedef struct ApeGeomDef ApeGeomDef;
typedef struct LWSHRAPNEL_Config LWSHRAPNEL_Config;

typedef struct BoundingSphere {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
} BoundingSphere;

typedef struct LWMODEL_File {
    char pad_00[0x34];
} LWMODEL_File;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x20];
    LWMODEL_File *models;           /* 0x20 */
    char pad_24[4];
    int numPieces;                  /* 0x28 */
    char pad_2C[8];
} LWSHRAPNEL_Group;

typedef struct ShrapnelKind {
    unsigned int id;                /* 0x00 */
    LWSHRAPNEL_Config *config;      /* 0x04 */
    unsigned char smoke;            /* 0x08 */
} ShrapnelKind;

extern LWSHRAPNEL_Group D_L01_003B26D8[];
extern ShrapnelKind *D_L01_003B2878[];

extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(
    LWSHRAPNEL_Group *group, const Moby *moby, const VEC3 **positions);
extern const BoundingSphere *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
    const LWMODEL_File *model, const ApeGeomDef *geometry);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *position, float radius);
extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int flag);

void ShrapnelMoby_Explode__FP4Moby(Moby *self)
{
    const VEC3 *positions[16];
    LWSHRAPNEL_Group *group = &D_L01_003B26D8[self->form];
    int i;

    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(group, self, positions);
    if (D_L01_003B2878[self->form]->smoke) {
        for (i = 0; i < group->numPieces; i++) {
            const VEC3 *position = positions[i];

            if (position != 0) {
                BREAKABLE_EmitSmokePiece__FPC4VEC3f(
                    position, LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
                                  &group->models[i], 0)->radius);
            }
        }
    }
    MOBY_DestroyMobyCompletely__FP4Mobyb(self, 1);
}
