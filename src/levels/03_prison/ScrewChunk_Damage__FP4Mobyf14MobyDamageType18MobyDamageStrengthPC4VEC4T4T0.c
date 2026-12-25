/* ScrewChunk_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the chunk apart: emits smoke at its centre and at each shrapnel piece,
 * plays the breaking sound, destroys the moby and, when the player owns gadget
 * 0x1B, throws out five bolts. The bounding sphere of each piece is asked for
 * without a geometry, so the call returns the sphere that was stored last.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct ChunkState {
    char pad_00[0x20];
    int sound;                      /* 0x20 */
} ChunkState;

typedef struct Moby {
    VEC4 matrix[3];                 /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float field_3C;
    void *type;                     /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    ChunkState *state;              /* 0x58 */
} Moby;

typedef struct LWMODEL_File {
    char pad_00[0x34];
} LWMODEL_File;

typedef struct ApeGeomDef ApeGeomDef;

typedef struct Sphere {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x20];
    LWMODEL_File *pieces;           /* 0x20 */
    char pad_24[0x04];
    int numPieces;                  /* 0x28 */
    char pad_2C[0x08];
} LWSHRAPNEL_Group;

typedef struct SoundHandle SoundHandle;

extern LWSHRAPNEL_Group D_L03_003DD890[];
extern SoundHandle D_L03_003DAA88;
extern void BREAKABLE_EmitSmokeCenter__FPC4VEC3f(const VEC3 *pos, float size);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float size);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(LWSHRAPNEL_Group *group, const Moby *moby, const VEC3 **positions);
extern const Sphere *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const LWMODEL_File *file, const ApeGeomDef *geom);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern void BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(const Moby *moby, unsigned int count);

int ScrewChunk_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    const VEC3 *positions[16];
    ChunkState *state = self->state;
    int form;
    int i;

    BREAKABLE_EmitSmokeCenter__FPC4VEC3f(&self->pos, 0.5f);
    form = self->form;
    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(&D_L03_003DD890[form], self, positions);
    for (i = 0; i < D_L03_003DD890[form].numPieces; i++) {
        const VEC3 *piece = positions[i];

        if (piece != 0) {
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(piece,
                LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(&D_L03_003DD890[form].pieces[i], 0)->radius);
        }
    }
    state->sound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L03_003DAA88, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    if (GADGET_PlayerHasGadget__FUi(0x1B)) {
        BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(self, 5);
    }
    return 3;
}
