/* LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the 3x4 matrix carried by a moby, reduces it to the 4x3 layout the
 * shrapnel group emitter expects, and forwards the group, matrix and vector
 * list to that emitter.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_001D70.c.
 */

typedef struct LWSHRAPNEL_Group LWSHRAPNEL_Group;
typedef struct Moby Moby;
typedef struct VEC3 VEC3;

typedef struct {
    float c[3];
} Row3;

typedef struct {
    Row3 r[4];
} MATRIX43;

typedef struct {
    float c[4];
} Row4;

typedef struct {
    Row4 r[4];
} MATRIX4;

extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *dst, const MATRIX4 *src);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC8MATRIX43PPC4VEC3(LWSHRAPNEL_Group *group,
                                                                        const MATRIX43 *mat,
                                                                        const VEC3 **vecs);

void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(LWSHRAPNEL_Group *group,
                                                              const Moby *moby,
                                                              const VEC3 **vecs)
{
    MATRIX43 mat;

    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&mat, (const MATRIX4 *)moby);
    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC8MATRIX43PPC4VEC3(group, &mat, vecs);
}
