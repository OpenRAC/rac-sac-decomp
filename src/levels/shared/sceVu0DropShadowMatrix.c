/* sceVu0DropShadowMatrix -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the matrix that projects a shadow onto the plane a, b, c, from a light
 * direction when the mode is set and from a light position otherwise.
 */

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

void sceVu0DropShadowMatrix(sceVu0FMATRIX m, sceVu0FVECTOR light, float a, float b, float c, int mode)
{
    if (mode) {
        float x = light[0];
        float y = light[1];
        float z = light[2];
        float d;

        d = 1.0f - (a * x + b * y + c * z);
        m[0][0] = a * x + d;
        m[1][0] = b * x;
        m[2][0] = c * x;
        m[3][0] = -x;
        m[0][1] = a * y;
        m[1][1] = b * y + d;
        m[2][1] = c * y;
        m[3][1] = -y;
        m[0][2] = a * z;
        m[1][2] = b * z;
        m[2][2] = c * z + d;
        m[3][2] = -z;
        m[0][3] = a;
        m[1][3] = b;
        m[2][3] = c;
        m[3][3] = d - 1.0f;
    } else {
        float x = light[0];
        float y = light[1];
        float z = light[2];
        float d;
        float scale;

        d = a * x + b * y + c * z;
        scale = -1.0f / d;
        m[0][0] = scale * (a * x - d);
        m[1][0] = scale * (b * x);
        m[2][0] = scale * (c * x);
        m[3][0] = scale * -x;
        m[0][1] = scale * (a * y);
        m[1][1] = scale * (b * y - d);
        m[2][1] = scale * (c * y);
        m[3][1] = scale * -y;
        m[0][2] = scale * (a * z);
        m[1][2] = scale * (b * z);
        m[2][2] = scale * (c * z - d);
        m[3][2] = scale * -z;
        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        m[3][3] = scale * -d;
    }
}
