/* Inv__4AMtx -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Replaces this matrix by its inverse, working from a copy, and returns it.
 * The pointer returned by the inner call is not used.
 */

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec3;

typedef struct {
    AVec3 row[4];
} AMtx;

extern AMtx *Inv__4AMtxRC4AMtx(AMtx *self, const AMtx *src);

AMtx *Inv__4AMtx(AMtx *self)
{
    AMtx copy = *self;

    Inv__4AMtxRC4AMtx(self, &copy);
    return self;
}
