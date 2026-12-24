/* LWMODEL_Init__Fv -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the light-weight model module: no render memory reserved or allocated.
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

void LWMODEL_Init__Fv(void)
{
    g_lwmodel.buffer_index = 0;
    g_lwmodel.buffer_size = 0;
    g_lwmodel.buffers[1] = 0;
    g_lwmodel.allocated = 0;
    g_lwmodel.buffers[0] = 0;
}
