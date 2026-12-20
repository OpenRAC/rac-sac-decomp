/* GU_ShouldUpdate__FP4MobyP7Trigger -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * With no trigger the moby always updates; otherwise it updates only while
 * the current game target position is inside the trigger.
 */

struct Moby;
struct Trigger;

typedef struct {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

extern void GAMETARGET_GetTargetPos__FP4VEC3(VEC3 *pos);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const VEC3 *point);

int GU_ShouldUpdate__FP4MobyP7Trigger(struct Moby *self, struct Trigger *trigger)
{
    VEC3 pos;

    if (trigger == 0) {
        return 1;
    }
    GAMETARGET_GetTargetPos__FP4VEC3(&pos);
    return TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(trigger, &pos);
}
