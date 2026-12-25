/* CorrectEndianAllColVertex__FP4VEC3Ui -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Byte-swaps every vertex of a collision file.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

extern void CorrectEndianVec3__FR4VEC3(VEC3 *v);

void CorrectEndianAllColVertex__FP4VEC3Ui(VEC3 *vertices, unsigned int count)
{
    unsigned int i;

    for (i = 0; i < count; i++)
        CorrectEndianVec3__FR4VEC3(&vertices[i]);
}
