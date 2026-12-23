/* FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rotates the first pair of values by the second pair taken as cosine and
 * sine. Then rotates the two pairs of each following group by their own
 * cosine and sine pairs from the source rows.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_104D78.c.
 */

void FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(float *v, float *src, int n)
{
    float *p;
    float *end;
    float *cur;
    float *next;
    float *stop;
    float a0 = v[0];
    float a1 = v[1];
    float c = v[2];
    float s = v[3];

    v[0] = c * a0 - s * a1;
    v[1] = c * a1 + s * a0;
    p = v + 4;
    end = p + n * 4;
    src += 6;
    do {
        cur = p;
        stop = p + 4;
        next = src + 16;
        src += 12;
        do {
            float x = src[0];
            float y = src[1];
            float p0 = cur[0];
            float p1 = cur[1];
            cur[0] = x * p0 - y * p1;
            cur[1] = x * p1 + y * p0;
            cur += 2;
            src += 2;
        } while (cur != stop);
        src = next;
        p += 4;
    } while (p != end);
}
