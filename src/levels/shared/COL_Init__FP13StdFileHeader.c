/* COL_Init__FP13StdFileHeader -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the collision data; when the level has none, creates a table with one
 * empty surface type.
 */

typedef struct StdFileHeader StdFileHeader;
typedef struct SurfaceTypeDef SurfaceTypeDef;

extern int func_L01_18C4F8(StdFileHeader *header);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *memset(void *dst, int value, unsigned int size);
extern SurfaceTypeDef *G_collisionSurfaceTypeDefs;
extern int G_nCollisionSurfaceTypes;

int COL_Init__FP13StdFileHeader(StdFileHeader *header)
{
    int result = func_L01_18C4F8(header);

    if (result == 0) {
        G_collisionSurfaceTypeDefs = _Alloc__6ApeMemUi10ApeMemPooli(0x10, 0, 0x10);
        if (G_collisionSurfaceTypeDefs != 0) {
            memset(G_collisionSurfaceTypeDefs, 0, 0x10);
            G_nCollisionSurfaceTypes = 1;
            result = 1;
        }
    }
    return result;
}
