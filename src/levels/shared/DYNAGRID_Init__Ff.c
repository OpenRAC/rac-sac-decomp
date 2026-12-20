/* DYNAGRID_Init__Ff -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the two dynamic world grids (a coarse one with the given cell width
 * and a fine one) over the level bounds when those bounds are valid, allocates
 * their cell and entry tables, and allocates the shared results array.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/CORE/DynaGrid/LEVEL_01_0130F0.c.
 */
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { float x, y, z, w; } Vec4;
typedef struct { float first, second; } FloatPair;
typedef struct { FloatPair entry[2]; } PairSet;
typedef struct {
    int count0;
    int count1;
    char remaining[0x60];
} Record;
typedef struct {
    char pad0[0x20];
    int count0;
    char pad1[0x0C];
    int count1;
    char pad2[0x14];
    int count2;
} Summary;

typedef struct { u8 initialized, valid; } State;

extern float g_dg_coarseGridWidth;
extern State D_L01_0031A7A8;
extern Record G_dynaGrid[2];
extern Summary *G_UberBOG;
extern int D_L01_002D7D8C;
extern void *g_dynaGridResults;

extern void func_L01_0188C8(Vec4 *, Vec4 *);
extern void *memset(void *, int, int);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int alignment);
extern void WORLDGRID_Create__FP9WorldGridPC4VEC3T1PC4VEC2f(Record *, Vec4 *, Vec4 *, FloatPair *, float);
extern int func_L01_018A98(void *, Record *, int);
extern void WORLDGRID_Partition__FP9WorldGridP13WorldGridCelliP21WorldGridBoundedEntryi(Record *, void *, int, void *, int);

void DYNAGRID_Init__Ff(float value)
{
    Vec4 low, high, extent;
    PairSet parameters, temporary;
    Record *record;
    FloatPair *pair;
    void *allocation, *additional;
    int count, extra;
    u32 index;

    g_dg_coarseGridWidth = value;
    if (D_L01_0031A7A8.initialized == 0) {
        func_L01_0188C8(&low, &high);
        extent.x = high.x - low.x;
        extent.y = high.y - low.y;
        extent.z = high.z - low.z;
        D_L01_0031A7A8.valid = 0.0f < extent.x && 0.0f < extent.y && 0.0f < extent.z;
        if (D_L01_0031A7A8.valid) {
            memset(&temporary.entry[0], 0, sizeof temporary.entry[0]);
            temporary.entry[0].first = 8.0f;
            temporary.entry[0].second = 8.0f;
            memset(&temporary.entry[1], 0, sizeof temporary.entry[1]);
            temporary.entry[1].first = value;
            temporary.entry[1].second = value;
            parameters = temporary;
            record = G_dynaGrid;
            pair = parameters.entry;
            for (index = 0; index < 2; ++index) {
                WORLDGRID_Create__FP9WorldGridPC4VEC3T1PC4VEC2f(record, &low, &high, pair, pair->first * 4.0f);
                count = record->count0 * record->count1 + 1;
                allocation = memset(_Alloc__6ApeMemUi10ApeMemPooli(count * 8, 0, 16), 0, count * 8);
                extra = func_L01_018A98(allocation, record, count);
                if (extra == 0)
                    additional = 0;
                else
                    additional = memset(_Alloc__6ApeMemUi10ApeMemPooli(extra * 16, 0, 16), 0, extra * 16);
                WORLDGRID_Partition__FP9WorldGridP13WorldGridCelliP21WorldGridBoundedEntryi(record, allocation, count, additional, extra);
                pair++;
                record++;
            }
            D_L01_002D7D8C = G_UberBOG->count2 + G_UberBOG->count1 + G_UberBOG->count0;
            g_dynaGridResults = memset(_Alloc__6ApeMemUi10ApeMemPooli((D_L01_002D7D8C + 1) * 4, 0, 16), 0, D_L01_002D7D8C * 4 + 4);
        }
    }
}
