/* BreakableBuilding_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the building: emits its shrapnel with smoke on every piece, removes
 * the shrubs attached to it, destroys the moby and plays the collapse sound.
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
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x17];
    unsigned char flags;    /* 0x53 */
} Shrub;

typedef struct {
    Shrub *shrubs[4];
} BreakableBuildingParams;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[8];
    unsigned char form;     /* 0x44 */
    char pad_45[0xF];
    BreakableBuildingParams *params;    /* 0x54 */
} Moby;

typedef struct {
    char pad_00[0x34];
} LWMODEL_File;

typedef struct {
    char pad_00[0x20];
    LWMODEL_File *models;   /* 0x20 */
    char pad_24[4];
    int count;              /* 0x28 */
    char pad_2C[8];
} LWSHRAPNEL_Group;

extern LWSHRAPNEL_Group D_L05_003371B8[];

extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(LWSHRAPNEL_Group *group, const Moby *moby, const VEC3 **positions);
extern VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const LWMODEL_File *model, const void *def);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float radius);
extern void SHRUB_DisableCollision__FP5Shrub(Shrub *shrub);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);

int BreakableBuilding_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *direction,
    Moby *source)
{
    BreakableBuildingParams *params = self->params;
    LWSHRAPNEL_Group *group = &D_L05_003371B8[self->form];
    const VEC3 *positions[16];
    int i;
    unsigned int j;

    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(group, self, positions);
    for (i = 0; i < group->count; i++) {
        const VEC3 *piece = positions[i];

        if (piece != 0) {
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(
                piece,
                LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(&group->models[i], 0)->w);
        }
    }
    for (j = 0; j < 4; j++) {
        Shrub *shrub = params->shrubs[j];

        if (shrub != 0) {
            shrub->flags &= ~1;
            SHRUB_DisableCollision__FP5Shrub(shrub);
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x19, &shrub->pos);
        }
    }
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x1049C431, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    return 0;
}
