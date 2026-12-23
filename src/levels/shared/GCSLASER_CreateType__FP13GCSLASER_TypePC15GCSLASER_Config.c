/* GCSLASER_CreateType__FP13GCSLASER_TypePC15GCSLASER_Config -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares a laser type from its configuration: builds the vertices of the
 * cylinder the beam is drawn with, in video memory when there is room.
 */

typedef struct DRAW_VertexUVPos {
    unsigned short u, v;                    /* 0x00 */
    short x, y, z;                          /* 0x04 */
} DRAW_VertexUVPos;

typedef struct GCSLASER_Config {
    char pad_00[0x24];
    int sides;                              /* 0x24 */
} GCSLASER_Config;

typedef struct GCSLASER_Type {
    const GCSLASER_Config *config;          /* 0x00 */
    DRAW_VertexUVPos *vertices;             /* 0x04 */
    int vertexCount;                        /* 0x08 */
} GCSLASER_Type;

extern int DRAW_GetCylinderVertexCount__Fi(int sides);
extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void DRAW_FormCylinder__FP16DRAW_VertexUVPosiiff(DRAW_VertexUVPos *vertices, int count,
    int sides, float radius, float start);

/* Video memory first, main memory when that is full. */
static __inline__ void *AllocVertices(unsigned int size)
{
    void *memory = VRAM_Alloc__FUi(size);

    if (memory == 0 && size != 0) {
        memory = _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    }
    return memory;
}

void GCSLASER_CreateType__FP13GCSLASER_TypePC15GCSLASER_Config(GCSLASER_Type *type, const GCSLASER_Config *config)
{
    int sides;
    int count;
    DRAW_VertexUVPos *vertices;

    type->config = config;
    sides = config->sides;
    count = DRAW_GetCylinderVertexCount__Fi(sides);
    vertices = AllocVertices(count * sizeof(DRAW_VertexUVPos));
    DRAW_FormCylinder__FP16DRAW_VertexUVPosiiff(vertices, count, sides, 1.0f, 0.0f);
    type->vertices = vertices;
    type->vertexCount = count;
}
