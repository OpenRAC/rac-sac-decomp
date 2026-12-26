/* AddToRenderQueue__16ApeEmitterDefMgrP16AglIPtlContainerRC4AMtxP8AglLightUif -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds one particle container, with its matrix, light, color and depth, to the queue of
 * emitters to draw.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];                            /* 0x00 */
} AMtx;

struct AglIPtlContainer;
struct AglLight;

typedef struct EmitterEntry {
    AMtx mtx;                               /* 0x00 */
    struct AglIPtlContainer *container;     /* 0x40 */
    float depth;                            /* 0x44 */
    struct AglLight *light;                 /* 0x48 */
    unsigned int color;                     /* 0x4C */
} EmitterEntry;

/* The number of queued entries, the list that is sorted and the entries themselves. */
extern unsigned int D_FE_00251C20;
extern EmitterEntry *D_FE_00251820[];
extern EmitterEntry D_FE_0024C6A0[];

static __inline__ void CopyRows(u128 *dst, const u128 *src)
{
    u128 row0 = src[0];
    u128 row1 = src[1];
    u128 row2 = src[2];
    u128 row3 = src[3];

    dst[0] = row0;
    dst[1] = row1;
    dst[2] = row2;
    dst[3] = row3;
}

void AddToRenderQueue__16ApeEmitterDefMgrP16AglIPtlContainerRC4AMtxP8AglLightUif(
    struct AglIPtlContainer *container, const AMtx *mtx, struct AglLight *light, unsigned int color, float depth)
{
    EmitterEntry *entry = D_FE_00251820[D_FE_00251C20] = &D_FE_0024C6A0[D_FE_00251C20];

    D_FE_00251C20++;
    CopyRows(entry->mtx.row, mtx->row);
    entry->container = container;
    entry->depth = depth;
    entry->light = light;
    entry->color = color;
}
