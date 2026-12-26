/* GCS_WaveSortMobys__FP17GCS_WaveMobyEntry18GCS_WaveMobyTypeID -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters every object of one wave type in the table of wave objects: in the slot of its own
 * number when it has one, otherwise in the slot named by its group. A slot that already holds
 * an object keeps it, and only the first slot with the name of the group is looked at.
 */

typedef struct Moby {
    char pad_00[0x5C];
    int group;                              /* 0x5C */
    char pad_60[0x20];
} Moby;

typedef struct MobyType {
    char pad_00[0x0C];
    Moby *mobys;                            /* 0x0C */
    char pad_10[0x2C];
    int mobyCount;                          /* 0x3C */
} MobyType;

typedef struct GCS_WaveMobyEntry {
    int id;                                 /* 0x00 */
    int type;                               /* 0x04 */
    Moby *moby;                             /* 0x08 */
} GCS_WaveMobyEntry;

typedef struct GCS_WaveConfig {
    char pad_00[0x9C];
} GCS_WaveConfig;

typedef struct GcsWaveType {
    unsigned int key;                       /* 0x00 */
    void (*load)(Moby *moby, GCS_WaveConfig *wave);  /* 0x04 */
    int (*getIndex)(Moby *moby);            /* 0x08 */
} GcsWaveType;

#define WAVE_MOBY_COUNT 0x400

extern GcsWaveType D_L24_0025AA78[9];

extern MobyType *MOBY_GetType__FUi(unsigned int id);

/* Enters an object in the first slot with the given name, when that slot is free. */
static __inline__ void EnterById(GCS_WaveMobyEntry *entries, GCS_WaveMobyEntry *end, Moby *moby, int typeId, int id)
{
    GCS_WaveMobyEntry *entry;

    for (entry = entries; entry != end; entry++) {
        if (entry->id == id) {
            if (!entry->moby) {
                entry->moby = moby;
                entry->type = typeId;
            }
            break;
        }
    }
}

void GCS_WaveSortMobys__FP17GCS_WaveMobyEntry18GCS_WaveMobyTypeID(GCS_WaveMobyEntry *entries, int typeId)
{
    MobyType *type = MOBY_GetType__FUi(D_L24_0025AA78[typeId].key);
    GCS_WaveMobyEntry *entriesEnd;
    Moby *moby;
    Moby *end;

    if (!type)
        return;
    moby = type->mobys;
    end = moby + type->mobyCount;
    entriesEnd = entries + WAVE_MOBY_COUNT;
    for (; moby != end; moby++) {
        const GcsWaveType *waveType = &D_L24_0025AA78[typeId];
        int index = waveType->getIndex(moby);

        if (index > 1) {
            GCS_WaveMobyEntry *entry = &entries[index];

            if (!entry->moby) {
                entry->id = moby->group;
                entry->moby = moby;
                entry->type = typeId;
            }
        } else {
            EnterById(entries, entriesEnd, moby, typeId, moby->group);
        }
    }
}
