/* EmitLasers__10LaserSweepPC4VEC3PC4VEC2f -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires two laser bolts along a horizontal direction, each with its own forward and
 * vertical speed, from where they are after the given time.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;

struct LaserSweep;

/* Forward and vertical speed of each bolt. */
extern const VEC2 D_L30_00299630[2];
extern char D_L30_0039FF08[];               /* the bolts of the boss */

extern void LASERBOLT_Emit__FP16LASERBOLT_TroupePC4VEC3T1Ui(void *troupe, const VEC3 *pos, const VEC3 *velocity, unsigned int flags);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *v, float k)
{
    out->x = base->x + v->x * k;
    out->y = base->y + v->y * k;
    out->z = base->z + v->z * k;
}

void EmitLasers__10LaserSweepPC4VEC3PC4VEC2f(struct LaserSweep *self, const VEC3 *origin, const VEC2 *dir, float time)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        const VEC2 *speed = &D_L30_00299630[i];
        VEC3 velocity;
        VEC3 pos;

        velocity.x = speed->x * dir->x;
        velocity.z = speed->x * dir->y;
        velocity.y = speed->y;
        AddScaled(&pos, origin, &velocity, time);
        LASERBOLT_Emit__FP16LASERBOLT_TroupePC4VEC3T1Ui(D_L30_0039FF08, &pos, &velocity, 0);
    }
}
