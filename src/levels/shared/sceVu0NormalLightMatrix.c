/* sceVu0NormalLightMatrix -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the matrix of three reversed, normalized light directions, one per column.
 */

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

extern void sceVu0ScaleVector(sceVu0FVECTOR dest, sceVu0FVECTOR src, float scale);
extern void sceVu0Normalize(sceVu0FVECTOR dest, sceVu0FVECTOR src);
extern void sceVu0TransposeMatrix(sceVu0FMATRIX dest, sceVu0FMATRIX src);

void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2)
{
    sceVu0FVECTOR direction;

    sceVu0ScaleVector(direction, l0, -1.0f);
    sceVu0Normalize(m[0], direction);
    sceVu0ScaleVector(direction, l1, -1.0f);
    sceVu0Normalize(m[1], direction);
    sceVu0ScaleVector(direction, l2, -1.0f);
    sceVu0Normalize(m[2], direction);
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
    sceVu0TransposeMatrix(m, m);
}
