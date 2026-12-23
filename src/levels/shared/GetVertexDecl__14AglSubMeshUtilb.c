/* GetVertexDecl__14AglSubMeshUtilb -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns one of the two vertex layouts of the utility meshes, which are set up on
 * the first call.
 */

typedef struct AglVtxElement {
    int field_00;                   /* 0x00 */
    int type;                       /* 0x04: 0x12 ends the list */
    int field_08;                   /* 0x08 */
} AglVtxElement;

typedef struct AglVtxDecl {
    const AglVtxElement *elements;  /* 0x00 */
    unsigned int stride : 15;       /* 0x04 */
    unsigned int flag : 1;
    unsigned int numElements : 8;   /* 0x06 */
    unsigned int : 8;
} AglVtxDecl;

extern unsigned char D_FE_00108D40;
extern AglVtxDecl D_FE_002252E8[2];
extern const AglVtxElement D_FE_00108CE0[];
extern const AglVtxElement D_FE_00108D10[];

static __inline__ void InitVtxDecl(AglVtxDecl *self, const AglVtxElement *elements, int stride)
{
    const AglVtxElement *element;

    self->elements = elements;
    self->stride = stride;
    self->flag = 1;
    self->numElements = 0;
    for (element = elements; element->type != 0x12; element++)
        self->numElements++;
}

AglVtxDecl *GetVertexDecl__14AglSubMeshUtilb(int second)
{
    if (!D_FE_00108D40) {
        D_FE_00108D40 = 1;
        InitVtxDecl(&D_FE_002252E8[0], D_FE_00108CE0, 0x14);
        InitVtxDecl(&D_FE_002252E8[1], D_FE_00108D10, 0x14);
    }
    return second ? &D_FE_002252E8[1] : &D_FE_002252E8[0];
}
