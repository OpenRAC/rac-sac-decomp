/* COL_IntersectSweptSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T1 -- 232 bytes. LEVEL1.REL 0x192578 (30 placements).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0x0; 9 of 58 words differ.
 * The body matches except for the stack frame: retail uses a larger frame
 * and saves the two saved registers with 128-bit stores in 16-byte slots,
 * while the compiled code uses a smaller frame with 64-bit saves. Mismatch
 * class: stack frame and save-slot layout.
 *
 * Runs the internal swept-sphere mesh intersection, transforms the returned
 * vector by the matrix, normalises it, and returns 1, or 0 when the
 * internal routine finds nothing.
 *
 * Reopen with a local that forces 16-byte alignment in the frame (a
 * vector-typed temporary instead of a plain float array), since the wider
 * save slots suggest the retail frame holds an aligned object.
 */
typedef struct VEC3 VEC3;
typedef struct MATRIX3 MATRIX3;
typedef struct MATRIX43 MATRIX43;
typedef struct PackedSurfaceInfo PackedSurfaceInfo;
typedef struct CollisionMesh CollisionMesh;

extern float sqrtf(float x);
extern char *COL_IntersectSweptSphereWithMeshInternal__FPfT0P4VEC3P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T2(
    float *out, float *a0, VEC3 *a1, PackedSurfaceInfo *info, const VEC3 *p4, const VEC3 *p5,
    float f12, float f13, const CollisionMesh *mesh, const MATRIX43 *m, VEC3 *last);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(float *out, const MATRIX43 *m, char *in);

int COL_IntersectSweptSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T1(
    float *a0, VEC3 *a1, float *v, PackedSurfaceInfo *info, const VEC3 *p4, const VEC3 *p5,
    float f12, float f13, const CollisionMesh *mesh, const MATRIX43 *m, VEC3 *last)
{
    float buf[4];
    char *r;
    float len;
    float k;

    r = COL_IntersectSweptSphereWithMeshInternal__FPfT0P4VEC3P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T2(
        buf, a0, a1, info, p4, p5, f12, f13, mesh, m, last);
    if (r == 0)
        return 0;
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(v, m, r + 8);
    len = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    k = 1.0f / len;
    v[0] = k * v[0];
    v[1] = k * v[1];
    v[2] = k * v[2];
    return 1;
}
