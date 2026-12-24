/* func_00131850 -- 436 bytes.
 *
 * A function of the boot executable at 0x00131850; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Runs a Fourier transform of real data in place, forward or inverse by the
 * sign of the direction. Extends the weight table and the coefficient table
 * first when they are too short for the length.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/rdft.c.
 */

extern void func_0012DF70(int length, int *work, float *weights);
extern void func_00131A08(int length, int *work, float *coefficients);
extern void func_00131B18(int n, float *a, int *scratch, int nw, const float *weights);
extern void func_00131CC0(int n, float *a, int *scratch, int nw, const float *weights);
extern void func_00131E68(int n, float *a, int nc, const float *coefficients);
extern void func_00131F38(int n, float *a, int nc, const float *coefficients);

void func_00131850(int n, int direction, float *a, int *work, float *weights)
{
    int nw = work[0];
    int nc;

    if (n > (nw << 2)) {
        nw = n >> 2;
        func_0012DF70(nw, work, weights);
    }
    nc = work[1];
    if (n > (nc << 2)) {
        nc = n >> 2;
        func_00131A08(nc, work, weights + nw);
    }

    if (direction >= 0) {
        float difference;

        if (n > 4) {
            func_00131B18(n, a, work + 2, nw, weights);
            func_00131E68(n, a, nc, weights + nw);
        } else if (n == 4) {
            func_00131B18(n, a, work + 2, nw, weights);
        }
        difference = a[0] - a[1];
        a[0] = a[0] + a[1];
        a[1] = difference;
    } else {
        a[1] = (a[0] - a[1]) * 0.5f;
        a[0] -= a[1];
        if (n > 4) {
            func_00131F38(n, a, nc, weights + nw);
            func_00131CC0(n, a, work + 2, nw, weights);
        } else if (n == 4) {
            func_00131CC0(n, a, work + 2, nw, weights);
        }
    }
}
