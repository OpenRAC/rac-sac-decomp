/* sceVu0RotMatrix -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rotates a matrix by three angles: about z first, then y, then x.
 */

extern void sceVu0RotMatrixX(float (*m0)[4], float (*m1)[4], float rx);
extern void sceVu0RotMatrixY(float (*m0)[4], float (*m1)[4], float ry);
extern void sceVu0RotMatrixZ(float (*m0)[4], float (*m1)[4], float rz);

void sceVu0RotMatrix(float (*m0)[4], float (*m1)[4], float *rot)
{
    sceVu0RotMatrixZ(m0, m1, rot[2]);
    sceVu0RotMatrixY(m0, m0, rot[1]);
    sceVu0RotMatrixX(m0, m0, rot[0]);
}
