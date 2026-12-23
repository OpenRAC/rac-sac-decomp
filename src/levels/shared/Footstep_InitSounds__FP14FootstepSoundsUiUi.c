/* Footstep_InitSounds__FP14FootstepSoundsUiUi -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the six footstep sounds of each of the twelve surface banks; the
 * sound names are built from a prefix, the surface name and the event name.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct FootstepSounds {
    SOUND_ASSET_HANDLE sounds[12][6];
} FootstepSounds;


extern const char *D_L01_0026D04C;
extern const char *D_L01_0026D050[6];
extern const char *D_L01_0026D068[12];

extern unsigned int SIG_ConcatCI__FUiPCc(unsigned int signature, const char *text);
extern void FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void Footstep_InitSounds__FP14FootstepSoundsUiUi(FootstepSounds *self, unsigned int bank, unsigned int signature)
{
    unsigned int prefix;
    unsigned int surface;
    int i;
    int j;

    prefix = SIG_ConcatCI__FUiPCc(signature, D_L01_0026D04C);
    for (i = 0; i < 12; i++) {
        surface = SIG_ConcatCI__FUiPCc(prefix, D_L01_0026D068[i]);
        for (j = 0; j < 6; j++)
            LoadSound(&self->sounds[i][j], bank, SIG_ConcatCI__FUiPCc(surface, D_L01_0026D050[j]));
    }
}
