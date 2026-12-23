/* GCSSOUND_PlayInternal__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_Handleffff -- 512 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a sound source at a position, or without one, unless it is out of
 * range or limited. Fills the caller's handle for looping and unlimited sounds.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    float row[4][4];
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct GCSSOUND_Handle {
    char pad_00[8];
    unsigned int sound;                     /* 0x08 */
    int source;                             /* 0x0C */
} GCSSOUND_Handle;

typedef struct GCSSOUND_Source {
    SOUND_ASSET_HANDLE asset;               /* 0x00 */
    int count;                              /* 0x08 */
    float maxDistanceSq;                    /* 0x0C */
    int blocked;                            /* 0x10 */
} GCSSOUND_Source;

typedef struct GCSSOUND_SourceConfig {
    char pad_00[0x14];
    unsigned char field_14;                 /* 0x14 */
    char pad_15[0xF];
    int maxCount;                           /* 0x24 */
    char pad_28[4];
} GCSSOUND_SourceConfig;

extern GCSSOUND_Source g_gcssound[];
extern const GCSSOUND_SourceConfig g_gcssound_sourceConfig[];
extern MATRIX4 g_update_listener_overrideMat;
extern unsigned int G_invalidSoundHandle;

extern int SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(SOUND_ASSET_HANDLE *asset);
extern int SOUND_IsLooping__FG18SOUND_ASSET_HANDLE(SOUND_ASSET_HANDLE *asset);
extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *asset, const VEC3 *pos, float volume, float pitch, int b,
    float c, float d, float e);
extern void SOUND_SetUserPitchVolumePan__FUifff(unsigned int sound, float pitch, float volume,
                                                float pan);

static __inline__ unsigned char IsInvalid(const SOUND_ASSET_HANDLE *sound)
{
    SOUND_ASSET_HANDLE asset = *sound;

    return SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(&asset) ^ 1;
}

static __inline__ int IsLooping(const SOUND_ASSET_HANDLE *sound)
{
    SOUND_ASSET_HANDLE asset = *sound;

    return SOUND_IsLooping__FG18SOUND_ASSET_HANDLE(&asset);
}

static __inline__ const VEC3 *GetPosition(const MATRIX4 *m)
{
    return (const VEC3 *)m->row[3];
}

static __inline__ float DistanceSq(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

unsigned int GCSSOUND_PlayInternal__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_Handleffff(
    int id, const VEC3 *pos, GCSSOUND_Handle *handle, float a, float b, float volume, float d)
{
    GCSSOUND_Source *source = &g_gcssound[id];
    const GCSSOUND_SourceConfig *config = &g_gcssound_sourceConfig[id];
    unsigned int sound;

    if (IsInvalid(&source->asset)) {
        return G_invalidSoundHandle;
    }
    if (pos != 0
        && DistanceSq(GetPosition(&g_update_listener_overrideMat), pos) > source->maxDistanceSq) {
        return G_invalidSoundHandle;
    }
    if (!IsLooping(&source->asset)) {
        if (source->blocked) {
            return G_invalidSoundHandle;
        }
        if (config->maxCount != -1) {
            unsigned int limited;

            if (source->count != config->maxCount) {
                source->count++;
            }
            limited = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &source->asset, pos, volume, 1.0f, config->field_14, 1.0f, 1.0f, 1.0f);
            if (limited == G_invalidSoundHandle) {
                return limited;
            }
            if (pos == 0) {
                SOUND_SetUserPitchVolumePan__FUifff(limited, 1.0f, 1.0f, 0.0f);
            }
            return limited;
        }
    }
    sound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &source->asset, pos, volume, 1.0f, config->field_14, 1.0f, 1.0f, 1.0f);
    if (handle != 0) {
        handle->source = id;
        handle->sound = sound;
    }
    if (pos == 0) {
        SOUND_SetUserPitchVolumePan__FUifff(sound, 1.0f, 1.0f, 0.0f);
    }
    return sound;
}
