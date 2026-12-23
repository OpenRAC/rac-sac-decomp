/* Arena2Cart_Asplode__FP4Moby -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the cart into shrapnel, with smoke at its center and on every piece.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x8];
    unsigned char form; /* 0x44 */
} Moby;

typedef struct {
    char pad_00[0x34];
} LWMODEL_File;

typedef struct {
    char pad_00[0x20];
    LWMODEL_File *models; /* 0x20 */
    char pad_24[0x4];
    int numPieces; /* 0x28 */
    char pad_2C[0x8];
} LWSHRAPNEL_Group;

struct ApeGeomDef;

extern LWSHRAPNEL_Group D_L09_003DA6E0[2];

extern void BREAKABLE_EmitSmokeCenter__FPC4VEC3f(const VEC3 *pos, float size);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float size);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(
    LWSHRAPNEL_Group *group, const Moby *moby, const VEC3 **pieces);
extern const VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
    const LWMODEL_File *model, const struct ApeGeomDef *geom);

void Arena2Cart_Asplode__FP4Moby(Moby *self)
{
    const VEC3 *pieces[16];
    int form;
    int i;

    BREAKABLE_EmitSmokeCenter__FPC4VEC3f(&self->pos, 0.5f);
    form = self->form;
    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(&D_L09_003DA6E0[form], self, pieces);
    for (i = 0; i < D_L09_003DA6E0[form].numPieces; i++) {
        const VEC3 *piece = pieces[i];

        if (piece != 0) {
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(piece,
                LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
                    &D_L09_003DA6E0[form].models[i], 0)->w);
        }
    }
}
