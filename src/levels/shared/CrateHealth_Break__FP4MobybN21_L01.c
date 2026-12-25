/* CrateHealth_Break__FP4MobybN21 -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks a health crate, with chunks and sound unless asked to be silent, then
 * deletes it.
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
} Moby;

extern SOUND_ASSET_HANDLE D_L01_003ACAD8;

extern void CrateShared_Break__FP4Moby(Moby *moby);
extern void CrateChunkController_EmitChunks__FPC7MATRIX49CrateType(Moby *moby, int type);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);
extern void CrateHealth_Delete__FP4MobybT1(Moby *moby, int flag, int skipNotify);

int CrateHealth_Break__FP4MobybN21(Moby *self, int flag, int silent, int skipNotify)
{
    if (!silent) {
        CrateShared_Break__FP4Moby(self);
        CrateChunkController_EmitChunks__FPC7MATRIX49CrateType(self, 2);
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L01_003ACAD8, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
    CrateHealth_Delete__FP4MobybT1(self, flag, skipNotify);
    return 1;
}
