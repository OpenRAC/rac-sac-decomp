/* PreUpdate__17ApePointMassPointf -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pre-update step for a point mass: when the time step is positive, clears
 * the point's vector and runs the gravity, momentum and physics steps.
 */

typedef unsigned int AVec3 __attribute__((mode(TI)));

typedef struct ApePointMassPoint {
    char pad_00[0x10];          /* 0x00 */
    AVec3 vec;                  /* 0x10 */
} ApePointMassPoint;

extern const AVec3 _10AVec3Const$ZERO;
extern void DoGravity__17ApePointMassPointf(ApePointMassPoint *self, float dt);
extern void DoMomentum__17ApePointMassPointf(ApePointMassPoint *self, float dt);
extern void DoPhysics__17ApePointMassPointf(ApePointMassPoint *self, float dt);

void PreUpdate__17ApePointMassPointf(ApePointMassPoint *self, float dt)
{
    if (dt > 0.0f) {
        self->vec = _10AVec3Const$ZERO;
        DoGravity__17ApePointMassPointf(self, dt);
        DoMomentum__17ApePointMassPointf(self, dt);
        DoPhysics__17ApePointMassPointf(self, dt);
    }
}
