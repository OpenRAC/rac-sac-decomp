/* Level08ShipBreach_Explode__FP4Moby -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the ship breach up: emits the explosion beside it, throws its shrapnel,
 * plays the sound and destroys the moby.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Moby;

typedef struct SoundHandle {
    unsigned int word_00;       /* 0x00 */
    unsigned int word_04;       /* 0x04 */
} SoundHandle;

extern const VEC3 D_L22_002BB178;
extern const SoundHandle D_L22_003C1FA8;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const void *m, unsigned int id);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void Level08ShipBreach_Explode__FP4Moby(Moby *self)
{
    VEC3 pos;

    Add(&pos, &self->pos, &D_L22_002BB178);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x15, &pos);
    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(self, 0xC1B4CBD0);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003C1FA8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
