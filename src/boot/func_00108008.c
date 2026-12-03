void func_00108008(float *out, float *a, float *b)
{
    float t0, t1, t2, t3, t4, t5, t6, t7, t8;

    t0 = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
    t1 = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
    t2 = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];
    t3 = a[4] * b[0] + a[5] * b[3] + a[6] * b[6];
    t4 = a[4] * b[1] + a[5] * b[4] + a[6] * b[7];
    t5 = a[4] * b[2] + a[5] * b[5] + a[6] * b[8];
    t6 = a[8] * b[0] + a[9] * b[3] + a[10] * b[6];
    t7 = a[8] * b[1] + a[9] * b[4] + a[10] * b[7];
    t8 = a[8] * b[2] + a[9] * b[5] + a[10] * b[8];

    out[0] = t0;
    out[1] = t1;
    out[2] = t2;
    out[3] = t3;
    out[4] = t4;
    out[5] = t5;
    out[6] = t6;
    out[7] = t7;
    out[8] = t8;
}
