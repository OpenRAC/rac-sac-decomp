/* GCSMEGAROCK_OpenLauncher__FP17GCSMEGAROCK_Actor18GCSMEGAROCK_DoorIDPC14GCS_WaveConfigiibi -- 188 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Opens one of the two launcher slots: resets its timer, records the wave
 * config and tag, initialises the launcher over a clamped span, and plays
 * the launch sound at the actor position.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1052F8.c.
 */

typedef struct Dims {
    int w;                      /* 0x00 */
    int h;                      /* 0x04 */
} Dims;

typedef struct Config {
    int pad0;                   /* 0x00 */
    Dims *dims;                 /* 0x04 */
} Config;

typedef struct Sample {
    Config *config;             /* 0x00 */
    char pad04[0xC];            /* 0x04 */
} Sample;

typedef struct Entry {
    Sample sample;              /* 0x00 */
    int tag;                    /* 0x10 */
} Entry;

struct GCSMEGAROCK_Actor {
    char pad_000[0x22C];        /* 0x000 */
    float pos[3];               /* 0x22C */
    char pad_238[0x590 - 0x238];
    Entry entries[2];           /* 0x590 */
};

extern void GCSMEGAROCK_LauncherStart__FP20GCSMEGAROCK_LauncherPC14GCS_WaveConfigii(Sample *sample, Config *config, int first, int second);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int id, float *pos, void *handle, int b, int t);

void GCSMEGAROCK_OpenLauncher__FP17GCSMEGAROCK_Actor18GCSMEGAROCK_DoorIDPC14GCS_WaveConfigiibi(struct GCSMEGAROCK_Actor *self, int door, Config *cfg, int c, int d, int e, int f)
{
    int m;
    int r;

    *(float *)((char *)self + (door << 3) + 0x58C) = -1.0f / 50.0f;
    self->entries[door].sample.config = cfg;
    self->entries[door].tag = f;
    m = cfg->dims->w * cfg->dims->h;
    if (d > 0) {
        r = c + (d >= m ? m : d);
    } else {
        r = c + m;
    }
    if (e == 0) {
        if (r >= m) {
            r = m;
        }
    }
    GCSMEGAROCK_LauncherStart__FP20GCSMEGAROCK_LauncherPC14GCS_WaveConfigii(&self->entries[door].sample, cfg, c, r);
    GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(0x12, self->pos, 0, 0, 0);
}
