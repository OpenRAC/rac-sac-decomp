/* ShockWave_Init__FP15ShockwaveTroupeUi -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the shock wave troupe and, the first time, builds the cylinder that
 * every shock wave is drawn with, in video memory when there is room.
 */

typedef struct ACTOR_Type {
    unsigned int actorOffset;       /* 0x00 */
    unsigned int actorSize;         /* 0x04 */
} ACTOR_Type;

typedef struct ShockwaveTroupe {
    char pad_00[0x1C];
    unsigned int material;          /* 0x1C */
} ShockwaveTroupe;

typedef struct DRAW_VertexUVPos {
    unsigned short u, v;
    short x, y, z;
} DRAW_VertexUVPos;

extern const ACTOR_Type D_L03_002D8A78;
/* The cylinder shared by all shock waves. */
typedef struct ShockWaveMesh {
    DRAW_VertexUVPos *vertices;
} ShockWaveMesh;

extern ShockWaveMesh D_L03_0029697C;

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(ShockwaveTroupe *troupe, const ACTOR_Type *type);
extern int DRAW_GetCylinderVertexCount__Fi(int sides);
extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void DRAW_FormCylinder__FP16DRAW_VertexUVPosiiff(DRAW_VertexUVPos *vertices, int count, int sides, float top, float bottom);

static __inline__ void *AllocMemory(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 0x10) : 0;
}

static __inline__ void AllocVertices(DRAW_VertexUVPos **out, int count)
{
    unsigned int size = count * sizeof(DRAW_VertexUVPos);

    *out = VRAM_Alloc__FUi(size);
    if (*out == 0) {
        *out = AllocMemory(size);
    }
}

void ShockWave_Init__FP15ShockwaveTroupeUi(ShockwaveTroupe *troupe, unsigned int material)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(troupe, &D_L03_002D8A78);
    troupe->material = material;
    if (D_L03_0029697C.vertices == 0) {
        int count = DRAW_GetCylinderVertexCount__Fi(0x20);

        AllocVertices(&D_L03_0029697C.vertices, count);
        DRAW_FormCylinder__FP16DRAW_VertexUVPosiiff(D_L03_0029697C.vertices, count, 0x20, 1.0f, 0.0f);
    }
}
