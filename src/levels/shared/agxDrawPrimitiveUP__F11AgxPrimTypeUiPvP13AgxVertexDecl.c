/* agxDrawPrimitiveUP__F11AgxPrimTypeUiPvP13AgxVertexDecl -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records the vertex declaration for the user-pointer draw path and logs
 * the unsupported-draw diagnostic once.
 *
 * Adapted from rac-sac-decomp src/levels/shared/DRAW_AlignVertexBuffer__F15DRAW_VertFormat.c.
 */

struct ApeLog;
struct AgxVertexDecl;

extern void *D_FE_00226A10;
extern signed char D_FE_00256702;
extern struct ApeLog D_FE_00126D78;
extern const char D_FE_00127E70[];
extern const char D_FE_00127ED8[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxDrawPrimitiveUP__F11AgxPrimTypeUiPvP13AgxVertexDecl(int prim_type, unsigned int count,
                                                            void *vertices,
                                                            struct AgxVertexDecl *decl)
{
    D_FE_00226A10 = decl;
    if (!D_FE_00256702) {
        D_FE_00256702 = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_00127E70, 0x27, D_FE_00127ED8);
    }
}
