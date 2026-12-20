/* agxVertexBufferSet__FR9AgxBufferR13AgxVertexDeclUiUi -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records the vertex buffer and vertex declaration in the graphics state. The
 * first call also logs a one-time diagnostic. The two count arguments are unused.
 *
 * Adapted from rac-sac-decomp src/levels/shared/agxDrawIndexedPrimitive__F11AgxPrimTypeUiUi.c.
 */

struct ApeLog;

/* The function's static "done" flag (retail name
 * _54agxVertexBufferSet__FR9AgxBufferR13AgxVertexDeclUiUi.0$done, not a C identifier). */
extern signed char D_FE_002566B9;

extern struct ApeLog D_FE_00126D78;
extern const char D_FE_00126D98[];
extern const char D_FE_00126DF0[];
struct AgxState {
    unsigned char pad_00[0x7C];     /* 0x00 */
    void *vertexBuffer;             /* 0x7C */
    void *vertexDecl;               /* 0x80 */
};

extern struct AgxState g_agx;
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxVertexBufferSet__FR9AgxBufferR13AgxVertexDeclUiUi(void *buffer, void *decl, unsigned int first, unsigned int count)
{
    if (!D_FE_002566B9) {
        D_FE_002566B9 = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_00126D98, 0x64, D_FE_00126DF0);
    }
    g_agx.vertexBuffer = buffer;
    g_agx.vertexDecl = decl;
}
