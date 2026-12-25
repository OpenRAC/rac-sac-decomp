/* TranslateType__10AglVtxDeclQ43IFF7SubMesh7VtxDecl8DECLTYPEUc -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the hardware format of a vertex element, from its declared type and
 * its number of components.
 */

typedef struct VertexFormats {
    int type;                       /* 0x00 */
    int formats[4];                 /* 0x04: one per number of components */
} VertexFormats;

extern VertexFormats D_FE_00109AB0[];

int TranslateType__10AglVtxDeclQ43IFF7SubMesh7VtxDecl8DECLTYPEUc(int type, unsigned char count)
{
    return D_FE_00109AB0[type].formats[count - 1];
}
