/* FX_ComputeTriangleCenters__FP4VEC4P22GDE_PSP_ALPHA_TRIANGLEi -- 144 bytes. LEVEL1.REL 0x056248 (30 placements).
 *
 * Not a match on an accepted profile. Closest: sdk991111:-O2 -G0.
 * First difference: body byte 0x8; 8 of 36 words differ. The compiled body
 * is 140 bytes.
 * With the sdk991111sumstore compiler of OpenRAC/rac5-sm-decomp
 * (tools/compiler/build_gnu_ee.sh sdk991111sumstore) and the
 * gnu-ee-20261015 assembler, a route this project has not qualified, it
 * links exactly at all 30 placements.
 *
 * For each triangle in a list, writes the average of its three vertex
 * positions into a four-float record, with w set to 1.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_08FF60.c.
 *
 * Reopen when that route is qualified for these bodies (a measured cause
 * and a regression control over the proved bodies), or with a source form
 * that links exactly on an accepted profile.
 */
typedef struct {
    float v[4];
} VEC4;

typedef struct {
    char pad_00[0x0C];
    float p0[3];        /* 0x0C */
    char pad_18[0x0C];  /* 0x18 */
    float p1[3];        /* 0x24 */
    char pad_30[0x0C];  /* 0x30 */
    float p2[3];        /* 0x3C */
} PSP_TRI;              /* stride 0x48 */

void FX_ComputeTriangleCenters__FP4VEC4P22GDE_PSP_ALPHA_TRIANGLEi(VEC4 *dest, PSP_TRI *tri, int count)
{
    VEC4 *end;
    float x;
    float y;
    float z;

    end = dest + count;
    for (; dest != end; dest++, tri++) {
        dest->v[0] = (tri->p0[0] + tri->p1[0] + tri->p2[0]) / 3.0f;
        dest->v[1] = (tri->p0[1] + tri->p1[1] + tri->p2[1]) / 3.0f;
        x = tri->p0[2];
        y = tri->p1[2];
        z = tri->p2[2];
        x = x + y;
        dest->v[3] = 1.0f;
        dest->v[2] = (x + z) / 3.0f;
    }
}
