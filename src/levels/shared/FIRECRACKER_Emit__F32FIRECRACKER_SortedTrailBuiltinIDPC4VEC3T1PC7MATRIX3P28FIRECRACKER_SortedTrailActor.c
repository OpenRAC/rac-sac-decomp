/* FIRECRACKER_Emit__F32FIRECRACKER_SortedTrailBuiltinIDPC4VEC3T1PC7MATRIX3P28FIRECRACKER_SortedTrailActor -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the actor of the trail.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0F0178.c.
 */

typedef struct VEC3 VEC3;
typedef struct MATRIX3 MATRIX3;
typedef struct FIRECRACKER_SortedTrailActor FIRECRACKER_SortedTrailActor;

typedef struct { unsigned char bytes[52]; } Entry;
extern Entry D_L01_003B5D2C[];
extern FIRECRACKER_SortedTrailActor *FIRECRACKER_Emit__FP29FIRECRACKER_SortedTrailTroupePC4VEC3T1PC7MATRIX3P28FIRECRACKER_SortedTrailActor(
    void *entry, void *v, const VEC3 *end, const MATRIX3 *matrix,
    FIRECRACKER_SortedTrailActor *trail);

FIRECRACKER_SortedTrailActor *FIRECRACKER_Emit__F32FIRECRACKER_SortedTrailBuiltinIDPC4VEC3T1PC7MATRIX3P28FIRECRACKER_SortedTrailActor(
    unsigned int index, void *v, const VEC3 *end, const MATRIX3 *matrix,
    FIRECRACKER_SortedTrailActor *trail) {
    return FIRECRACKER_Emit__FP29FIRECRACKER_SortedTrailTroupePC4VEC3T1PC7MATRIX3P28FIRECRACKER_SortedTrailActor(
        &D_L01_003B5D2C[index], v, end, matrix, trail);
}
