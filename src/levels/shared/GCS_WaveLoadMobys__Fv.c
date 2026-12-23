/* GCS_WaveLoadMobys__Fv -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the table of wave objects: names every slot, sorts the objects of each
 * wave type into the slots and loads the wave settings from the objects found.
 */

struct Moby;

typedef struct GCS_WaveMobyEntry {
    int id;                         /* 0x00 */
    int type;                       /* 0x04 */
    struct Moby *moby;              /* 0x08 */
} GCS_WaveMobyEntry;

typedef struct GCS_WaveConfig {
    char pad_00[0x9C];
} GCS_WaveConfig;

typedef struct GcsWaveType {
    unsigned int key;               /* 0x00 */
    void (*load)(struct Moby *moby, GCS_WaveConfig *wave);  /* 0x04 */
    int (*getIndex)(struct Moby *moby);     /* 0x08 */
} GcsWaveType;

typedef struct GCS_Globals {
    char pad_00[0x41038];
    GCS_WaveMobyEntry waveMobys[0x400];     /* 0x41038 */
} GCS_Globals;

extern GCS_Globals g_gcs;
extern GCS_WaveConfig D_L24_00378EB0[];
extern GcsWaveType D_L24_0025AA78[9];
extern const char D_L24_002593A8[];

extern int SIG_ConcatFormatCI__FUiPCce(unsigned int hash, const char *fmt, ...);
extern void GCS_WaveSortMobys__FP17GCS_WaveMobyEntry18GCS_WaveMobyTypeID(GCS_WaveMobyEntry *entries, int typeId);

void GCS_WaveLoadMobys__Fv(void)
{
    int slot;
    int i;

    for (slot = 0; slot < 0x400; slot++) {
        g_gcs.waveMobys[slot].id = SIG_ConcatFormatCI__FUiPCce(0xE217458D, D_L24_002593A8, slot);
        g_gcs.waveMobys[slot].type = -1;
        g_gcs.waveMobys[slot].moby = 0;
    }
    for (i = 0; i < 9; i++) {
        GCS_WaveSortMobys__FP17GCS_WaveMobyEntry18GCS_WaveMobyTypeID(g_gcs.waveMobys, i);
    }
    for (i = 0; i < 0x400; i++) {
        GCS_WaveMobyEntry *entry = &g_gcs.waveMobys[i];

        if (entry->type != -1) {
            GCS_WaveConfig *config = &D_L24_00378EB0[i];
            GcsWaveType *waveType = &D_L24_0025AA78[entry->type];

            waveType->load(entry->moby, config);
        }
    }
}
