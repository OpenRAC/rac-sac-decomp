/* CanActivate__16PirateGoToTarget -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the target position of the pirate's enemy target lies
 * inside the trigger collection of the owning moby.
 */

struct PirateGoToTargetData {
    unsigned char pad_00[0x28];
    void *triggers;                                       /* 0x28 */
    unsigned char pad_2C[0x34 - 0x2C];
    unsigned int targetId;                                /* 0x34 */
};

extern void *ENEMYTARGET_GetTargetPos__FUi(unsigned int id);
extern int TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(void *triggers, void *pos);

int CanActivate__16PirateGoToTarget(void *self)
{
    char *owner = *(char **)((char *)self + 0x4);
    struct PirateGoToTargetData *data = *(struct PirateGoToTargetData **)(*(char **)(owner + 0x10) + 0x58);
    void *pos;

    pos = ENEMYTARGET_GetTargetPos__FUi(data->targetId);
    return TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(data->triggers, pos) != 0;
}
