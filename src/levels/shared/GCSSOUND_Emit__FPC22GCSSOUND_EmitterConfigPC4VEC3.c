/* GCSSOUND_Emit__FPC22GCSSOUND_EmitterConfigPC4VEC3 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a 24-byte emitter record (config pointer, copy of the position,
 * zero word, float from the config) to the global emitter table unless the
 * table is full.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_12B788.c.
 */
typedef struct {
    float x;
    float y;
    float z;
} VEC3;

struct GCSSOUND_EmitterConfig {
    float f00;               /* 0x00 */
};

struct Rec24 {
    struct GCSSOUND_EmitterConfig *cfg;   /* 0x00 */
    VEC3 pos;                             /* 0x04 */
    int w10;                              /* 0x10 */
    float f14;                            /* 0x14 */
};

struct Table {
    unsigned char pad0[0x548];
    struct Rec24 recs[64];
    int count;
};

extern struct Table g_gcssound;

void GCSSOUND_Emit__FPC22GCSSOUND_EmitterConfigPC4VEC3(struct GCSSOUND_EmitterConfig *cfg, const VEC3 *pos)
{
    struct Rec24 *r;

    if (g_gcssound.count == 64) {
        return;
    }
    r = &g_gcssound.recs[g_gcssound.count];
    r->cfg = cfg;
    r->pos = *pos;
    r->w10 = 0;
    r->f14 = cfg->f00;
    g_gcssound.count++;
}
