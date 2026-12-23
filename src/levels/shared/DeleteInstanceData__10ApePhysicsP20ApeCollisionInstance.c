/* DeleteInstanceData__10ApePhysicsP20ApeCollisionInstance -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the shared physics system delete the data of a collision instance
 * when a physics system is present.
 *
 * Adapted from rac-sac-decomp src/levels/shared/RemoveFromWorld__10ApePhysicsP14ApePhysicsInst.c.
 */

struct ApeCollisionInstance;
struct ApePhysicsSystem;

struct ApePhysicsVTable {
    char pad_00[0x60];
    short deleteDataOffset;    /* 0x60: object adjustment */
    char pad_62[2];
    void (*deleteData)(void *self, struct ApeCollisionInstance *inst);    /* 0x64 */
};

struct ApePhysicsSystem {
    struct ApePhysicsVTable *vtable;    /* 0x00 */
};

extern struct ApePhysicsSystem *_10ApePhysics$m_physicsSystem;

void DeleteInstanceData__10ApePhysicsP20ApeCollisionInstance(struct ApeCollisionInstance *inst)
{
    struct ApePhysicsSystem *system = _10ApePhysics$m_physicsSystem;

    if (system != 0) {
        system->vtable->deleteData((char *)system + system->vtable->deleteDataOffset, inst);
    }
}
