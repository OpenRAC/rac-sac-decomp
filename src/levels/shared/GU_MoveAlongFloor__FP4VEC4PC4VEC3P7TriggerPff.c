/* GU_MoveAlongFloor__FP4VEC4PC4VEC3P7TriggerPff -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tentatively moves a four-float position by a delta, lets the trigger clamp
 * the new position when a trigger is given, then clamps it to the floor. On
 * failure the old position is restored and 1 is returned; otherwise 0 or 2
 * depending on the trigger's answer.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0145D0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

struct Trigger;

extern int TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(const struct Trigger *trigger, Vec3 *point);
extern int GU_ClampToFloor__FP4VEC3fPfb(Vec3 *pos, float f, float *arg, int b);

int GU_MoveAlongFloor__FP4VEC4PC4VEC3P7TriggerPff(Vec4 *pos, const Vec3 *delta, const struct Trigger *checker, float *arg, float f)
{
    Vec4 old;
    unsigned char ok;
    int ret;

    ok = 1;
    old.x = pos->x;
    old.y = pos->y;
    old.z = pos->z;
    old.w = pos->w;
    pos->x = old.x + delta->x;
    pos->y = old.y + delta->y;
    pos->z = old.z + delta->z;
    if (checker != 0)
        ok = TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(checker, (Vec3 *)pos);
    if ((unsigned char)GU_ClampToFloor__FP4VEC3fPfb((Vec3 *)pos, f, arg, 1) == 0) {
        pos->x = old.x;
        pos->y = old.y;
        pos->z = old.z;
        pos->w = old.w;
        return 1;
    }
    ret = 2;
    if (ok != 0)
        ret = 0;
    return ret;
}
