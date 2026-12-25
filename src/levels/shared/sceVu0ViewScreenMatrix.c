/* sceVu0ViewScreenMatrix -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the matrix that takes view space to screen space: a perspective
 * matrix for the screen distance, followed by the scale and offset of the
 * screen and of the depth range.
 */

extern void sceVu0UnitMatrix(float (*m)[4]);
extern void sceVu0MulMatrix(float (*m0)[4], float (*m1)[4], float (*m2)[4]);

void sceVu0ViewScreenMatrix(float (*m)[4], float scrz, float ax, float ay,
                            float cx, float cy, float zmin, float zmax,
                            float nearz, float farz)
{
    float mt[4][4];
    float az;
    float cz;

    cz = (-zmax * nearz + zmin * farz) / (-nearz + farz);
    az = farz * nearz * (-zmin + zmax) / (-nearz + farz);

    sceVu0UnitMatrix(m);
    m[0][0] = scrz;
    m[1][1] = scrz;
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[3][2] = 1.0f;
    m[2][3] = 1.0f;

    sceVu0UnitMatrix(mt);
    mt[0][0] = ax;
    mt[1][1] = ay;
    mt[2][2] = az;
    mt[3][0] = cx;
    mt[3][1] = cy;
    mt[3][2] = cz;

    sceVu0MulMatrix(m, mt, m);
}
