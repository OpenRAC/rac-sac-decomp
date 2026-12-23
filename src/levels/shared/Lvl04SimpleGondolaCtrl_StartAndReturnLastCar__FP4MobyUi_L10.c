/* Lvl04SimpleGondolaCtrl_StartAndReturnLastCar__FP4MobyUi -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the gondola controller: spawns one car, or a linked pair, on every
 * curve it owns and returns the last car made.
 */

typedef struct Curve Curve;
typedef struct Trigger Trigger;
typedef struct Moby Moby;

typedef struct {
    Curve *curves[6];                /* 0x00 */
    void *windows;                   /* 0x18 */
    Trigger *trigger;                /* 0x1C */
    float unk_20;                    /* 0x20 */
    float unk_24;                    /* 0x24 */
    float interval;                  /* 0x28 */
    unsigned int unk_2C;             /* 0x2C */
    char pad_30[4];
    Trigger *unk_34;                 /* 0x34 */
    float unk_38;                    /* 0x38 */
    unsigned char paired;            /* 0x3C */
    unsigned char unk_3D;            /* 0x3D */
    unsigned char unk_3E;            /* 0x3E */
    unsigned char active;            /* 0x3F */
    Moby *unk_40;                    /* 0x40 */
} GondolaCtrlParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;              /* 0x45 */
    char pad_46[0xE];
    GondolaCtrlParams *params;       /* 0x54 */
    char pad_58[0xC];
    int flags;                       /* 0x64 */
    char pad_68[8];
    float timer;                     /* 0x70 */
    char pad_74[0xC];
};

extern Moby *Lvl04Gondola_SpawnAutonomous__FP5CurveffbP4MobyUiT3UiP7TriggerfT3T4(
    Curve *curve, float a, float b, int c, Moby *previous, unsigned int d, int e,
    unsigned int f, Trigger *trigger, float g, int h, Moby *i);

Moby *Lvl04SimpleGondolaCtrl_StartAndReturnLastCar__FP4MobyUi(Moby *self, unsigned int index)
{
    GondolaCtrlParams *p = self->params;
    Moby *car = 0;
    unsigned int i;

    p->active = 0;
    self->timer = 0.0f;
    for (i = 0; i < 6; i++) {
        if (p->curves[i] != 0) {
            if (p->paired) {
                car = Lvl04Gondola_SpawnAutonomous__FP5CurveffbP4MobyUiT3UiP7TriggerfT3T4(
                    p->curves[i], p->unk_20, p->unk_24, p->unk_3D != 0, 0, p->unk_2C, p->unk_3E != 0,
                    1, p->unk_34, p->unk_38, 0, p->unk_40);
                car = Lvl04Gondola_SpawnAutonomous__FP5CurveffbP4MobyUiT3UiP7TriggerfT3T4(
                    p->curves[i], p->unk_20, p->unk_24, p->unk_3D != 0, car, p->unk_2C, p->unk_3E != 0,
                    1, p->unk_34, p->unk_38, index == i, p->unk_40);
            } else {
                car = Lvl04Gondola_SpawnAutonomous__FP5CurveffbP4MobyUiT3UiP7TriggerfT3T4(
                    p->curves[i], p->unk_20, p->unk_24, p->unk_3D != 0, 0, p->unk_2C, p->unk_3E != 0,
                    1, p->unk_34, p->unk_38, index == i, p->unk_40);
            }
        }
    }
    return car;
}
