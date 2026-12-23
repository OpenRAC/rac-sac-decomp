/* Lvl02BoomSign_Explode__FP4Moby -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the sign up: shrapnel with smoke, a screen flash and a sound, then
 * releases the two linked mobys and destroys the sign.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x8];
    unsigned char form; /* 0x44 */
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    struct BoomSignParams *params; /* 0x54 */
    char pad_58[0xC];
    int flags; /* 0x64 */
} Moby;

typedef struct BoomSignParams {
    char pad_00[0x8];
    Moby *linked[2]; /* 0x08 */
} BoomSignParams;

typedef struct ShrapnelPiece {
    char pad_00[0x34];
} ShrapnelPiece;

typedef struct ShrapnelGroup {
    char pad_00[0x20];
    ShrapnelPiece *pieces; /* 0x20 */
    int unk_24;
    int numPieces; /* 0x28 */
    char pad_2C[0x8];
} ShrapnelGroup;

extern ShrapnelGroup D_L04_003D2F08[];
extern int D_L04_0028A6F4;
extern char g_l2bs_flash_config[];

extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(ShrapnelGroup *group, const Moby *moby, const VEC3 **positions);
extern const VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const void *file, const void *geom);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float radius);
extern void SCREENFLASH_Emit__FiPC19FLASH_EmitterConfig(int system, const void *config);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

void Lvl02BoomSign_Explode__FP4Moby(Moby *self)
{
    const VEC3 *positions[16];
    BoomSignParams *params = self->params;
    ShrapnelGroup *group = &D_L04_003D2F08[self->form];
    int i;
    unsigned int j;

    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(group, self, positions);
    for (i = 0; i < group->numPieces; i++) {
        const VEC3 *pos = positions[i];

        if (pos != 0) {
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(pos, LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(&group->pieces[i], 0)->w);
        }
    }

    SCREENFLASH_Emit__FiPC19FLASH_EmitterConfig(D_L04_0028A6F4, g_l2bs_flash_config);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xA081715C, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);

    for (j = 0; j < 2; j++) {
        Moby *linked = params->linked[j];

        if (linked != 0 && linked->mode == 3) {
            linked->mode = 0;
            linked->flags &= ~0x20;
        }
    }

    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
