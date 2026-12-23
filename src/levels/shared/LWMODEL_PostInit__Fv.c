/* LWMODEL_PostInit__Fv -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates the two halves of the model buffer and starts writing into the
 * current one.
 */

typedef struct LWMODEL_Globals {
    char *buffers[2];                       /* 0x00 */
    int size;                               /* 0x08 */
    int current;                            /* 0x0C */
    char *cursor;                           /* 0x10 */
    char *end;                              /* 0x14 */
    unsigned char initialized;              /* 0x18 */
} LWMODEL_Globals;

extern LWMODEL_Globals g_lwmodel;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

void LWMODEL_PostInit__Fv(void)
{
    if (g_lwmodel.size > 0) {
        g_lwmodel.buffers[0] = _Alloc__6ApeMemUi10ApeMemPooli(g_lwmodel.size * 2, 0, 16);
        g_lwmodel.buffers[1] = g_lwmodel.buffers[0] + g_lwmodel.size;
        g_lwmodel.cursor = g_lwmodel.buffers[g_lwmodel.current];
        g_lwmodel.end = g_lwmodel.cursor + g_lwmodel.size;
    }
    g_lwmodel.initialized = 1;
}
