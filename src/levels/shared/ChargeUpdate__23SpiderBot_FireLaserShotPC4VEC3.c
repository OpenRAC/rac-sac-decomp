/* ChargeUpdate__23SpiderBot_FireLaserShotPC4VEC3 -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits streaks around the muzzle while the laser charges.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SpiderBot_FireLaserShot SpiderBot_FireLaserShot;

typedef struct STREAK_SphereEmitter {
    VEC3 center;                    /* 0x00 */
} STREAK_SphereEmitter;

extern const int D_L03_00295118;
extern STREAK_SphereEmitter D_L03_00295150;

extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int bank, const STREAK_SphereEmitter *emitter, int count, float first, float step);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void ChargeUpdate__23SpiderBot_FireLaserShotPC4VEC3(SpiderBot_FireLaserShot *self, const VEC3 *position)
{
    Copy(&D_L03_00295150.center, position);
    EmitParticles__FiPC20STREAK_SphereEmitteriff(D_L03_00295118, &D_L03_00295150, 5, 0.0f, 0.0f);
}
