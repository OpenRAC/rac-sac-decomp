/* CrateAmmo_DestoryNoAmmo__FP4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks an ammo crate without leaving ammo: chunks for its kind, the break sound,
 * then the crate is deleted. The result of the sound call is not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int value;
} SOUND_ASSET_HANDLE;

typedef struct CrateParams {
    char pad_00[0x12];
    unsigned char ammoType;     /* 0x12 */
} CrateParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x18];
    CrateParams *params;        /* 0x54 */
} Moby;

struct MATRIX4;

extern SOUND_ASSET_HANDLE D_L01_003ACAD0;

extern void CrateShared_Break__FP4Moby(Moby *moby);
extern void CrateChunkController_EmitChunks__FPC7MATRIX49CrateType(const struct MATRIX4 *matrix, int type);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);
extern void CrateAmmo_Delete__FP4MobybT0T1(Moby *moby, int flag, Moby *powerup, int destroyed);

void CrateAmmo_DestoryNoAmmo__FP4Moby(Moby *self)
{
    if (self->params->ammoType == 0x11) {
        CrateChunkController_EmitChunks__FPC7MATRIX49CrateType((const struct MATRIX4 *)self, 4);
    } else {
        CrateChunkController_EmitChunks__FPC7MATRIX49CrateType((const struct MATRIX4 *)self, 3);
    }
    CrateShared_Break__FP4Moby(self);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L01_003ACAD0, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    CrateAmmo_Delete__FP4MobybT0T1(self, 0, 0, 0);
}
