/* Alert_IsHeroConcealed__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the hero stands in one of the alert's hiding places.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Alert_Params {
    struct Trigger *area;        /* 0x00 */
    struct Moby *hidingPlaces;   /* 0x04 */
} Alert_Params;

typedef struct Moby {
    char pad_00[0x54];
    Alert_Params *params;        /* 0x54 */
} Moby;

extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(const Moby *triggers,
                                                               const VEC3 *pos);

int Alert_IsHeroConcealed__FP4Moby(Moby *self)
{
    Alert_Params *params = self->params;

    if (params->hidingPlaces != 0 &&
        TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(params->hidingPlaces,
                                                            ENEMYTARGET_GetTargetPos__FUi(0)))
        return 1;
    return 0;
}
