/* GCS_WaveMegaRockGrid_LoadWave__FP4MobyP14GCS_WaveConfig -- 656 bytes. LEVEL24.REL 0x100858 (2 placements).
 *
 * Not a match on an accepted profile. Closest: divpad:-O2 -G0.
 * First difference: body byte 0x30; 133 of 164 words differ. The compiled
 * body is 672 bytes.
 * With the gnu-ee-trial-divpad-blockmove compiler of OpenRAC/rac5-sm-decomp
 * (tools/compiler/build_gnu_ee.sh gnu-ee-trial-divpad-blockmove) and the
 * gnu-ee-20261015 preprocessor and assembler, a route this project has not
 * qualified, it links exactly at all 2 placements. The other 7
 * GCS_Wave*Grid_LoadWave functions behave the same way.
 *
 * Copies a template wave config, allocates and deep-copies its sub-blocks,
 * seeds the random value, and refreshes the wave.
 *
 * Adapted from rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/MOBYS/GCS_WaveCorvetteGrid/GCS_WaveCorvetteGrid/LEVEL_15_138B80.c.
 *
 * Reopen when that route is qualified for these bodies (a measured cause
 * and a regression control over the proved bodies), or with a source form
 * that links exactly on an accepted profile.
 */
typedef struct Sub08 {
    int w[2];
} Sub08;

typedef struct Sub1C {
    int w[7];
} Sub1C;

typedef struct Sub0C {
    Sub1C *p00;
    int w04;
    int w08;
} Sub0C;

typedef struct Sub1D4 {
    int w[0x75];
} Sub1D4;

typedef struct Alloc204 {
    Sub08 s00;
    Sub0C s08;
    Sub1C s14;
    Sub1D4 s30;
} Alloc204;

typedef struct GCS_WaveConfig {
    int x00;
    Sub08 *p04;
    unsigned char pad08[0x20];
    Sub0C *p28;
    Sub1D4 *p2C;
    unsigned char pad30[0x68];
    int rand98;
} GCS_WaveConfig;

extern GCS_WaveConfig D_L24_002599A8;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(int size, int pool, int align);
extern int rand(void);
extern void GCS_WaveMegaRockGrid_RefreshWave__FP4MobyP14GCS_WaveConfig(void *moby, GCS_WaveConfig *cfg);

void GCS_WaveMegaRockGrid_LoadWave__FP4MobyP14GCS_WaveConfig(void *moby, GCS_WaveConfig *state)
{
    GCS_WaveConfig *dst = state;
    GCS_WaveConfig *src = &D_L24_002599A8;
    Alloc204 *blk;
    Sub0C *p28;
    Sub08 *p04;
    Sub1D4 *p2C;
    Sub1C *p14;

    *dst = *src;
    blk = (Alloc204 *)_Alloc__6ApeMemUi10ApeMemPooli(sizeof(Alloc204), 0, 16);
    p28 = src->p28;
    p04 = src->p04;
    p2C = src->p2C;
    p14 = p28->p00;
    blk->s00 = *p04;
    dst->p04 = &blk->s00;
    blk->s08 = *p28;
    blk->s14 = *p14;
    blk->s30 = *p2C;
    blk->s08.p00 = &blk->s14;
    dst->p28 = &blk->s08;
    dst->p2C = &blk->s30;
    dst->rand98 = rand();
    GCS_WaveMegaRockGrid_RefreshWave__FP4MobyP14GCS_WaveConfig(moby, dst);
}
