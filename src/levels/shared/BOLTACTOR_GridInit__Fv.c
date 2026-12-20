/* BOLTACTOR_GridInit__Fv -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives the tile grid parameters from the loaded collision mesh bounds and
 * allocates the grid buffer, then resets the grid.
 */
typedef struct {
    float f[3];
} V12;

typedef struct {
    char pad0[0x38];
    V12 a;                      /* 0x38 */
    char pad44[0xC];
    V12 b;                      /* 0x50 */
} Src;

/* Grid state; the object sits 0x1ABC bytes before D_L01_003AC824. */
typedef struct BoltGrid {
    char pad000[0x2A8];
    int buf;                    /* 0x2A8 */
    char pad2AC[0x1AB0 - 0x2AC];
    int w;                      /* 0x1AB0 */
    int h;                      /* 0x1AB4 */
    int n;                      /* 0x1AB8 */
    char pad1ABC[0xC];          /* 0x1ABC, origin (written through D_L01_003AC824.a) */
    V12 b;                      /* 0x1AC8 */
    float scaleX;               /* 0x1AD4 */
    float fixedScale;           /* 0x1AD8 */
    float scaleZ;               /* 0x1ADC */
    float cellInvX;             /* 0x1AE0 */
    float fixedInv;             /* 0x1AE4 */
    float cellInvZ;             /* 0x1AE8 */
} BoltGrid;

extern Src *G_pPrimaryCollisionMesh;
typedef struct {
    V12 a;
    V12 b;
} Pair;

extern Pair D_L01_003AC824;

#define G ((BoltGrid *)((char *)&D_L01_003AC824 - 0x1ABC))
extern float ceilf(float x);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void BOLTACTOR_GridReset__Fv(void);

void BOLTACTOR_GridInit__Fv(void)
{
    float r;
    unsigned int size;

    D_L01_003AC824.a = G_pPrimaryCollisionMesh->a;
    D_L01_003AC824.b = G_pPrimaryCollisionMesh->b;
    r = 1.0f / G->b.f[1];
    G->cellInvX = 0.0625f;
    G->scaleX = 16.0f;
    G->scaleZ = 16.0f;
    G->cellInvZ = 0.0625f;
    r = r * 65536.0f;
    G->fixedScale = r;
    G->fixedInv = 1.0f / r;
    G->w = (int)ceilf(G->b.f[0] * 0.0625f);
    G->h = (int)ceilf(G->b.f[2] * 0.0625f);
    G->n = G->w * G->h;
    size = G->n * 2;
    G->buf = size ? (int)_Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
    BOLTACTOR_GridReset__Fv();
}
