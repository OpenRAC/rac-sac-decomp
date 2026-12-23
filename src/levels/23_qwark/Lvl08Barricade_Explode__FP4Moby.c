/* Lvl08Barricade_Explode__FP4Moby -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the barricade up: emits its second shrapnel group with a puff of smoke on
 * every piece, plays the breaking sound and destroys the moby.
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

typedef struct Moby Moby;

typedef struct {
    char pad_00[0x34];
} LWMODEL_File;

typedef struct {
    char pad_00[0x20];
    LWMODEL_File *models;            /* 0x20 */
    char pad_24[4];
    int count;                       /* 0x28 */
    char pad_2C[0xC];
} LWSHRAPNEL_Group;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                        /* 0x30 */
};

extern LWSHRAPNEL_Group D_L23_00340CE0;
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(
    LWSHRAPNEL_Group *group, const Moby *moby, const VEC3 **positions);
extern const VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
    const LWMODEL_File *model, const void *geom);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float radius);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
    unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void Lvl08Barricade_Explode__FP4Moby(Moby *self)
{
    const VEC3 *positions[16];
    int i;

    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(&D_L23_00340CE0, self, positions);
    for (i = 0; i < D_L23_00340CE0.count; i++) {
        const VEC3 *pos = positions[i];

        if (pos != 0) {
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(
                pos, LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(&D_L23_00340CE0.models[i], 0)->w);
        }
    }
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xDE725A7A, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    MOBY_DestroyMoby__FP4MobybN21(self, 0, 0, 0);
}
