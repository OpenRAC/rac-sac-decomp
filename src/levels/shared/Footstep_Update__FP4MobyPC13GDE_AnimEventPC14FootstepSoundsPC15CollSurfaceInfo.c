/* Footstep_Update__FP4MobyPC13GDE_AnimEventPC14FootstepSoundsPC15CollSurfaceInfo -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the sound of a footstep event of an animation: finds the sound bank that
 * belongs to the surface under the foot and plays its sound for the event.
 * Returns the kind of the event.
 */

typedef struct Moby Moby;
typedef struct GDE_AnimEvent GDE_AnimEvent;
typedef struct FootstepSounds FootstepSounds;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct CollSurfaceInfo {
    char pad_00[0xE];
    unsigned short type;                /* 0x0E */
} CollSurfaceInfo;

typedef struct SurfaceTypeDef {
    unsigned int signature;             /* 0x00 */
    char pad_04[0xC];
} SurfaceTypeDef;

extern SurfaceTypeDef *G_collisionSurfaceTypeDefs;
/* The surface kind of each sound bank. */
extern unsigned int D_L01_002AECD0[12];

extern int Footstep_GetType__FPC13GDE_AnimEvent(const GDE_AnimEvent *event);
extern int Footstep_GetSound__FPC14FootstepSounds17FootstepEventType21FootstepSoundBankTypeP18SOUND_ASSET_HANDLE(
    const FootstepSounds *sounds, int event, int bank, SOUND_ASSET_HANDLE *out);
extern int SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(const SOUND_ASSET_HANDLE *handle);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int loop, float distance, unsigned char priority, int flags);

/* The sound is handed on by value: the compiler makes a copy of its two words. */
static __inline__ int IsSoundValid(const SOUND_ASSET_HANDLE *handle)
{
    SOUND_ASSET_HANDLE copy = *handle;

    return SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(&copy);
}

static __inline__ void ClearSound(SOUND_ASSET_HANDLE *handle)
{
    handle->word_00 = 0;
    handle->word_04 = 0xFFFFFFFF;
}

/* The sound bank of a surface: its place in the table of surface kinds, 0 if there is no
 * surface or the kind is not in the table. */
static __inline__ int GetBank(const CollSurfaceInfo *surface)
{
    int bank = 0;

    if (surface != 0) {
        unsigned int signature = G_collisionSurfaceTypeDefs[surface->type].signature;
        int i;

        for (i = 0; i < 12; i++) {
            if (D_L01_002AECD0[i] == signature) {
                bank = i;
                break;
            }
        }
    }
    return bank;
}

int Footstep_Update__FP4MobyPC13GDE_AnimEventPC14FootstepSoundsPC15CollSurfaceInfo(
    Moby *moby, const GDE_AnimEvent *animEvent, const FootstepSounds *sounds, const CollSurfaceInfo *surface)
{
    int event = Footstep_GetType__FPC13GDE_AnimEvent(animEvent);
    SOUND_ASSET_HANDLE sound;
    int bank;

    if (event == 9)
        return event;
    bank = GetBank(surface);
    ClearSound(&sound);
    if (Footstep_GetSound__FPC14FootstepSounds17FootstepEventType21FootstepSoundBankTypeP18SOUND_ASSET_HANDLE(
            sounds, event, bank, &sound)) {
        if (IsSoundValid(&sound))
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &sound, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    return event;
}
