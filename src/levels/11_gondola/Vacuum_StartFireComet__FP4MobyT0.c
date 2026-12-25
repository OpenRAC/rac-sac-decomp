/* Vacuum_StartFireComet__FP4MobyT0 -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires the given comet from the vacuum: uses up one round, starts the shot
 * timers and puts the vacuum into its firing mode.
 */

struct Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                        /* 0x30 */
} MobyType;

typedef struct VacuumState {
    char pad_00[8];
    struct Moby *comet;                     /* 0x008 */
    float unk_0C;
    float unk_10;
    char pad_14[0x10];
    int unk_24;
    char pad_28[0x32C];
    unsigned char unk_354;
} VacuumState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    unsigned char form;
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    VacuumState *state;                     /* 0x58 */
} Moby;

typedef struct GadgetData {
    char pad_00[0x60];
    unsigned int ammo;                      /* 0x60 */
} GadgetData;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);

void Vacuum_StartFireComet__FP4MobyT0(Moby *self, Moby *comet)
{
    if (self->type->id == 0x22F1B404) {
        VacuumState *state = self->state;
        GadgetData *data = GADGET_GetData__FUi(0x14);

        state->comet = comet;
        data->ammo--;
        state->unk_0C = 30.0f;
        self->phase = 2;
        state->unk_10 = 7.0f;
        state->unk_354 = 1;
        self->mode = 12;
        if (data->ammo == 0)
            state->unk_24 = 0;
    }
}
