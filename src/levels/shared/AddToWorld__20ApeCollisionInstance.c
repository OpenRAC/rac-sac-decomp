/* AddToWorld__20ApeCollisionInstance -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the collision instance with the physics world unless it is
 * already there, then marks it as in the world.
 */

struct ApeCollisionInstance {
    char pad_00[0x68];
    unsigned char inWorld;       /* 0x68 */
};

extern void AddToWorld__10ApePhysicsP20ApeCollisionInstance(
    struct ApeCollisionInstance *instance);

void AddToWorld__20ApeCollisionInstance(struct ApeCollisionInstance *self)
{
    if (!self->inWorld) {
        AddToWorld__10ApePhysicsP20ApeCollisionInstance(self);
    }
    self->inWorld = 1;
}
