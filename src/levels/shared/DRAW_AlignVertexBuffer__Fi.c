/* DRAW_AlignVertexBuffer__Fi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the vertex-buffer alignment diagnostic once; later calls do nothing.
 */
struct ApeLog;

extern signed char D_FE_0013F7A9;
extern struct ApeLog D_FE_00115608;
extern const char D_FE_00117AD0[];
extern const char D_FE_00117B28[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void DRAW_AlignVertexBuffer__Fi(int unused)
{
    if (!D_FE_0013F7A9) {
        D_FE_0013F7A9 = 1;
        Printf__6ApeLogPCce(&D_FE_00115608, D_FE_00117AD0, 0xDD, D_FE_00117B28);
    }
}
