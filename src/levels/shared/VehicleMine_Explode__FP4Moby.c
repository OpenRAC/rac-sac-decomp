/* VehicleMine_Explode__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the mine up and destroys it; in level 8 it also plays the explosion sound,
 * which depends on whether gadget 12 is transformed. The result of the sound call is
 * dropped.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SoundHandle {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SoundHandle;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

extern int G_levelId;
extern SoundHandle D_L08_00321C48[];
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int GADGET_IsTransformed__FUi(unsigned int id);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *sound,
    const VEC3 *pos, float volume, float pitch, int unk_4, float unk_5, float unk_6, float unk_7);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int unk_1, int unk_2, int unk_3);

/* The explosion sounds: one for the normal and one for the transformed gadget. */
static __inline__ const SoundHandle *GetSound(int transformed)
{
    return &D_L08_00321C48[transformed];
}

void VehicleMine_Explode__FP4Moby(Moby *self)
{
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0, &self->pos);
    if (G_levelId == 8) {
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
            GetSound(GADGET_IsTransformed__FUi(12) != 0), &self->pos, 1.0f, 1.0f, 1, 1.0f,
            1.0f, 1.0f);
    }
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
