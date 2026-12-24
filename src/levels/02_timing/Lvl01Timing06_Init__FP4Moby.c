/* Lvl01Timing06_Init__FP4Moby -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the sixth timing section and places its controller beside
 * the plant, at fixed distances along the section's own axes.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

struct Moby;

typedef struct MobyLink {
    struct Moby *moby;
} MobyLink;

typedef struct Tie {
    MATRIX4 matrix; /* 0x00 */
} Tie;

typedef struct TieLink {
    Tie *tie;
} TieLink;

typedef struct Timing06Params {
    MobyLink previousController; /* 0x00 */
    MobyLink controller; /* 0x04 */
    MobyLink trigger; /* 0x08 */
    MobyLink guard; /* 0x0C */
    TieLink plant; /* 0x10 */
} Timing06Params;

typedef struct Timing06State {
    unsigned char leavesEmitted; /* 0x00 */
} Timing06State;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x6];
    unsigned char phase; /* 0x46 */
    char pad_47[0xD];
    Timing06Params *params; /* 0x54 */
    Timing06State *state; /* 0x58 */
} Moby;

typedef struct ControllerOffset {
    float right; /* 0x00 */
    float forward; /* 0x04 */
} ControllerOffset;

extern ControllerOffset D_L02_00249BA8;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTieLink__FP7TieLink(TieLink *link);
extern void TIE_SetGeomMatrix__FP3Tie(Tie *tie);

static __inline__ void AddScaled(VEC4 *out, const VEC4 *base, const VEC4 *axis, float scale)
{
    out->x = base->x + axis->x * scale;
    out->y = base->y + axis->y * scale;
    out->z = base->z + axis->z * scale;
}

int Lvl01Timing06_Init__FP4Moby(Moby *self)
{
    Timing06Params *params = self->params;
    Timing06State *state = self->state;
    Moby *controller;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->previousController, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->controller, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->trigger, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->guard, 0);
    MOBY_InitTieLink__FP7TieLink(&params->plant);
    controller = params->controller.moby;
    AddScaled(&controller->matrix.pos, &params->plant.tie->matrix.pos, &self->matrix.right, D_L02_00249BA8.right);
    AddScaled(&controller->matrix.pos, &controller->matrix.pos, &self->matrix.forward, D_L02_00249BA8.forward);
    state->leavesEmitted = 0;
    self->phase = 0;
    TIE_SetGeomMatrix__FP3Tie(params->plant.tie);
    return 1;
}
