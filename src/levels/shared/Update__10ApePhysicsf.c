/* Update__10ApePhysicsf -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the physics system, when there is one.
 */

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void *func;
} VMethod;

typedef struct ApePhysicsSystem {
    const VMethod *vtable;          /* 0x00 */
} ApePhysicsSystem;

extern ApePhysicsSystem *_10ApePhysics$m_physicsSystem;

void Update__10ApePhysicsf(float dt)
{
    ApePhysicsSystem *system = _10ApePhysics$m_physicsSystem;

    if (system != 0) {
        const VMethod *method = &system->vtable[3];

        ((void (*)(void *, float))method->func)((char *)system + method->delta, dt);
    }
}
