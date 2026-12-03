/* func_0010AE78 : transpose d'une matrice 3x3 et mise a l'echelle par un scalaire.
 *
 * La matrice occupe 48 octets : trois lignes de 4 flottants (les 3 premiers
 * de chaque ligne sont utilises, le 4e est un remplissage).
 * dst->m[l][c] = src->m[c][l] * s.
 */

typedef struct {
    float m[3][4];
} Mat3;

void func_0010AE78(Mat3 *dst, Mat3 *src, float s)
{
    float a = src->m[0][0] * s;
    float b = src->m[0][1] * s;
    float c = src->m[0][2] * s;
    float d = src->m[1][0] * s;
    float e = src->m[1][1] * s;
    float f = src->m[1][2] * s;
    float g = src->m[2][0] * s;
    float h = src->m[2][1] * s;
    float i = src->m[2][2] * s;

    dst->m[0][0] = a;
    dst->m[0][1] = d;
    dst->m[0][2] = g;
    dst->m[1][0] = b;
    dst->m[1][1] = e;
    dst->m[1][2] = h;
    dst->m[2][0] = c;
    dst->m[2][1] = f;
    dst->m[2][2] = i;
}
