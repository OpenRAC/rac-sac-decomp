/* PowerupHealthVehicle_PickupBang__FP4Moby -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the pickup sound of a health powerup and spawns four flames just above it.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct SOUND_ASSET_HANDLE { int handle; } SoundHandle;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} Moby;

extern SoundHandle g_globalSoundHandle[];
extern const VEC3 G_ZeroVector;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume,
    float pitch, int b, float distance, unsigned char c, int d);
extern void *SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(unsigned int system, const VEC3 *pos,
    const VEC3 *velocity, float drag, float size, unsigned int color, unsigned int colorEnd, float life, float spin,
    float sizeEnd, void *mtx, int blend, unsigned int flags);

static __inline__ const SoundHandle *Sound(int i) { return &g_globalSoundHandle[i]; }

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

void PowerupHealthVehicle_PickupBang__FP4Moby(Moby *self)
{
    VEC3 pos;

    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, Sound(2), 1.0f, 1.0f, 1, 1.0f, 0, 0);
    Copy(&pos, &self->pos);
    pos.y += 0.5f;
    SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(3, &pos, &G_ZeroVector, 0.0f, 0.4f,
        0xFFFF8080, 0xFF8080, 0.2f, -0.75f, 0.1f, 0, 1, 0x7E);
    SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(2, &pos, &G_ZeroVector, 0.0f, 0.4f,
        0xFFFF8080, 0xFF8080, 0.2f, -0.75f, 0.1f, 0, 3, 0x7E);
    SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(2, &pos, &G_ZeroVector, 0.0f, 0.4f,
        0xFFFF8080, 0xFF8080, 0.2f, -0.75f, 0.1f, 0, 3, 0x7E);
    SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(1, &pos, &G_ZeroVector, 0.0f, 0.2f,
        0xFFFF8080, 0xFF8080, 0.2f, -0.15f, 0.1f, 0, 3, 0x108);
}
