/* ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a point taken from a 100-byte-stride table entry against a trigger volume.
 */

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern char D_L01_0031AB8C[];

int ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(unsigned int index, const void *trigger)
{
    return TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(trigger, D_L01_0031AB8C + index * 100);
}
