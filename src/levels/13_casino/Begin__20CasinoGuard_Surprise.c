/* Begin__20CasinoGuard_Surprise -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the surprise animation, copies the heading of the guard to its data, asks
 * for the camera to focus on the guard, keeps the answer and changes the controller
 * context.
 */

typedef struct VEC4 {
    float x;            /* 0x00 */
    float y;            /* 0x04 */
    float z;            /* 0x08 */
    float w;            /* 0x0C */
} VEC4;

typedef struct GuardData {
    char pad_00[0x58];
    VEC4 cur;           /* 0x58 */
    char pad_68[0x70];
    unsigned char camFocused; /* 0xD8 */
} GuardData;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 dir;           /* 0x20 */
    char pad_30[0x28];
    GuardData *data;    /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;         /* 0x10 */
} StateMachine;

typedef struct CasinoGuard_Surprise {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
} CasinoGuard_Surprise;

extern void Begin__13BasicPlayAnim(CasinoGuard_Surprise *self);
extern int Level05CasinoController_SetCamFocusMoby__FP4Moby(Moby *moby);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void Begin__20CasinoGuard_Surprise(CasinoGuard_Surprise *self)
{
    Moby *moby;
    GuardData *data;

    Begin__13BasicPlayAnim(self);
    moby = self->machine->moby;
    data = moby->data;
    Copy4(&data->cur, &moby->dir);
    data->camFocused = Level05CasinoController_SetCamFocusMoby__FP4Moby(moby);
    CONTROLLER_SetActiveContext__FUi(0x1000);
}
