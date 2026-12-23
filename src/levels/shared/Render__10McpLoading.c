/* Render__10McpLoading -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws one frame of the loading screen: flushes the cache, swaps the draw
 * buffers and renders the 3D scene.
 */

typedef struct sceGsDBuff {
    char data[0x230];
} sceGsDBuff;

typedef struct McpLoading {
    int active;                     /* 0x000 */
    unsigned char field;            /* 0x004 */
    char pad_005[0xB];
    sceGsDBuff buffers;             /* 0x010 */
} McpLoading;

extern unsigned char _10McpLoading$s_InInterupt;
extern int FlushCache(int mode);
extern int iFlushCache(int mode);
extern int sceGsSwapDBuff(sceGsDBuff *buffers, int field);
extern int sceGsSyncPath(int mode, int timeout);
extern void Render3D__10McpLoading(McpLoading *self);

void Render__10McpLoading(McpLoading *self)
{
    if (self->active) {
        if (_10McpLoading$s_InInterupt)
            iFlushCache(0);
        else
            FlushCache(0);
        self->field ^= 1;
        sceGsSwapDBuff(&self->buffers, self->field);
        sceGsSyncPath(0, 0);
        Render3D__10McpLoading(self);
    }
}
