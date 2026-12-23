/* FX_ComputeTriangleCenters__FP4VEC4P22GDE_PSP_ALPHA_TRIANGLEi -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * For each triangle in a list, writes the average of its three vertex
 * positions into a four-float record, with w set to 1.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_08FF60.c.
 */

typedef struct {
    float v[4];
} VEC4;

typedef struct GDE_PSP_ALPHA_TRIANGLE {
    char pad_00[0x0C];
    float p0[3];        /* 0x0C */
    char pad_18[0x0C];  /* 0x18 */
    float p1[3];        /* 0x24 */
    char pad_30[0x0C];  /* 0x30 */
    float p2[3];        /* 0x3C */
} GDE_PSP_ALPHA_TRIANGLE;              /* stride 0x48 */

void FX_ComputeTriangleCenters__FP4VEC4P22GDE_PSP_ALPHA_TRIANGLEi(VEC4 *dest, GDE_PSP_ALPHA_TRIANGLE *tri, int count)
{
    VEC4 *end;

    end = dest + count;
    for (; dest != end; dest++, tri++) {
        dest->v[0] = (tri->p0[0] + tri->p1[0] + tri->p2[0]) / 3.0f;
        dest->v[1] = (tri->p0[1] + tri->p1[1] + tri->p2[1]) / 3.0f;
        dest->v[2] = (tri->p0[2] + tri->p1[2] + tri->p2[2]) / 3.0f;
        dest->v[3] = 1.0f;
    }
}
