/* SnowmobileMine_Explode__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows up a snowmobile mine, with a sound on the snowboard level.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;                   /* 0x00 */
    unsigned int word_04;                   /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} Moby;

extern int G_levelId;
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern const SOUND_ASSET_HANDLE *Snowmobile_GetSound__F15SnowmobileSound(int sound);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *handle, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void SnowmobileMine_Explode__FP4Moby(Moby *self)
{
    const VEC3 *pos = &self->pos;

    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0, pos);
    if (G_levelId == 8) {
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(Snowmobile_GetSound__F15SnowmobileSound(5), pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
