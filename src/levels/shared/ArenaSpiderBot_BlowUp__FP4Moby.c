/* ArenaSpiderBot_BlowUp__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the spider bot up: an explosion effect at its position and its sound.
 * The result of the sound call is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;


typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern const SOUND_ASSET_HANDLE D_L03_003D7E08;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);

void ArenaSpiderBot_BlowUp__FP4Moby(Moby *self)
{
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x15, &self->pos);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003D7E08, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
