/* Lvl04SimpleGondolaCtrl_Update__FP4Mobyf -- 672 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks or clears the gondolas on the controller's curves depending on whether
 * the game target is inside its trigger, spawns new cars at every interval and
 * redraws the windows.
 */

typedef struct Curve Curve;
typedef struct Trigger Trigger;
typedef struct Moby Moby;

typedef struct {
    char pad_00[0xC];
    Moby *mobys;                     /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                    /* 0x3C */
} MobyType;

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
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const Trigger *trigger);
extern int Lvl04Gondola_IsOnCurve__FP4MobyPC5Curve(Moby *moby, const Curve *curve);
extern void Lvl04SimpleGondolaCtrl_ResetWindows__FP4Moby(Moby *self);

void Lvl04SimpleGondolaCtrl_Update__FP4Mobyf(Moby *self, float dt)
{
    GondolaCtrlParams *p = self->params;

    if (p->active) {
        return;
    }
    if (p->trigger != 0) {
        if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(p->trigger)) {
            unsigned int i;

            for (i = 0; i < 6; i++) {
                if (p->curves[i] != 0) {
                    MobyType *type = MOBY_GetType__FUi(0xDF4130FC);
                    Moby *moby = type->mobys;
                    Moby *end = moby + type->numMobys;

                    for (; moby != end; moby++) {
                        if (Lvl04Gondola_IsOnCurve__FP4MobyPC5Curve(moby, p->curves[i])) {
                            moby->flags |= 0x20;
                        }
                    }
                }
            }
        } else {
            unsigned int i;

            for (i = 0; i < 6; i++) {
                if (p->curves[i] != 0) {
                    MobyType *type = MOBY_GetType__FUi(0xDF4130FC);
                    Moby *moby = type->mobys;
                    Moby *end = moby + type->numMobys;

                    for (; moby != end; moby++) {
                        if (Lvl04Gondola_IsOnCurve__FP4MobyPC5Curve(moby, p->curves[i])) {
                            moby->flags &= ~0x20;
                        }
                    }
                }
            }
        }
    }
    self->timer += 1.0f;
    if (self->timer > p->interval) {
        unsigned int i;

        self->timer = 0.0f;
        for (i = 0; i < 6; i++) {
            if (p->curves[i] != 0) {
                if (p->paired) {
                    Moby *car = Lvl04Gondola_SpawnAutonomous__FP5CurveffbP4MobyUiT3UiP7TriggerfT3T4(
                        p->curves[i], p->unk_20, p->unk_24, p->unk_3D != 0, 0, p->unk_2C, p->unk_3E != 0,
                        self->mode, p->unk_34, p->unk_38, 0, p->unk_40);
                    Lvl04Gondola_SpawnAutonomous__FP5CurveffbP4MobyUiT3UiP7TriggerfT3T4(
                        p->curves[i], p->unk_20, p->unk_24, p->unk_3D != 0, car, p->unk_2C, p->unk_3E != 0,
                        self->mode, p->unk_34, p->unk_38, 0, p->unk_40);
                } else {
                    Lvl04Gondola_SpawnAutonomous__FP5CurveffbP4MobyUiT3UiP7TriggerfT3T4(
                        p->curves[i], p->unk_20, p->unk_24, p->unk_3D != 0, 0, p->unk_2C, p->unk_3E != 0,
                        self->mode, p->unk_34, p->unk_38, 0, p->unk_40);
                }
            }
        }
    }
    Lvl04SimpleGondolaCtrl_ResetWindows__FP4Moby(self);
}
