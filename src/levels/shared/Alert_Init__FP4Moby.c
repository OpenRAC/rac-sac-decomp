/* Alert_Init__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the alert. Fails without an area, or when the hiding places
 * are linked to a moby of another type than the expected one.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;             /* 0x30 */
} MobyType;

typedef struct Alert_Params {
    struct Trigger *area;        /* 0x00 */
    struct Moby *hidingPlaces;   /* 0x04 */
    unsigned char drawDistance;  /* 0x08 */
} Alert_Params;

typedef struct Alert_State {
    int timer;                   /* 0x00 */
    char pad_04[0x0C];
    unsigned char active;        /* 0x10 */
} Alert_State;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;              /* 0x40 */
    char pad_44[0x10];
    Alert_Params *params;        /* 0x54 */
    Alert_State *state;          /* 0x58 */
    char pad_5C[0x1A];
    unsigned char drawDistance;  /* 0x76 */
} Moby;

int Alert_Init__FP4Moby(Moby *self)
{
    Alert_Params *params = self->params;
    Alert_State *state = self->state;

    if (params->area == 0)
        return 0;
    if (params->hidingPlaces != 0 && params->hidingPlaces->type->id != 0x7B40D552)
        return 0;

    state->active = 0;
    state->timer = -1;
    self->drawDistance = params->drawDistance;
    return 1;
}
