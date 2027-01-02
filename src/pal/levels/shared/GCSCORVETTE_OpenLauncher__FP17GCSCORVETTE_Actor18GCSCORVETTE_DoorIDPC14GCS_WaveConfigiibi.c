/* GCSCORVETTE_OpenLauncher__FP17GCSCORVETTE_Actor18GCSCORVETTE_DoorIDPC14GCS_WaveConfigiibi -- 156 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1052F8.c (commit 3470a58cb).
 */

typedef struct Config Config;
typedef struct { int w; int h; } Dims;
struct Config { int pad0; Dims *dims; };
typedef struct Sample { Config *config; float value; int first; int second; } Sample;
typedef struct { Sample sample; int tag; } Entry;
typedef struct { int pad0; float t; } Timer;
typedef struct Owner {
    char pad_000[0x3F8];
    Timer timers[2];
    Entry entries[2];
} Owner;

extern void GCSCORVETTE_LauncherStart__FP20GCSCORVETTE_LauncherPC14GCS_WaveConfigii(Sample *sample, Config *config, int first, int second);

void GCSCORVETTE_OpenLauncher__FP17GCSCORVETTE_Actor18GCSCORVETTE_DoorIDPC14GCS_WaveConfigiibi(Owner *s, int slot, Config *b, int c, int d, int e, int f)
{
    int m;
    int r;

    s->timers[slot].t = -1.0f / 25.0f;
    s->entries[slot].sample.config = b;
    s->entries[slot].tag = f;
    m = b->dims->w * b->dims->h;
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
    GCSCORVETTE_LauncherStart__FP20GCSCORVETTE_LauncherPC14GCS_WaveConfigii(&s->entries[slot].sample, b, c, r);
}
