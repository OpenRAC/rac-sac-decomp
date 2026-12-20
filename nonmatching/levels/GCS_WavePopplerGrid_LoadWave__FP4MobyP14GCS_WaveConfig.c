/* GCS_WavePopplerGrid_LoadWave__FP4MobyP14GCS_WaveConfig -- 664 bytes. LEVEL24.REL 0x101990 (2 placements).
 *
 * Not a match on an accepted profile. Closest: divpad:-O2 -G0.
 * First difference: body byte 0x40; 128 of 166 words differ. The compiled
 * body is 680 bytes.
 * With the gnu-ee-trial-divpad-blockmove compiler of OpenRAC/rac5-sm-decomp
 * (tools/compiler/build_gnu_ee.sh gnu-ee-trial-divpad-blockmove) and the
 * gnu-ee-20261015 preprocessor and assembler, a route this project has not
 * qualified, it links exactly at all 2 placements. The other 7
 * GCS_Wave*Grid_LoadWave functions behave the same way.
 *
 * Copies the wave template into the config, allocates one block and
 * deep-copies the template's three sub-blocks into it, seeds the wave with
 * rand and refreshes it.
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

typedef struct SubBlk {
    int w[0x57];
} SubBlk;

typedef struct AllocBlk {
    Sub08 s00;
    unsigned char gap08[8];
    Sub0C s10;
    Sub1C s1C;
    SubBlk s38;
} AllocBlk;

typedef struct WaveObj {
    int x00;
    Sub08 *p04;
    unsigned char pad08[0x20];
    Sub0C *p28;
    SubBlk *p2C;
    unsigned char pad30[0x68];
    int rand98;
} WaveObj;

extern WaveObj D_L24_00259870;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern int rand(void);
extern void GCS_WavePopplerGrid_RefreshWave__FP4MobyP14GCS_WaveConfig(void *a0, WaveObj *a1);

void GCS_WavePopplerGrid_LoadWave__FP4MobyP14GCS_WaveConfig(void *a0, void *state)
{
    WaveObj *dst = state;
    WaveObj *src;
    AllocBlk *blk;
    Sub0C *p28;
    Sub08 *p04;
    SubBlk *p2C;
    Sub1C *p14;

    blk = (AllocBlk *)_Alloc__6ApeMemUi10ApeMemPooli(sizeof(AllocBlk), 0, 16);
    src = &D_L24_00259870;
    *dst = *src;
    p28 = src->p28;
    p04 = src->p04;
    p2C = src->p2C;
    p14 = p28->p00;
    blk->s00 = *p04;
    dst->p04 = &blk->s00;
    blk->s10 = *p28;
    blk->s1C = *p14;
    blk->s38 = *p2C;
    blk->s10.p00 = &blk->s1C;
    dst->p28 = &blk->s10;
    dst->p2C = &blk->s38;
    dst->rand98 = rand();
    GCS_WavePopplerGrid_RefreshWave__FP4MobyP14GCS_WaveConfig(a0, dst);
}
