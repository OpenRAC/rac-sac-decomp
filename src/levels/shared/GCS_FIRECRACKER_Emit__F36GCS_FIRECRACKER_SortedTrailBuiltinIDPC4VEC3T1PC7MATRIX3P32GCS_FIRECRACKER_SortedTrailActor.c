/* GCS_FIRECRACKER_Emit__F36GCS_FIRECRACKER_SortedTrailBuiltinIDPC4VEC3T1PC7MATRIX3P32GCS_FIRECRACKER_SortedTrailActor -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one actor of the troupe with the given index, and returns it.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0F0178.c.
 */

struct VEC3;
struct MATRIX3;
struct GCS_FIRECRACKER_SortedTrailActor;

typedef struct { unsigned char bytes[52]; } Entry;
extern Entry D_L24_003A58FC[];
extern struct GCS_FIRECRACKER_SortedTrailActor *GCS_FIRECRACKER_Emit__FP33GCS_FIRECRACKER_SortedTrailTroupePC4VEC3T1PC7MATRIX3P32GCS_FIRECRACKER_SortedTrailActor(
    Entry *troupe, const struct VEC3 *start, const struct VEC3 *end, const struct MATRIX3 *matrix, struct GCS_FIRECRACKER_SortedTrailActor *actor);

struct GCS_FIRECRACKER_SortedTrailActor *GCS_FIRECRACKER_Emit__F36GCS_FIRECRACKER_SortedTrailBuiltinIDPC4VEC3T1PC7MATRIX3P32GCS_FIRECRACKER_SortedTrailActor(
    unsigned int index, const struct VEC3 *start, const struct VEC3 *end, const struct MATRIX3 *matrix, struct GCS_FIRECRACKER_SortedTrailActor *actor)
{
    return GCS_FIRECRACKER_Emit__FP33GCS_FIRECRACKER_SortedTrailTroupePC4VEC3T1PC7MATRIX3P32GCS_FIRECRACKER_SortedTrailActor(
        &D_L24_003A58FC[index], start, end, matrix, actor);
}
