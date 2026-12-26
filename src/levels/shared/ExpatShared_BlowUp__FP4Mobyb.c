/* ExpatShared_BlowUp__FP4Mobyb -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows an expat up: sets off the explosion where it stands, plays its sound, scatters
 * its parts and, when asked to, lets the enemies around hear it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct AudioEventConfig {
    float unk_00;                   /* 0x00 */
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    unsigned int unk_10;            /* 0x10 */
    unsigned char unk_14;           /* 0x14 */
} AudioEventConfig;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

extern const SOUND_ASSET_HANDLE D_L10_003B4DC8;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern const AudioEventConfig *ExpatShared_GetExplodeAudioEventConfig__Fv(void);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos,
    unsigned int kind, int flag);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int follow, float distance, unsigned char priority, int flag);
extern void ExpatBits_Create__FP4Moby(Moby *moby);

static __inline__ void CreateAudioEvent(const AudioEventConfig *config, const VEC3 *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(config->unk_00, config->unk_04, config->unk_08, config->unk_0C, pos,
        config->unk_10, config->unk_14);
}

void ExpatShared_BlowUp__FP4Mobyb(Moby *self, int audible)
{
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x15, &self->pos);
    if (audible)
        CreateAudioEvent(ExpatShared_GetExplodeAudioEventConfig__Fv(), &self->pos);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L10_003B4DC8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    ExpatBits_Create__FP4Moby(self);
}
