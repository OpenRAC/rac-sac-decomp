/* VehicleEnemy_RemoveFromGrid__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes both grid entries of an enemy vehicle out of the collision grid.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
struct Moby;

/* Entry of a moby in the collision grid. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                         /* 0x0E */
    char pad_0F;
    struct Moby *moby;                          /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct VehicleEnemy {
    char pad_00[0x2C];
    float speed;                                /* 0x2C */
    float friction;                             /* 0x30 */
    VEC3 impulse;                               /* 0x34 */
    char pad_40[0x20];
    WorldGridTransientLink links[2];            /* 0x60 */
} VehicleEnemy;

extern void VehicleEnemy_pointerCleanUp__FPP12VehicleEnemyP4Moby(VehicleEnemy **enemy, struct Moby *moby);

/* Takes the entry out of its grid cell. */
static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

void VehicleEnemy_RemoveFromGrid__FP4Moby(struct Moby *moby)
{
    VehicleEnemy *enemy;

    VehicleEnemy_pointerCleanUp__FPP12VehicleEnemyP4Moby(&enemy, moby);
    Unlink(&enemy->links[0]);
    Unlink(&enemy->links[1]);
}
