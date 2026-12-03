typedef struct {
    float m[3][3];
} Mat3;

void func_0010A280(Mat3 *dst, Mat3 *src)
{
    float t0 = src->m[0][0];
    float t1 = src->m[0][1];
    float t2 = src->m[0][2];
    float t3 = src->m[1][0];
    float t4 = src->m[1][1];
    float t5 = src->m[1][2];
    float t6 = src->m[2][0];
    float t7 = src->m[2][1];
    float t8 = src->m[2][2];

    dst->m[0][0] = t0;
    dst->m[0][1] = t3;
    dst->m[0][2] = t6;
    dst->m[1][0] = t1;
    dst->m[1][1] = t4;
    dst->m[1][2] = t7;
    dst->m[2][0] = t2;
    dst->m[2][1] = t5;
    dst->m[2][2] = t8;
}
