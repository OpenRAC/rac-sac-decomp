void func_00109DA0(float *out, const float *m, const float *v, int n)
{
    float r0, r1, r2;
    float a0 = m[0], a1 = m[1], a2 = m[2];
    float a3 = m[4], a4 = m[5], a5 = m[6];
    float a6 = m[8], a7 = m[9], a8 = m[10];

    if (n > 0) {
        do {
            n--;
            r0 = v[0] * a0 + v[1] * a3 + v[2] * a6;
            r1 = v[0] * a1 + v[1] * a4 + v[2] * a7;
            r2 = v[0] * a2 + v[1] * a5 + v[2] * a8;
            out[0] = r0;
            out[1] = r1;
            out[2] = r2;
            out += 3;
            v += 3;
        } while (n != 0);
    }
}
