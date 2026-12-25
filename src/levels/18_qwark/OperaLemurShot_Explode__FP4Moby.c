/* OperaLemurShot_Explode__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a shot of the lemur: plays its impact sound, spawns a goo splash at its
 * place, clears its timer and puts it in mode 1. The handle that the sound call returns is not used.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char c[8];             /* 0x00 */
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    float matrix[3][4];             /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x2A];
    float timer;                    /* 0x70 */
} Moby;

extern SOUND_ASSET_HANDLE D_L18_0034AFB8;
extern char D_L18_0024CDD8[];

extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *handle,
    const VEC3 *pos, float volume, float pitch, int flag, float f2, float f3, float f4);
extern void GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(void *matrix, const void *config);

void OperaLemurShot_Explode__FP4Moby(Moby *self)
{
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L18_0034AFB8, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(self->matrix, D_L18_0024CDD8);
    self->timer = 0.0f;
    self->mode = 1;
}
