/* Navigate_GetCollisionMotionBound__FP4VEC3T0PC4MobyPC8NavigatePC5Curve -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the box in which a navigating object can move. It takes the bounds
 * of the trigger of the navigation, extends them by every point of an optional
 * curve, and widens them on all sides by the distance between the object
 * position and its collision centre. Returns 0 when there is no trigger or no
 * collision centre is found, otherwise 1.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0315C0.c.
 */

typedef struct {
    char pad_00[4];
    float (*points_04)[4];
    char pad_08[0xC];
    unsigned short count_14;
} Curve;

typedef struct {
    char pad_00[0x10];
    void *trigger_10;
} Navigate;

typedef struct {
    char pad_00[0x30];
    float pos[3];
} Moby;

extern float sqrtf(float x);
extern int MOBY_GetCollisionCenter__FP4VEC3PC4Moby(float *out, const void *moby);
extern void TRIGGER_GetAABB__FPC7TriggerP4VEC3T1(const void *trigger, float *min, float *max);
extern void MergeAABBWithPoint__FP4VEC3T0PC4VEC3(float *minimum, float *maximum, const float *point);

static __inline__ void Subtract(float *d, const float *s)
{
    d[0] -= s[0];
    d[1] -= s[1];
    d[2] -= s[2];
}

int Navigate_GetCollisionMotionBound__FP4VEC3T0PC4MobyPC8NavigatePC5Curve(float *min, float *max, const Moby *moby, const Navigate *self, const Curve *curve)
{
    float center[3];
    float distance;
    unsigned int i;

    if (self->trigger_10 == 0)
        return 0;
    if (MOBY_GetCollisionCenter__FP4VEC3PC4Moby(center, moby) == 0)
        return 0;
    Subtract(center, moby->pos);
    distance = sqrtf(center[0] * center[0] + center[1] * center[1] + center[2] * center[2]);
    TRIGGER_GetAABB__FPC7TriggerP4VEC3T1(self->trigger_10, min, max);
    if (curve != 0) {
        for (i = 0; i < curve->count_14; i++) {
            MergeAABBWithPoint__FP4VEC3T0PC4VEC3(min, max, curve->points_04[i]);
        }
    }
    min[0] -= distance;
    min[1] -= distance;
    min[2] -= distance;
    max[0] += distance;
    max[1] += distance;
    max[2] += distance;
    return 1;
}
