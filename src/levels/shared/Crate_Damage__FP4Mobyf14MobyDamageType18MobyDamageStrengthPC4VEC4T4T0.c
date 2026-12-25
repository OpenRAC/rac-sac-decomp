/* Crate_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles a hit on a plain crate: some damage types are ignored, two vaporize the
 * crate, and every other one breaks it into chunks. Both ways release its bolts.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int value;
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x1E];
    unsigned int flags;         /* 0x64 */
} Moby;

struct VEC4;

extern char g_crate[];
extern SOUND_ASSET_HANDLE D_L01_003ACAC8;

extern void CrateShared_NotifyDestroyed__FP18CrateShared_TroupeP4Moby(void *troupe, Moby *moby);
extern void LEVEL_DontRespawnMobyImmediate__FP4Moby(Moby *moby);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);
extern void CrateShared_Break__FP4Moby(Moby *moby);
extern void CrateChunkController_EmitChunks__FPC7MATRIX49CrateType(Moby *moby, int type);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void BoltController_SpewBolts__FP4Moby(Moby *moby);
extern void MOBY_VaporizeMoby__FP4Moby(Moby *moby);

int Crate_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float amount, int type, int strength, const struct VEC4 *pos, const struct VEC4 *dir, Moby *source)
{
    if (!(self->flags & 1) || type == 6 || type == 7) {
        return 1;
    }
    CrateShared_NotifyDestroyed__FP18CrateShared_TroupeP4Moby(g_crate, self);
    LEVEL_DontRespawnMobyImmediate__FP4Moby(self);
    if (type != 9 && type != 10) {
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L01_003ACAC8, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        CrateShared_Break__FP4Moby(self);
        CrateChunkController_EmitChunks__FPC7MATRIX49CrateType(self, 0);
        BoltController_SpewBolts__FP4Moby(self);
        self->mode = 2;
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        BoltController_SpewBolts__FP4Moby(self);
        MOBY_VaporizeMoby__FP4Moby(self);
    }
    return 3;
}
