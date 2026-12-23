/* Navigate_FollowPath__FP8NavigateP4MobyPC14NavigateParamsPC5CurvePUcG20NavigateAnimStateIDsUi
 * -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the actor toward the current target. When the move helper returns 0,
 * advances the point index and copies the X and Z of the next path point to
 * the target. Returns 1 when the index passes the last point, otherwise 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_031268.c.
 */

typedef struct Col {
    unsigned char c[4];
} Col;

typedef struct Path {
    char pad_00[4];
    float *points;
    char pad_08[0xC];
    unsigned short count;
} Path;

extern int Navigate_GoToPointAnim__FP8NavigateP4MobyPC14NavigateParamsG20NavigateAnimStateIDsUi(void *, void *, float *, Col, int);

int Navigate_FollowPath__FP8NavigateP4MobyPC14NavigateParamsPC5CurvePUcG20NavigateAnimStateIDsUi(float *out, void *a, float *b, Path *path, unsigned char *index, Col col, int flags)
{
    float *pt;
    Col c;

    c = col;
    if (Navigate_GoToPointAnim__FP8NavigateP4MobyPC14NavigateParamsG20NavigateAnimStateIDsUi(out, a, b, c, flags | 3) == 0) {
        *index = *index + 1;
        if (*index >= path->count) {
            return 1;
        }
        pt = (float *)((*index << 4) + (int)path->points);
        out[0] = pt[0];
        out[1] = pt[2];
    }
    return 0;
}
