/* TieTypeSound_Init__FP4Moby -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the voices of a sound that plays on ties of one type, looks its
 * asset up and derives the squared hearing distance from the asset. Fails if
 * the tie or the sound is missing.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned char c[8];
} SOUND_ASSET_HANDLE;

typedef struct TieLink {
    void *tie;
} TieLink;

typedef struct TieTypeSoundParams {
    TieLink link;            /* 0x00 */
    unsigned int bank;       /* 0x04 */
    unsigned int sound;      /* 0x08 */
    float maxDistanceSquared; /* 0x0C */
} TieTypeSoundParams;

typedef struct TieTypeSoundVoice {
    int handle; /* 0x00 */
    void *tie;  /* 0x04 */
} TieTypeSoundVoice;

typedef struct TieTypeSoundState {
    TieTypeSoundVoice voices[8]; /* 0x00 */
    unsigned int voiceCount;     /* 0x40 */
    SOUND_ASSET_HANDLE asset;    /* 0x44 */
} TieTypeSoundState;

typedef struct Moby {
    char pad_00[0x54];
    TieTypeSoundParams *params; /* 0x54 */
    TieTypeSoundState *state;   /* 0x58 */
} Moby;

typedef struct SoundHandleValue {
    int value;
} SoundHandleValue;

extern SoundHandleValue G_invalidSoundHandle;
extern unsigned int MOBY_InitTieLink__FP7TieLink(TieLink *link);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);
extern int SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(SOUND_ASSET_HANDLE *asset);
extern float SOUND_GetMaximumDistance__FG18SOUND_ASSET_HANDLE(SOUND_ASSET_HANDLE *asset);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

static __inline__ unsigned char IsSoundMissing(const SOUND_ASSET_HANDLE *sound)
{
    SOUND_ASSET_HANDLE asset = *sound;

    return SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(&asset) ^ 1;
}

static __inline__ float GetSoundDistance(const SOUND_ASSET_HANDLE *sound)
{
    SOUND_ASSET_HANDLE asset = *sound;

    return SOUND_GetMaximumDistance__FG18SOUND_ASSET_HANDLE(&asset);
}

static __inline__ void ClearVoice(TieTypeSoundVoice *voice)
{
    voice->handle = G_invalidSoundHandle.value;
    voice->tie = 0;
}

int TieTypeSound_Init__FP4Moby(Moby *self)
{
    TieTypeSoundParams *params = self->params;
    TieTypeSoundState *state = self->state;
    unsigned int i;

    if (!MOBY_InitTieLink__FP7TieLink(&params->link)) {
        return 0;
    }
    state->voiceCount = 0;
    for (i = 0; i < 8; i++) {
        ClearVoice(&state->voices[i]);
    }
    LoadSound(&state->asset, params->bank, params->sound);
    if (IsSoundMissing(&state->asset)) {
        return 0;
    }
    params->maxDistanceSquared = (GetSoundDistance(&state->asset) * 0.9f) * (GetSoundDistance(&state->asset) * 0.9f);
    return 1;
}
