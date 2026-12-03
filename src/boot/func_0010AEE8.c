typedef struct { float m[3][4]; } Mat3;

void func_0010AEE8(Mat3 *dst, Mat3 *src)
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
