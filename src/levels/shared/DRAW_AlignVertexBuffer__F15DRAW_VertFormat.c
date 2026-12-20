/* DRAW_AlignVertexBuffer__F15DRAW_VertFormat -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the vertex buffer alignment diagnostic once.
 */

struct ApeLog;

extern signed char D_FE_0013F7A8;
extern struct ApeLog D_FE_00115608;
extern const char D_FE_00117AD0[];
extern const char D_FE_00117AF8[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void DRAW_AlignVertexBuffer__F15DRAW_VertFormat(int format)
{
    if (!D_FE_0013F7A8) {
        D_FE_0013F7A8 = 1;
        Printf__6ApeLogPCce(&D_FE_00115608, D_FE_00117AD0, 0xD7, D_FE_00117AF8);
    }
}
