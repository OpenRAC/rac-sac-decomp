/* RemoveFromWorld__20ApeCollisionInstance -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unregisters the collision instance from the physics world when it is
 * there, then marks it as out of the world.
 */

struct ApeCollisionInstance {
    char pad_00[0x68];
    unsigned char inWorld;       /* 0x68 */
};

extern void RemoveFromWorld__10ApePhysicsP20ApeCollisionInstance(
    struct ApeCollisionInstance *instance);

void RemoveFromWorld__20ApeCollisionInstance(struct ApeCollisionInstance *self)
{
    if (self->inWorld) {
        RemoveFromWorld__10ApePhysicsP20ApeCollisionInstance(self);
    }
    self->inWorld = 0;
}
