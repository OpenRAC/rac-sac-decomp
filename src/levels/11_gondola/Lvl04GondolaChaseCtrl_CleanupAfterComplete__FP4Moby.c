/* Lvl04GondolaChaseCtrl_CleanupAfterComplete__FP4Moby -- 500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes everything that belonged to the chase, turns the map back on, stops the
 * flying cars and hands over to the simple gondola ride.
 * Returns the last car of that ride.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    VEC4 right;           /* 0x00 */
    VEC4 forward;         /* 0x10 */
    VEC4 up;              /* 0x20 */
    VEC3 pos;             /* 0x30 */
    float pos_w;          /* 0x3C */
    void *type;           /* 0x40 */
    unsigned char form;   /* 0x44 */
    unsigned char mode;   /* 0x45 */
    char pad_46[0xE];
    void *params;         /* 0x54 */
    void *state;          /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;   /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct {
    Moby *unk_00;
    Moby *unk_04;
    Moby *unk_08;
    Moby *group;              /* 0x0C */
    void *curves[5];          /* 0x10 */
    Moby *unk_24;
    void *endCurves[2];       /* 0x28 */
    Moby *unk_30;
    Moby *unk_34;
    Moby *unk_38;
    Moby *unk_3C;
    Moby *unk_40;
    Moby *simpleGondolaCtrl;  /* 0x44 */
    Moby *endGroup;           /* 0x48 */
    Moby *unk_4C;
    Moby *unk_50;
    void *trigger;            /* 0x54 */
    Moby *unk_58;
    Moby *carSpawner;         /* 0x5C */
} ChaseCtrlParams;

typedef struct {
    Moby *mobys[1];           /* 0x00 */
} GroupParams;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;              /* 0x0C */
    char pad_10[0x2C];
    int numMobys;             /* 0x3C */
} MobyType;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void SCRNMAP_EnableMapView__Fb(int enable);
extern void FlyingCarSpawner_Disable__FP4Moby(Moby *spawner);
extern Moby *Lvl04SimpleGondolaCtrl_StartAndReturnLastCar__FP4MobyUi(Moby *ctrl, unsigned int count);

Moby *Lvl04GondolaChaseCtrl_CleanupAfterComplete__FP4Moby(Moby *self)
{
    ChaseCtrlParams *params = (ChaseCtrlParams *)self->params;
    MobyType *type;
    Moby *moby;
    Moby *end;
    unsigned int count;
    unsigned int i;

    count = params->group->mode;
    for (i = 0; i < count; i++) {
        MOBY_DestroyMoby__FP4MobybN21(((GroupParams *)params->group->params)->mobys[i], 1, 1, 1);
    }
    count = params->endGroup->mode;
    for (i = 0; i < count; i++) {
        MOBY_DestroyMoby__FP4MobybN21(((GroupParams *)params->endGroup->params)->mobys[i], 1, 1, 1);
    }
    MOBY_DestroyMoby__FP4MobybN21(params->unk_38, 1, 1, 1);
    MOBY_DestroyMoby__FP4MobybN21(params->unk_40, 1, 1, 1);
    MOBY_DestroyMoby__FP4MobybN21(params->unk_3C, 1, 1, 1);
    MOBY_DestroyMoby__FP4MobybN21(params->unk_50, 1, 1, 1);
    MOBY_DestroyMoby__FP4MobybN21(params->unk_08, 1, 1, 1);
    MOBY_DestroyMoby__FP4MobybN21(params->unk_00, 1, 1, 1);
    MOBY_DestroyMoby__FP4MobybN21(params->unk_04, 1, 1, 1);
    MOBY_DestroyMoby__FP4MobybN21(params->unk_30, 1, 1, 1);
    MOBY_DestroyMoby__FP4MobybN21(params->unk_34, 1, 1, 1);
    MOBY_DestroyMoby__FP4MobybN21(params->unk_24, 1, 1, 1);
    type = MOBY_GetType__FUi(0x0C9A56A3);
    moby = type->mobys;
    end = moby + type->numMobys;
    for (; moby != end; moby++) {
        if (moby->flags & 1) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        }
    }
    SCRNMAP_EnableMapView__Fb(1);
    FlyingCarSpawner_Disable__FP4Moby(params->carSpawner);
    return Lvl04SimpleGondolaCtrl_StartAndReturnLastCar__FP4MobyUi(params->simpleGondolaCtrl, 2);
}
