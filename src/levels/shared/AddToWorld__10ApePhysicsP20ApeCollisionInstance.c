/* AddToWorld__10ApePhysicsP20ApeCollisionInstance -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a collision instance to the world of the shared physics system
 * when a physics system is present.
 *
 * Adapted from rac-sac-decomp src/levels/shared/RemoveFromWorld__10ApePhysicsP14ApePhysicsInst.c.
 */

struct ApeCollisionInstance;
struct ApePhysicsSystem;

struct ApePhysicsVTable {
    char pad_00[0x50];
    short addToWorldOffset;    /* 0x50: object adjustment */
    char pad_52[2];
    void (*addToWorld)(void *self, struct ApeCollisionInstance *inst);    /* 0x54 */
};

struct ApePhysicsSystem {
    struct ApePhysicsVTable *vtable;    /* 0x00 */
};

extern struct ApePhysicsSystem *_10ApePhysics$m_physicsSystem;

void AddToWorld__10ApePhysicsP20ApeCollisionInstance(struct ApeCollisionInstance *inst)
{
    struct ApePhysicsSystem *system = _10ApePhysics$m_physicsSystem;

    if (system != 0) {
        system->vtable->addToWorld((char *)system + system->vtable->addToWorldOffset, inst);
    }
}
