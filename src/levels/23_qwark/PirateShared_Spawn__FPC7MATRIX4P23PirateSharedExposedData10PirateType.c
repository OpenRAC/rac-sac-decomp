/* PirateShared_Spawn__FPC7MATRIX4P23PirateSharedExposedData10PirateType -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a pirate of the given type at a matrix; type -1 picks one of the
 * three types at random.
 */

struct MATRIX4;
struct Moby;
struct PirateSharedExposedData;

typedef struct PirateTypeEntry {
    struct Moby *(*spawn)(const struct MATRIX4 *mtx, struct PirateSharedExposedData *exposed);
    int field_04;
} PirateTypeEntry;

extern PirateTypeEntry D_L23_00244B68[];
extern int rand(void);

struct Moby *PirateShared_Spawn__FPC7MATRIX4P23PirateSharedExposedData10PirateType(
    const struct MATRIX4 *mtx, struct PirateSharedExposedData *exposed, int type)
{
    if (type == -1) {
        type = rand() % 3;
    }
    return D_L23_00244B68[type].spawn(mtx, exposed);
}
