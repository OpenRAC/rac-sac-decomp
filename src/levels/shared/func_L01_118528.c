/* func_L01_118528 -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes private copies of the two crate vertex tables of the shared model
 * and halves the brightness of every vertex colour in them.
 */

typedef struct {
    char pad_00[0x10];
    unsigned int color;     /* 0x10 */
    char pad_14[4];
} BodyVertex;

typedef struct {
    char pad_00[0x10];
    unsigned int color;     /* 0x10 */
} TrimVertex;

typedef struct {
    char pad_00[4];
    BodyVertex *body;       /* 0x04 */
    int bodyCount;          /* 0x08 */
    TrimVertex *trim;       /* 0x0C */
    int trimCount;          /* 0x10 */
} UberBOG;

typedef struct {
    char pad_00[0x18];
    BodyVertex *body;       /* 0x18 */
    unsigned int bodyCount; /* 0x1C */
    TrimVertex *trim;       /* 0x20 */
    unsigned int trimCount; /* 0x24 */
    unsigned char ready;    /* 0x28 */
} CrateShared;

extern CrateShared g_crateShared;
extern UberBOG *G_UberBOG;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *memcpy(void *dst, const void *src, unsigned int size);

#define ALLOC_ARRAY(type, count) \
    ((count) * sizeof(type) != 0 ? (type *)_Alloc__6ApeMemUi10ApeMemPooli((count) * sizeof(type), 0, 16) : 0)

void func_L01_118528(void)
{
    g_crateShared.ready = 1;

    g_crateShared.bodyCount = G_UberBOG->bodyCount;
    g_crateShared.body = ALLOC_ARRAY(BodyVertex, g_crateShared.bodyCount);
    memcpy(g_crateShared.body, G_UberBOG->body, g_crateShared.bodyCount * sizeof(BodyVertex));
    {
        unsigned int i;

        for (i = 0; i != g_crateShared.bodyCount; i++) {
            g_crateShared.body[i].color = (g_crateShared.body[i].color & 0xFEFEFE) >> 1;
        }
    }

    g_crateShared.trim = ALLOC_ARRAY(TrimVertex, G_UberBOG->trimCount);
    memcpy(g_crateShared.trim, G_UberBOG->trim, g_crateShared.trimCount * sizeof(TrimVertex));
    {
        unsigned int i;

        for (i = 0; i != g_crateShared.trimCount; i++) {
            g_crateShared.trim[i].color = (g_crateShared.trim[i].color & 0xFEFEFE) >> 1;
        }
    }
}
