/* Navigate_GetTarget__FP8NavigateP4VEC3PC4VEC4 -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the navigation interface for a flat target seeded from the given point and,
 * when it answers, puts the height of the position in the target.
 */

typedef struct VEC2 {
    float x;
    float z;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

struct Navigate;

typedef struct NavigateVTable {
    char pad_00[0x10];
    int (*getTarget)(struct Navigate *self, VEC2 *target, const VEC4 *pos); /* 0x10 */
} NavigateVTable;

typedef struct Navigate {
    char pad_00[0x28];
    const NavigateVTable *vtable; /* 0x28 */
} Navigate;

int Navigate_GetTarget__FP8NavigateP4VEC3PC4VEC4(Navigate *self, VEC3 *target, const VEC4 *pos)
{
    const NavigateVTable *vtable = self->vtable;

    if (vtable->getTarget != 0) {
        VEC2 flat;

        flat.x = target->x;
        flat.z = target->z;
        if (vtable->getTarget(self, &flat, pos)) {
            target->y = pos->y;
            return 1;
        }
    }
    return 0;
}
