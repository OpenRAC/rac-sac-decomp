/* DRAW_DrawVertices__FPCvUiPC8MATRIX43PC2UVT3UiUi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the vertex drawing diagnostic once. The arguments are not used.
 */

struct ApeLog;
struct MATRIX43;
struct UV;

extern signed char D_FE_0013F7AB;
extern char D_FE_00115608[];
extern const char D_FE_00117AD0[];
extern const char D_FE_00117B78[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void DRAW_DrawVertices__FPCvUiPC8MATRIX43PC2UVT3UiUi(const void *verts, unsigned int count,
    const struct MATRIX43 *matrix, const struct UV *uv, const struct UV *uv2,
    unsigned int a5, unsigned int a6)
{
    if (!D_FE_0013F7AB) {
        D_FE_0013F7AB = 1;
        Printf__6ApeLogPCce((struct ApeLog *)D_FE_00115608, D_FE_00117AD0, 0x62A, D_FE_00117B78);
    }
}
