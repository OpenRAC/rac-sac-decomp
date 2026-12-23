/* BOLTACTOR_PreDraw__Fv -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records the camera position for the bolt grid, reports the collected bolts
 * to every registered magnet and empties the magnet list.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct RenderTarget {
    char pad_000[0x170];
    VEC3 cameraPos;             /* 0x170 */
} RenderTarget;

typedef struct McpGlobals {
    char pad_00000[0x1C094];
    RenderTarget *target;       /* 0x1C094 */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *instance;       /* 0x00 */
} McpGlobalsRef;

typedef struct BoltMagnet {
    VEC3 pos;                   /* 0x00 */
    char pad_0C[0x18 - 0xC];
    float radius;               /* 0x18 */
    int bolts;                  /* 0x1C */
    void *owner;                /* 0x20 */
    void (*collect)(void *owner, int bolts); /* 0x24 */
} BoltMagnet;

typedef struct BoltGlobals {
    char pad_0000[0x288];
    unsigned char magnetCount;  /* 0x0288 */
    unsigned char hasViewPos;   /* 0x0289 */
    char pad_028A[2];
    VEC3 viewPos;               /* 0x028C */
} BoltGlobals;

extern McpGlobalsRef g_pMcpGlobals;
extern BoltGlobals g_boltActor;
extern BoltMagnet D_L01_003B1738[];

#define VEC3_COPY(d, s) { \
    VEC3 *_d = (d); \
    const VEC3 *_s = (s); \
    _d->x = _s->x; \
    _d->y = _s->y; \
    _d->z = _s->z; \
}

static __inline__ void Assign(VEC3 *d, const VEC3 *s)
{
    *d = *s;
}

void BOLTACTOR_PreDraw__Fv(void)
{
    VEC3 viewPos;
    VEC3 cameraPos;
    unsigned char i;

    VEC3_COPY(&cameraPos, &g_pMcpGlobals.instance->target->cameraPos)
    viewPos = cameraPos;
    Assign(&g_boltActor.viewPos, &viewPos);
    g_boltActor.hasViewPos = 1;
    for (i = 0; i < g_boltActor.magnetCount; i++) {
        if (D_L01_003B1738[i].collect != 0 && D_L01_003B1738[i].owner != 0 && D_L01_003B1738[i].bolts != 0)
            D_L01_003B1738[i].collect(D_L01_003B1738[i].owner, D_L01_003B1738[i].bolts);
    }
    g_boltActor.magnetCount = 0;
}
