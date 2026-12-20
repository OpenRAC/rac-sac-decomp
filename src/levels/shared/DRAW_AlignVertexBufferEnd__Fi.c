/* DRAW_AlignVertexBufferEnd__Fi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * On the first call, sets a one-shot flag and logs a diagnostic line
 * through the ApeLog channel. Later calls do nothing.
 */

struct ApeLog;

extern signed char D_FE_0013F7AA;
extern struct ApeLog D_FE_00115608;
extern char D_FE_00117AD0[];
extern char D_FE_00117B50[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void DRAW_AlignVertexBufferEnd__Fi(int unused)
{
    if (D_FE_0013F7AA == 0) {
        D_FE_0013F7AA = 1;
        Printf__6ApeLogPCce(&D_FE_00115608, D_FE_00117AD0, 0xE3, D_FE_00117B50);
    }
}
