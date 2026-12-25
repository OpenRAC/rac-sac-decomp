/* DrawPube__FP4PUBE -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the lines of the object, with another primitive once there are more than eleven
 * vertices.
 */

typedef struct PUBE_VERT {
    float x, y, z, w;
} PUBE_VERT;

typedef struct PUBE {
    unsigned int count;                     /* 0x00 */
    char pad_04[0xC];
    PUBE_VERT verts[1];                     /* 0x10 */
} PUBE;

extern void DrawLines__FPC9PUBE_VERTUiUi(const PUBE_VERT *verts, unsigned int count, unsigned int primitive);

void DrawPube__FP4PUBE(PUBE *pube)
{
    DrawLines__FPC9PUBE_VERTUiUi(pube->verts, pube->count, pube->count <= 11 ? 0x4F000000 : 0x2F000000);
}
