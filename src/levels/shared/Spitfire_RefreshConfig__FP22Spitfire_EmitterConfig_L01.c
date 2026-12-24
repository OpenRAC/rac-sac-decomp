/* Spitfire_RefreshConfig__FP22Spitfire_EmitterConfig -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the three sounds of an emitter configuration from their ids.
 */

typedef struct SoundHandle {
    unsigned char c[8];
} SoundHandle;

/* Settings shared by the shots of one emitter. */
typedef struct Spitfire_EmitterConfig {
    char pad_00[0x38];
    unsigned int soundBank;         /* 0x38 */
    unsigned int launchSoundId;     /* 0x3C */
    unsigned int loopSoundId;       /* 0x40 */
    unsigned int blastSoundId;      /* 0x44 */
    int blastEffect;                /* 0x48 */
    SoundHandle loopSound;          /* 0x4C */
    SoundHandle launchSound;        /* 0x54 */
    SoundHandle blastSound;         /* 0x5C */
} Spitfire_EmitterConfig;

extern void LOADER_FindSound__FUiUi(SoundHandle *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SoundHandle *out, unsigned int bank, unsigned int id)
{
    SoundHandle found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void Spitfire_RefreshConfig__FP22Spitfire_EmitterConfig(Spitfire_EmitterConfig *config)
{
    LoadSound(&config->loopSound, config->soundBank, config->loopSoundId);
    LoadSound(&config->blastSound, config->soundBank, config->blastSoundId);
    LoadSound(&config->launchSound, config->soundBank, config->launchSoundId);
}
