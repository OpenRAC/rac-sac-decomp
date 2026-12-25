/* __4AMtxRC6AMtx33RC5AVec3 -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a transform from the three rows of a 3x3 matrix and a translation, and
 * returns it.
 */

typedef struct AVec3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} __attribute__((aligned(16))) AVec3;

typedef struct AMtx33 {
    AVec3 row[3];               /* 0x00 */
} AMtx33;

typedef struct AMtx {
    AVec3 row[4];               /* 0x00 */
} AMtx;

AMtx *__4AMtxRC6AMtx33RC5AVec3(AMtx *self, const AMtx33 *rot, const AVec3 *pos)
{
    self->row[0] = rot->row[0];
    self->row[1] = rot->row[1];
    self->row[2] = rot->row[2];
    self->row[3] = *pos;
    return self;
}
