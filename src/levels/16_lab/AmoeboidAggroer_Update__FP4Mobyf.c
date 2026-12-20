/* AmoeboidAggroer_Update__FP4Mobyf -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the target position lies inside the aggroer's trigger, alerts the
 * aggroer's linked moby to the target position.
 */

struct Moby;

extern void *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern void Alert_SetAlerted__FP4MobyPC4VEC3(struct Moby *moby, const void *point);

/* struct AmoeboidAggroerData: 0x00 = trigger, 0x04 = alerted moby. */
struct AmoeboidAggroerData {
    void *trigger;                          /* 0x00 */
    struct Moby *alertMoby;                 /* 0x04 */
};

/* struct Moby: 0x54 = aggroer data. */
struct Moby {
    unsigned char pad_00[0x54];
    struct AmoeboidAggroerData *data;       /* 0x54 */
};

void AmoeboidAggroer_Update__FP4Mobyf(struct Moby *moby, float elapsed)
{
    struct AmoeboidAggroerData *data = moby->data;
    void *point = ENEMYTARGET_GetTargetPos__FUi(0);

    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(data->trigger, point)) {
        point = ENEMYTARGET_GetTargetPos__FUi(0);
        Alert_SetAlerted__FP4MobyPC4VEC3(data->alertMoby, point);
    }
}
