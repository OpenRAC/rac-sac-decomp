/* FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills one start record and then count further records of 16 bytes with
 * random values.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_104CA8.c.
 */

typedef struct Range {
    int pad_00;
    float low;
    float high;
} Range;

typedef struct Band {
    Range ranges[2];
    char pad_18[0x28];
} Band;

typedef struct Pair {
    float x;
    float y;
} Pair;

typedef struct Track {
    Pair pairs[2];
} Track;

typedef struct Limits {
    float angle_min;
    float angle_max;
    float radius_min;
    float radius_max;
} Limits;

typedef struct Settings {
    char pad_00[8];
    Limits limits;
    Band bands[1];
} Settings;

extern void MU_OscillatorResetRandom__FP19MU_OscillatorVectorT0ffff(float *position, float *rotation, float angle_min, float angle_max, float radius_min, float radius_max);
extern void MU_OscillatorResetRandom__FP19MU_OscillatorVectorff(float low, float high, float *out);

static inline void Fill(Track *track, const Band *band)
{
    unsigned int j;

    for (j = 0; j < 2; j++) {
        MU_OscillatorResetRandom__FP19MU_OscillatorVectorff(band->ranges[j].low, band->ranges[j].high, &track->pairs[j].x);
    }
}
void FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(Track *track, const Settings *settings, int count)
{
    const Limits *limits = &settings->limits;
    Track *out;
    Track *end;
    const Band *band;

    MU_OscillatorResetRandom__FP19MU_OscillatorVectorT0ffff(&track->pairs[0].x, &track->pairs[1].x, limits->angle_min, limits->angle_max, limits->radius_min, limits->radius_max);
    out = track + 1;
    end = out + count;
    band = settings->bands;
    do {
        Fill(out, band);
        out++;
        band++;
    } while (out != end);
}
