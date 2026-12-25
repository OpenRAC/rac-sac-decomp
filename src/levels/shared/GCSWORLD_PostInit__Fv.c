/* GCSWORLD_PostInit__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates one record of 12 bytes for each collision vertex that the largest
 * registered mesh needs.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct GcsWorld {
    char pad_000[0xF4];
    VEC3 *vertices;             /* 0x0F4 */
    int maxVertices;            /* 0x0F8 */
} GcsWorld;

extern GcsWorld g_gcs_world;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

#define Allocate(size) ((size) != 0 ? _Alloc__6ApeMemUi10ApeMemPooli((size), 0, 0x10) : 0)

void GCSWORLD_PostInit__Fv(void)
{
    g_gcs_world.vertices = Allocate(g_gcs_world.maxVertices * sizeof(VEC3));
}
