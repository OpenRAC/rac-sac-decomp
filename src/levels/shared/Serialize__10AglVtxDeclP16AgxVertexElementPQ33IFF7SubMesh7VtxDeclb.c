/* Serialize__10AglVtxDeclP16AgxVertexElementPQ33IFF7SubMesh7VtxDeclb -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies one vertex declaration element from an IFF sub-mesh declaration into
 * an AgxVertexElement, translating the type and usage codes. The first call
 * logs a one-time message.
 */

struct ApeLog;

extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *fmt, ...);
extern int TranslateType__10AglVtxDeclQ43IFF7SubMesh7VtxDecl8DECLTYPEUc(int declType, unsigned char type);
extern int TranslateUsage__10AglVtxDeclQ43IFF7SubMesh7VtxDecl9DECLUSAGE(unsigned char usage);
extern char D_FE_00226512;
extern struct ApeLog D_FE_00129BB8;
extern char D_FE_0012C150[];
extern char D_FE_0012C1A0[];

struct AgxVertexElement {
    int usage;                          /* 0x00 */
    int type;                           /* 0x04 */
    unsigned char f08;                  /* 0x08 */
    unsigned char f09;                  /* 0x09 */
};

struct IFFVtxDecl {
    unsigned char b00;                  /* 0x00 usage */
    unsigned char b01;                  /* 0x01 */
    unsigned char b02;                  /* 0x02 declared type */
    unsigned char b03;                  /* 0x03 */
    char pad_04[4];                     /* 0x04 */
    unsigned char b08;                  /* 0x08 */
};

int Serialize__10AglVtxDeclP16AgxVertexElementPQ33IFF7SubMesh7VtxDeclb(void *self, struct AgxVertexElement *out, struct IFFVtxDecl *src, int flag)
{
    if (D_FE_00226512 == 0) {
        D_FE_00226512 = 1;
        Printf__6ApeLogPCce(&D_FE_00129BB8, D_FE_0012C150, 0x67, D_FE_0012C1A0);
    }
    out->f08 = src->b08;
    out->type = TranslateType__10AglVtxDeclQ43IFF7SubMesh7VtxDecl8DECLTYPEUc(src->b02, src->b03);
    out->usage = TranslateUsage__10AglVtxDeclQ43IFF7SubMesh7VtxDecl9DECLUSAGE(src->b00);
    out->f09 = src->b01;
    return 1;
}
