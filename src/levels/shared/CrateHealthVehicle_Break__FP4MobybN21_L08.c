/* CrateHealthVehicle_Break__FP4MobybN21 -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks a vehicle health crate: unless it is removed silently, plays the
 * break effects and sound, then deletes the crate. Always returns 1.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int value;
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L08_00321988;

extern void CrateShared_Break__FP4Moby(Moby *m);
extern void CrateChunkController_EmitChunks__FPC7MATRIX49CrateType(Moby *m, int type);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *handle, const VEC3 *pos, float volume, float pitch,
    int flag, float a, float b, float c);
extern void CrateHealthVehicle_Delete__FP4MobybT1(Moby *self, int flag, int destroy);

int CrateHealthVehicle_Break__FP4MobybN21(Moby *self, int flag, int silent, int destroy)
{
    if (!silent) {
        CrateShared_Break__FP4Moby(self);
        CrateChunkController_EmitChunks__FPC7MATRIX49CrateType(self, 2);
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
            &D_L08_00321988, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
    CrateHealthVehicle_Delete__FP4MobybT1(self, flag, destroy);
    return 1;
}
