/* JackChaseBomb_Explode__FP4Moby -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a thrown bomb explode: hurts what is near it, shows the explosion a little above it, plays its
 * sound and removes the bomb.
 *
 * DestroyMoby takes the address of the pointer to the object, and the compiler removes that step. The
 * retail code shows it only in an order: the reads of the bomb's place stay behind the stores of the raised
 * place. Where the engine keeps such a pointer it also clears it; here nothing would show that.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} Moby;

extern const VEC3 G_UpVector;
extern const SOUND_ASSET_HANDLE D_L10_003B1CA8;

extern unsigned int GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(const VEC3 *center,
    float radius, float damage, Moby *source, unsigned int include, unsigned int exclude, unsigned int mask, int type,
    int strength, unsigned int flags);

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);

extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound,
    const VEC3 *pos, float volume, float pitch, int loop, float a, float b, float c);

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    float x = b->x * scale;
    float y = b->y * scale;
    float z = b->z * scale;

    out->x = a->x + x;
    out->y = a->y + y;
    out->z = a->z + z;
}

static __inline__ void DestroyMoby(Moby **moby)
{
    MOBY_DestroyMoby__FP4MobybN21(*moby, 1, 1, 1);
}

void JackChaseBomb_Explode__FP4Moby(Moby *moby)
{
    VEC3 pos;

    GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(&moby->pos, 1.25f, 1.0f, moby, 0x29, 1,
        0x2A, 0, 0, 0);
    AddScaled(&pos, &moby->pos, &G_UpVector, 0.25f);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0, &pos);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L10_003B1CA8, &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f,
        1.0f);
    DestroyMoby(&moby);
}
