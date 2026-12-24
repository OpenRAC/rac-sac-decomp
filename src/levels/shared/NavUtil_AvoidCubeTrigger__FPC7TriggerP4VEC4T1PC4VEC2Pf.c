/* NavUtil_AvoidCubeTrigger__FPC7TriggerP4VEC4T1PC4VEC2Pf -- 916 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steers around a box trigger: when the position lies in the box, it is moved
 * to the nearest edge and the unit horizontal direction toward the corner to
 * head for is written, with its former length when that is asked for. The
 * retail code has the same normalization in both branches of that test.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_033800.c.
 */

typedef struct VEC2 {
    float x;    /* 0x0 */
    float y;    /* 0x4 */
} VEC2;

typedef struct VEC4 {
    float x;    /* 0x0 */
    float y;    /* 0x4 */
    float z;    /* 0x8 */
    float w;    /* 0xC */
} VEC4;

typedef struct Trigger {
    char pad_00[4];
    VEC4 row[4];    /* 0x04 */
} Trigger;

extern float sqrtf(float x);
extern int TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(const Trigger *trigger, float *x, float *z);
extern void GU_NavigateAroundBox__FP4VEC2PC4VEC2N31fT1f(VEC2 *out, const VEC2 *from, const VEC2 *to, const VEC2 *center, const VEC2 *across, float halfAcross, const VEC2 *along, float halfAlong);

static __inline__ void Set2(VEC2 *v, float x, float y)
{
    v->x = x;
    v->y = y;
}

static __inline__ float Normalize2(VEC2 *v)
{
    float square = v->x * v->x + v->y * v->y;
    float length;
    float one = 1.0f;

    if (square < 9.5367431640625e-07f)
        return 0.0f;
    length = sqrtf(square);
    square = one / length;
    v->x = square * v->x;
    v->y = square * v->y;
    return length;
}

static __inline__ float NormalizeFlat(VEC4 *v)
{
    float square = v->x * v->x + v->z * v->z;
    float length;
    float one = 1.0f;

    if (square < 9.5367431640625e-07f)
        return 0.0f;
    length = sqrtf(square);
    square = one / length;
    v->x = square * v->x;
    v->z = square * v->z;
    return length;
}

void NavUtil_AvoidCubeTrigger__FPC7TriggerP4VEC4T1PC4VEC2Pf(const Trigger *trigger, VEC4 *dir, VEC4 *from, const VEC2 *to, float *length)
{
    VEC2 goal;
    VEC2 across;
    VEC2 along;
    VEC2 corner;
    VEC2 center;
    VEC2 start;
    int side;
    float halfAcross;
    float halfAlong;

    side = (unsigned char)TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(trigger, &from->x, &from->z);
    if (side != 0) {
        Set2(&goal, to->x, to->y);
        TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(trigger, &goal.x, &goal.y);
        if (side == 1 || side == 2) {
            Set2(&along, trigger->row[2].x, trigger->row[2].z);
            if (side == 1)
                Set2(&across, -trigger->row[0].x, -trigger->row[0].z);
            else
                Set2(&across, trigger->row[0].x, trigger->row[0].z);
        } else {
            Set2(&along, trigger->row[0].x, trigger->row[0].z);
            if (side == 5)
                Set2(&across, -trigger->row[2].x, -trigger->row[2].z);
            else
                Set2(&across, trigger->row[2].x, trigger->row[2].z);
        }
        halfAcross = Normalize2(&across);
        halfAlong = Normalize2(&along);
        Set2(&center, trigger->row[3].x, trigger->row[3].z);
        Set2(&start, from->x, from->z);
        GU_NavigateAroundBox__FP4VEC2PC4VEC2N31fT1f(&corner, &start, &goal, &center, &across, halfAcross, &along, halfAlong);
        dir->x = corner.x - from->x;
        dir->z = corner.y - from->z;
        if (length != 0)
            *length = NormalizeFlat(dir);
        else
            NormalizeFlat(dir);
        dir->y = 0.0f;
    }
}
