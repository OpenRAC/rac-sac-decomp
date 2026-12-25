/* DamHydro_DrawElectricity__FP4Moby -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes both ends of the hydro electric arc, lifts them by the height
 * of the arc kind and updates the effect.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby Moby;

typedef struct DamHydroParams {
    Moby *target;               /* 0x00 */
} DamHydroParams;

typedef struct DamHydroState {
    struct Electric_Data *electric; /* 0x00 */
    VEC3 start;                 /* 0x04 */
    VEC3 end;                   /* 0x10 */
} DamHydroState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x46 - 0x3C];
    unsigned char phase;        /* 0x46 */
    char pad_47[0x54 - 0x47];
    DamHydroParams *params;     /* 0x54 */
    DamHydroState *state;       /* 0x58 */
};

extern VEC3 *VehicleObstacle_GetRenderPos__FP4Moby(Moby *moby);
extern void Electric_Update__FP13Electric_Data(struct Electric_Data *data);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void DamHydro_DrawElectricity__FP4Moby(Moby *self)
{
    DamHydroParams *params = self->params;
    DamHydroState *state = self->state;
    VEC3 target;

    Copy(&target, VehicleObstacle_GetRenderPos__FP4Moby(params->target));
    Copy(&state->start, &self->pos);
    Copy(&state->end, &target);
    if (self->phase == 1) {
        state->start.y += 1.9f;
        state->end.y += 1.9f;
    } else {
        state->start.y += 0.2f;
        state->end.y += 0.2f;
    }
    Electric_Update__FP13Electric_Data(state->electric);
}
