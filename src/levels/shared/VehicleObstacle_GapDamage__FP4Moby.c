/* VehicleObstacle_GapDamage__FP4Moby -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every moby inside the trigger of a gap, more strongly where it is also
 * inside the second trigger.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby Moby;

typedef struct Trigger {
    char pad_00[0x8C];
} Trigger;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *moby, float damage, int type, int strength, const VEC3 *pos,
        const VEC3 *dir, Moby *source);     /* 0x20 */
} MobyType;

typedef struct ObstacleState {
    char pad_00[0x9C];
    Trigger strongTrigger;                  /* 0x09C */
    Trigger trigger;                        /* 0x128 */
} ObstacleState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x14];
    ObstacleState *state;                   /* 0x58 */
};

extern void TRIGGER_GetAABB__FPC7TriggerP4VEC3T1(const Trigger *trigger, VEC3 *lower, VEC3 *upper);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern int MOBYCOLL_FindMobysInAABB_LowerUpper__FPP4MobyiPC4VEC3T2iii(Moby **found, int max,
    const VEC3 *lower, const VEC3 *upper, int unk_4, int unk_5, int unk_6);

void VehicleObstacle_GapDamage__FP4Moby(Moby *moby)
{
    ObstacleState *state = moby->state;
    Moby *found[5];
    VEC3 lower;
    VEC3 upper;
    int count;
    int i;

    TRIGGER_GetAABB__FPC7TriggerP4VEC3T1(&state->trigger, &lower, &upper);
    count = MOBYCOLL_FindMobysInAABB_LowerUpper__FPP4MobyiPC4VEC3T2iii(found, 5, &lower, &upper,
        0x29, 1, 0x800A);
    for (i = 0; i < count; i++) {
        Moby *other = found[i];

        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(&state->trigger, &other->pos)) {
            int strength = 0;

            if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(&state->strongTrigger, &other->pos)) {
                strength = 3;
            }
            if (other->type != 0 && other->type->damage != 0) {
                other->type->damage(other, 25.0f, 8, strength, &moby->pos, 0, moby);
            }
        }
    }
}
