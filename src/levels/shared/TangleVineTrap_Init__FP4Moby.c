/* TangleVineTrap_Init__FP4Moby -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the part group that fits the gadget's upgrade, forgets the help
 * texts on the first run and turns the particle rates per area and volume
 * of the emitter shape into totals.
 */

typedef struct Moby {
    char pad_00[0x74];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

typedef struct EmitterShape {
    int unk_00;
    int shape;                      /* 0x04: 0 sphere, 1 cylinder */
    float radius;                   /* 0x08 */
    float height;                   /* 0x0C */
    float areaRate;                 /* 0x10 */
    float topRate;                  /* 0x14 */
    float total;                    /* 0x18 */
    float topFraction;              /* 0x1C */
} EmitterShape;

extern unsigned char GADGET_IsTransformed__FUi(unsigned int id);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group,
                                                 unsigned char flag);
extern unsigned char g_moby_firstInit;
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern EmitterShape D_L01_0026CAB0;

static __inline__ void SetupShape(EmitterShape *shape)
{
    float area = 0.0f;

    switch (shape->shape) {
    case 0:
        area = shape->radius * 12.566371f * shape->radius;
        shape->topFraction = 1.0f;
        break;
    case 1: {
        float top = shape->radius * 3.14159274f * shape->radius;

        area = top + shape->radius * 6.28318548f * shape->height;
        shape->topFraction = top / area;
        break;
    }
    }
    shape->total = area * shape->areaRate;
    shape->topFraction = shape->topFraction * shape->topRate;
}

int TangleVineTrap_Init__FP4Moby(Moby *self)
{
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 0, GADGET_IsTransformed__FUi(13) ^ 1);
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 1, GADGET_IsTransformed__FUi(13));
    if (g_moby_firstInit) {
        HUDHELP_ForgetHelpWasShown__Fi(-386);
        HUDHELP_ForgetHelpWasShown__Fi(-400);
    }
    SetupShape(&D_L01_0026CAB0);
    return 1;
}
