/* GCSWORLD_Init__Fi -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the ties and allocates the collision grid, its entry pool, the result
 * list and the two pairs of work buffers.
 */

typedef struct GridEntry {
    float center[3];            /* 0x00 */
    float radius;               /* 0x0C */
    unsigned int flags;         /* 0x10 */
    void *object;               /* 0x14 */
} GridEntry;

typedef struct GridCell {
    GridEntry *entries;         /* 0x0 */
    int count;                  /* 0x4 */
} GridCell;

typedef struct World {
    char pad_000[0x78];
    float matrix[12];           /* 0x078 */
    char pad_0A8[0x40];
    unsigned int bufferSize;    /* 0x0E8 */
    char pad_0EC[0xC];
    int field_0F8;              /* 0x0F8 */
    float *cameraMatrix;        /* 0x0FC */
    char pad_100[0x40];
    int field_140;              /* 0x140 */
    float fov;                  /* 0x144 */
    char pad_148[0x28];
    GridCell *cells;            /* 0x170 */
    GridCell overflow;          /* 0x174 */
    GridEntry **results;        /* 0x17C */
    int maxResults;             /* 0x180 */
    int bufferIndex;            /* 0x184 */
    void *buffersA[2];          /* 0x188 */
    void *buffersB[2];          /* 0x190 */
} World;

extern World g_gcs_world;

extern void GCSWORLD_LoadTies__Fv(void);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

#define Allocate(size) ((size) != 0 ? _Alloc__6ApeMemUi10ApeMemPooli((size), 0, 0x10) : 0)

void GCSWORLD_Init__Fi(int maxResults)
{
    GridEntry *entries;
    GridCell *cell;
    GridCell *end;
    int i;

    g_gcs_world.field_0F8 = 0;
    GCSWORLD_LoadTies__Fv();
    g_gcs_world.cameraMatrix = g_gcs_world.matrix;
    g_gcs_world.field_140 = 0;
    g_gcs_world.fov = 0.785398185f;
    g_gcs_world.cells = Allocate(128 * sizeof(GridCell));
    g_gcs_world.results = Allocate(maxResults * sizeof(GridEntry *));
    g_gcs_world.maxResults = maxResults;
    entries = Allocate((256 + 128 * 64) * sizeof(GridEntry));
    g_gcs_world.overflow.entries = entries;
    entries += 256;
    cell = g_gcs_world.cells;
    end = cell + 128;
    for (; cell != end; cell++) {
        cell->entries = entries;
        entries += 64;
    }
    g_gcs_world.bufferIndex = 0;
    for (i = 0; i < 2; i++) {
        g_gcs_world.buffersA[i] = Allocate(g_gcs_world.bufferSize);
        g_gcs_world.buffersB[i] = Allocate(g_gcs_world.bufferSize);
    }
}
