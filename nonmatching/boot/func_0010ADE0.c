/* SCUS_976.23 0x0010ADE0, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0010AE20 (144 bytes linked). Recheck accesses
 * and their order before retrying.
 */

/* func_0010ADE0 : mise a l'echelle d'une matrice 3x3 par l'inverse de la
 * longueur de sa premiere ligne, avec transposition.
 *
 * La matrice occupe 48 octets : trois lignes de 4 flottants.
 * dst->m[l][c] = src->m[c][l] / |src->m[0]|.
 */

typedef struct {
    float m[3][4];
} Mat3;

void func_0010ADE0(Mat3 *dst, Mat3 *src)
{
    float a = src->m[0][0];
    float b = src->m[0][1];
    float c = src->m[0][2];
    float d = src->m[1][0];
    float e = src->m[1][1];
    float f = src->m[1][2];
    float g = src->m[2][0];
    float h = src->m[2][1];
    float i = src->m[2][2];
    float inv = 1.0f / (a * a + b * b + c * c);

    dst->m[0][0] = a * inv;
    dst->m[0][1] = d * inv;
    dst->m[0][2] = g * inv;
    dst->m[1][0] = b * inv;
    dst->m[1][1] = e * inv;
    dst->m[1][2] = h * inv;
    dst->m[2][0] = c * inv;
    dst->m[2][1] = f * inv;
    dst->m[2][2] = i * inv;
}
