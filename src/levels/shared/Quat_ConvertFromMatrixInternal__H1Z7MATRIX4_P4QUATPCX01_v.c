/* Quat_ConvertFromMatrixInternal__H1Z7MATRIX4_P4QUATPCX01_v -- 560 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts a rotation matrix to a quaternion, choosing the largest diagonal term.
 */
/* Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_123788.c. */
extern float sqrtf(float);

void Quat_ConvertFromMatrixInternal__H1Z7MATRIX4_P4QUATPCX01_v(float *q, const float *m)
{
    int k;
    float best, t1, t2, t3, s, w, inv;

    k = 0;
    best = m[0] + m[5] + m[10];
    t1 = m[0] - m[5] - m[10];
    t2 = m[5] - m[0] - m[10];
    t3 = m[10] - m[0] - m[5];
    if (best < t1) {
        best = t1;
        k = 1;
    }
    if (best < t2) {
        best = t2;
        k = 2;
    }
    if (best < t3) {
        best = t3;
        k = 3;
    }
    s = sqrtf(best + 1.0f);
    w = s * 0.5f;
    inv = 0.25f / w;
    switch (k) {
    case 0:
        q[3] = w;
        q[0] = (m[6] - m[9]) * inv;
        q[1] = (m[8] - m[2]) * inv;
        q[2] = (m[1] - m[4]) * inv;
        break;
    case 1:
        q[3] = (m[6] - m[9]) * inv;
        q[0] = w;
        q[1] = (m[1] + m[4]) * inv;
        q[2] = (m[8] + m[2]) * inv;
        break;
    case 2:
        q[3] = (m[8] - m[2]) * inv;
        q[0] = (m[1] + m[4]) * inv;
        q[1] = w;
        q[2] = (m[6] + m[9]) * inv;
        break;
    case 3:
        q[3] = (m[1] - m[4]) * inv;
        q[0] = (m[8] + m[2]) * inv;
        q[1] = (m[6] + m[9]) * inv;
        q[2] = w;
        break;
    }
}
