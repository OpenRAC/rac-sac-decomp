/* VehicleMissile_Detonate__FP4Moby -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the missile up: stops its flight sound, damages what is near, praises a hit
 * and destroys the missile.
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

typedef struct MissileState {
    char pad_00[0x14];
    unsigned int sound;             /* 0x14 */
} MissileState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    MissileState *state;            /* 0x58 */
} Moby;

extern SoundHandle g_l09rSoundHandle[];

static __inline__ const SoundHandle *Sound(int i)
{
    return &g_l09rSoundHandle[i];
}

extern void VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos,
    int *group, Moby **section);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
    const SoundHandle *sound, float volume, float pitch, int is3D, float distance,
    unsigned char priority, int looped);
extern int GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
    const VEC3 *pos, float radius, float damage, Moby *moby, unsigned int types,
    unsigned int unk_5, unsigned int unk_6, int damageType, int strength, unsigned int groups);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int unk_3,
    int unk_4);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int unk_1, int unk_2, int unk_3);

void VehicleMissile_Detonate__FP4Moby(Moby *moby)
{
    MissileState *state = moby->state;
    VEC3 colPos;
    int group;

    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&colPos, &moby->pos, &group, 0);
    MOBY_StopSound__FUi(state->sound);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(21), 1.0f, 1.0f,
        1, 1.0f, 0, 0);
    if (GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(&colPos,
            3.0f, 2.0f, moby, 0x29, 1, 0x2E3E, 0, 2, (1 << group) & 1)) {
        HUDHELP_showHelp__FPCciUibT3("ht_bullseye", -0x192, 0xFFFFFFFF, 0, 0);
    }
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(3, &moby->pos);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
