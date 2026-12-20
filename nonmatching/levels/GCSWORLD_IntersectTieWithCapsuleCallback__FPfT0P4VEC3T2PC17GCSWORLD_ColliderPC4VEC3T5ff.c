/* GCSWORLD_IntersectTieWithCapsuleCallback__FPfT0P4VEC3T2PC17GCSWORLD_ColliderPC4VEC3T5ff -- 356 bytes. LEVEL24.REL 0x0F54E8 (2 placements).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0xE8; 3 of 89 words differ.
 * Prologue, argument setup and both calls match. The difference is the
 * return path: retail jumps the zero return into the shared epilogue at its
 * first saved-register reload and applies the byte mask after that single
 * reload but before the remaining restores, whereas the attempt masks the
 * result immediately after the call, before any restore, so the zero-return
 * jump lands one word differently. Mismatch class: return-path and epilogue
 * scheduling.
 *
 * Collision callback for a capsule against a tie: it tests the tie's
 * bounding box against a ray derived from the collider, and if that passes
 * it intersects the capsule with the tie's collision mesh and returns the
 * byte result.
 *
 * Reopen with the result held in a single local assigned in both arms and
 * returned once at the end (and without the redundant casts to unsigned
 * char on the callee results), so the mask is emitted at the join rather
 * than inside the call path.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x38];
    Vec3 mn;               /* 0x38 */
    Vec3 mx;               /* 0x44 */
} Tie;

typedef struct GCSWORLD_Collider GCSWORLD_Collider;

extern float sqrtf(float x);
extern int TestOBBWithRayInternal__FPC4VEC3N70fff(const void *a0, const void *a1, const void *a2,
                                                  void *a3, void *t0, void *t1, void *t2, void *t3,
                                                  float f12, float f13, float f14);
extern int COL_IntersectCapsuleWithMesh__FPfT0P4VEC3T2PC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T2(
                                                  float *a0, float *a1, void *a2, void *a3,
                                                  void *t0, void *t1, float f12, float f13,
                                                  void *t2, void *t3, void *stk);
extern char D_L24_003A102D[];

unsigned char GCSWORLD_IntersectTieWithCapsuleCallback__FPfT0P4VEC3T2PC17GCSWORLD_ColliderPC4VEC3T5ff(
    float *fa, float *fb, Vec3 *pa, Vec3 *pb, GCSWORLD_Collider *col,
    const Vec3 *pc, const Vec3 *pd, float f12, float f13)
{
    Vec3 *axis;
    Tie *tie;
    Vec3 *mn;
    Vec3 *mx;
    float len2;
    float len;

    axis = (Vec3 *)((char *)col - 0x5C);
    tie = *(Tie **)((char *)axis + 0x58);
    mn = &tie->mn;
    mx = &tie->mx;
    len2 = axis->x * axis->x + axis->y * axis->y + axis->z * axis->z;
    len = sqrtf(len2);
    if ((unsigned char)TestOBBWithRayInternal__FPC4VEC3N70fff(mn, mx, axis,
                                                              (char *)col - 0x50, (char *)col - 0x44,
                                                              (char *)col - 0x38, (void *)pc, (void *)pd,
                                                              f12, len2, f13 * len)) {
        return (unsigned char)COL_IntersectCapsuleWithMesh__FPfT0P4VEC3T2PC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T2(
            fa, fb, pa, pb, (void *)pc, (void *)pd, f12, f13, tie, axis, *(void **)(D_L24_003A102D + 0x20F7));
    }
    return 0;
}
