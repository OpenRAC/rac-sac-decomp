/* UberDoor_GetOpenPos__FP4MobyP4VEC3 -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the position of the open door: that of its target if it has one, else the
 * closed position moved along the door by its travel.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct UberDoorTarget {
    char pad_00[0x10];
    VEC3 position;                  /* 0x10 */
} UberDoorTarget;

typedef struct UberDoorLink {
    char pad_00[4];
    UberDoorTarget *target;         /* 0x04 */
} UberDoorLink;

typedef struct UberDoorParams {
    UberDoorLink *open;             /* 0x00 */
} UberDoorParams;

typedef struct UberDoorConfig {
    char pad_00[4];
    float travel;                   /* 0x04 */
} UberDoorConfig;

typedef struct UberDoorState {
    char pad_00[8];
    UberDoorConfig *config;         /* 0x08 */
    VEC3 closedPosition;            /* 0x0C */
} UberDoorState;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 direction;                 /* 0x10 */
    char pad_1C[0x38];
    UberDoorParams *params;         /* 0x54 */
    UberDoorState *state;           /* 0x58 */
} Moby;

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

void UberDoor_GetOpenPos__FP4MobyP4VEC3(Moby *self, VEC3 *position)
{
    UberDoorParams *params = self->params;
    UberDoorState *state = self->state;

    if (params->open != 0)
        CopyVector(position, &params->open->target->position);
    else
        AddScaled(position, &state->closedPosition, &self->direction, state->config->travel);
}
