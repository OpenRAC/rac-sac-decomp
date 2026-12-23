/* GCSSOUND_PlayInternal__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_Handle -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays a sound source with the settings of its configuration.
 */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    char pad_00[8];
    unsigned int sound;     /* 0x08 */
    int source;             /* 0x0C, index of the source configuration */
} GCSSOUND_Handle;

typedef struct {
    unsigned int soundId;   /* 0x00 */
    float field_04;         /* 0x04 */
    float field_08;         /* 0x08 */
    float field_0C;         /* 0x0C */
    float field_10;         /* 0x10 */
    char pad_14[8];
    float fadeIn;           /* 0x1C, largest volume rise per update */
    float fadeOut;          /* 0x20, largest volume fall per update */
    char pad_24[4];
    float loopVolume;       /* 0x28 */
} GCSSOUND_SourceConfig;    /* 0x2C */

extern GCSSOUND_SourceConfig g_gcssound_sourceConfig[];

extern void GCSSOUND_PlayInternal__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_Handleffff(int source, const VEC3 *pos, GCSSOUND_Handle *handle, float a, float b, float volume, float d);

void GCSSOUND_PlayInternal__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_Handle(int source, const VEC3 *pos, GCSSOUND_Handle *handle)
{
    const GCSSOUND_SourceConfig *config = &g_gcssound_sourceConfig[source];

    GCSSOUND_PlayInternal__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_Handleffff(source, pos, handle,
        config->field_0C, config->field_10, config->field_04, config->field_08);
}
