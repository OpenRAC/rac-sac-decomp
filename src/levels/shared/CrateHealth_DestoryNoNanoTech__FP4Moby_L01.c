/* CrateHealth_DestoryNoNanoTech__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks a health crate without leaving nanotech: the power-up inside is destroyed
 * first, then the crate breaks and is deleted.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int value;
} SOUND_ASSET_HANDLE;

struct Moby;

typedef struct CrateParams {
    char pad_00[0x10];
    struct Moby *powerup;       /* 0x10 */
} CrateParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x18];
    CrateParams *params;        /* 0x54 */
} Moby;

extern SOUND_ASSET_HANDLE D_L01_003ACAD8;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void CrateShared_Break__FP4Moby(Moby *moby);
extern void CrateChunkController_EmitChunks__FPC7MATRIX49CrateType(Moby *moby, int type);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);
extern void CrateHealth_Delete__FP4MobybT1(Moby *moby, int flag, int skipNotify);

void CrateHealth_DestoryNoNanoTech__FP4Moby(Moby *self)
{
    CrateParams *params = self->params;

    if (params->powerup != 0) {
        MOBY_DestroyMoby__FP4MobybN21(params->powerup, 0, 1, 1);
        params->powerup = 0;
    }
    CrateShared_Break__FP4Moby(self);
    CrateChunkController_EmitChunks__FPC7MATRIX49CrateType(self, 2);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L01_003ACAD8, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    CrateHealth_Delete__FP4MobybT1(self, 0, 0);
}
