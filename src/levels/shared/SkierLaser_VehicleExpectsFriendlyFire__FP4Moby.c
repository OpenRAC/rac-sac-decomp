/* SkierLaser_VehicleExpectsFriendlyFire__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the vehicle enemy that belongs to the object whether it expects fire
 * from its own side; false without such an enemy.
 */

typedef struct Moby Moby;
typedef struct VehicleFormationEnemy VehicleFormationEnemy;

typedef struct VirtualMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*function)(void *self);    /* 0x04 */
} VirtualMethod;

struct VehicleFormationEnemy {
    char pad_00[0x90];
    const VirtualMethod *vtable;    /* 0x90 */
};

extern VehicleFormationEnemy *VehicleFormation_GetVehicleFormationEnemy__FP4Moby(Moby *moby);

int SkierLaser_VehicleExpectsFriendlyFire__FP4Moby(Moby *self)
{
    VehicleFormationEnemy *enemy = VehicleFormation_GetVehicleFormationEnemy__FP4Moby(self);

    return enemy != 0 && enemy->vtable[3].function((char *)enemy + enemy->vtable[3].delta);
}
