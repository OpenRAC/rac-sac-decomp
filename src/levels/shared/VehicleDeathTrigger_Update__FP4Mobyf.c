/* VehicleDeathTrigger_Update__FP4Mobyf -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops the player vehicle to its death when it is below the height limit or on
 * the deadly side of the trigger volumes, unless it is inside the safe volumes.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

struct TriggerCollection;

typedef struct VehicleDeathTriggerParams {
    struct TriggerCollection *triggers;     /* 0x00 */
    struct TriggerCollection *safe;         /* 0x04 */
    unsigned char killInside;               /* 0x08 */
    float height;                           /* 0x0C */
} VehicleDeathTriggerParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    VehicleDeathTriggerParams *params;      /* 0x54 */
} Moby;

extern Moby *g_cvPMoby;
extern void *TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(const struct TriggerCollection *triggers, const VEC3 *point);
extern void ClankVehicle_FallToDeath__Fv(void);

void VehicleDeathTrigger_Update__FP4Mobyf(Moby *self, float dt)
{
    VehicleDeathTriggerParams *params = self->params;
    const VEC3 *pos = &g_cvPMoby->pos;

    if (params->safe != 0 && TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(params->safe, pos))
        return;
    if (pos->y < params->height && self->phase == 0)
        ClankVehicle_FallToDeath__Fv();
    if (params->triggers != 0 && self->phase == 0) {
        void *inside = TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(params->triggers, pos);

        if (((inside && params->killInside) || (!inside && !params->killInside)) && self->mode == 0)
            ClankVehicle_FallToDeath__Fv();
    }
    if (self->phase != 0)
        self->phase = 0;
}
