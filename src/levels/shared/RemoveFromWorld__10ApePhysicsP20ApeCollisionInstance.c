/* RemoveFromWorld__10ApePhysicsP20ApeCollisionInstance -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes a collision instance from the world of the shared physics system
 * when a physics system is present.
 *
 * Adapted from rac-sac-decomp src/levels/shared/RemoveFromWorld__10ApePhysicsP14ApePhysicsInst.c.
 */

struct ApeCollisionInstance;
struct ApePhysicsSystem;

struct ApePhysicsVTable {
    char pad_00[0x58];
    short removeFromWorldOffset;    /* 0x58: object adjustment */
    char pad_5A[2];
    void (*removeFromWorld)(void *self, struct ApeCollisionInstance *inst);    /* 0x5C */
};

struct ApePhysicsSystem {
    struct ApePhysicsVTable *vtable;    /* 0x00 */
};

extern struct ApePhysicsSystem *_10ApePhysics$m_physicsSystem;

void RemoveFromWorld__10ApePhysicsP20ApeCollisionInstance(struct ApeCollisionInstance *inst)
{
    struct ApePhysicsSystem *system = _10ApePhysics$m_physicsSystem;

    if (system != 0) {
        system->vtable->removeFromWorld((char *)system + system->vtable->removeFromWorldOffset, inst);
    }
}
