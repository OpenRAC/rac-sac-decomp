/* PostAnimCallback__15Lvl01TankAttackP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires the tank's line-of-sight projectile and then renders its muzzle flash
 * at the attack record's flash and position fields.
 */

extern void PostAnimCallback__17FireProjectileLOSP4Moby(void *object);
extern void MuzzleFlash_Render__FPC11MuzzleFlashPC4VEC3PC17MuzzleFlashParams(void *flash, void *pos, void *params);
extern char D_L01_002AC898[];

struct TankAttackRec {
    unsigned char reserved_0[0xC];
    unsigned char *field_c;
};

struct TankAttackObject {
    unsigned char reserved_0[0x4];
    struct TankAttackRec *field_4;
};

void PostAnimCallback__15Lvl01TankAttackP4Moby(struct TankAttackObject *object)
{
    unsigned char *s;

    s = object->field_4->field_c;
    PostAnimCallback__17FireProjectileLOSP4Moby(object);
    MuzzleFlash_Render__FPC11MuzzleFlashPC4VEC3PC17MuzzleFlashParams(s + 0x18, s + 0x4, D_L01_002AC898);
}
