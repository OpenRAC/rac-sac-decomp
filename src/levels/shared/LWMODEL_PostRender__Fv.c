/* LWMODEL_PostRender__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches to the other render buffer and restarts allocation at its beginning.
 */

typedef struct LWMODEL_Globals {
    char *buffers[2];       /* 0x00 */
    int buffer_size;        /* 0x08 */
    int buffer_index;       /* 0x0C */
    char *cursor;           /* 0x10 */
    char *end;              /* 0x14 */
    unsigned char allocated; /* 0x18 */
} LWMODEL_Globals;

extern LWMODEL_Globals g_lwmodel;

void LWMODEL_PostRender__Fv(void)
{
    g_lwmodel.buffer_index ^= 1;
    g_lwmodel.cursor = g_lwmodel.buffers[g_lwmodel.buffer_index];
    g_lwmodel.end = g_lwmodel.cursor + g_lwmodel.buffer_size;
}
