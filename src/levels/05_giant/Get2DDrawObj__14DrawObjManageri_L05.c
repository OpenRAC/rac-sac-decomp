/* Get2DDrawObj__14DrawObjManageri -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the address of one entry of the 2D draw object pool.
 */

typedef struct DrawObj {
    char pad_00[0x24];
} DrawObj;

typedef struct DrawObjManager {
    char pad_00[0x9008];
    DrawObj obj2D[1];               /* 0x9008 */
} DrawObjManager;

DrawObj *Get2DDrawObj__14DrawObjManageri(DrawObjManager *self, int index)
{
    return &self->obj2D[index];
}
