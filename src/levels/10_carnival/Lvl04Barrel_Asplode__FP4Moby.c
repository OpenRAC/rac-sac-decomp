/* Lvl04Barrel_Asplode__FP4Moby -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the barrel up: smoke, shrapnel with a smoke puff on every emitted
 * piece, the explosion sound and a splash of goo.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct {
    char pad_00[0xC];
    float radius;               /* 0x0C */
} BoundingSphere;

typedef struct {
    char pad_00[0x34];
} ApeGeomDef;

typedef struct {
    char pad_00[0x20];
    ApeGeomDef *geoms;          /* 0x20 */
    char pad_24[4];
    int count;                  /* 0x28 */
} LWSHRAPNEL_Group;

typedef struct {
    char pad_00[0x8C];
    unsigned int sound;         /* 0x8C */
} BarrelState;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x58 - 0x3C];
    BarrelState *state;         /* 0x58 */
} Moby;

extern LWSHRAPNEL_Group D_L10_003B6078;
extern SOUND_ASSET_HANDLE D_L10_003B2558;
extern char D_L10_002AED20[];

extern void BREAKABLE_EmitSmokeCenter__FPC4VEC3f(const VEC3 *pos, float size);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float size);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(LWSHRAPNEL_Group *group, const Moby *moby, const VEC3 **pieces);
extern const BoundingSphere *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const void *file, const ApeGeomDef *geom);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float distance, unsigned char priority, int flag);
extern void GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(void *matrix, const void *config);

void Lvl04Barrel_Asplode__FP4Moby(Moby *self)
{
    BarrelState *state = self->state;
    const VEC3 *pieces[16];
    int i;

    BREAKABLE_EmitSmokeCenter__FPC4VEC3f(&self->pos, 0.5f);
    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(&D_L10_003B6078, self, pieces);
    for (i = 0; i < D_L10_003B6078.count; i++) {
        const VEC3 *piece = pieces[i];

        if (piece != 0) {
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(piece, LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(&D_L10_003B6078.geoms[i], 0)->radius);
        }
    }
    if (state->sound != 0) {
        MOBY_StopSound__FUi(state->sound);
    }
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L10_003B2558, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(self, D_L10_002AED20);
}
