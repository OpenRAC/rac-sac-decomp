/* VehicleFormation_Activate__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a formation the active one: starts its timer, moves it to its first phase and
 * clears one flag.
 */

typedef struct FormationParams {
    struct Moby *next;              /* 0x00 */
    float duration;                 /* 0x04 */
    char pad_08[5];
    unsigned char formation;        /* 0x0D */
} FormationParams;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    FormationParams *params;        /* 0x54 */
    char pad_58[0xC];
    int flags;                      /* 0x64 */
    char pad_68[0x8];
    float timer;                    /* 0x70 */
} Moby;

extern Moby *D_L08_001F06C8;

void VehicleFormation_Activate__FP4Moby(Moby *self)
{
    FormationParams *params = self->params;

    self->timer = params->duration;
    self->phase = 1;
    self->flags &= ~0x10;
    D_L08_001F06C8 = self;
}
