/* GCSTRAWLER_AimAtTargetAndUpdate__FP16GCSTRAWLER_ActorPC4VEC3 -- 128 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Aims the trawler at a target point, eases its forward axis toward the wanted
 * direction with a damped spring and rebuilds the left and up axes.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10D440.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 left;
    VEC3 up;            /* 0x0C */
    VEC3 forward;       /* 0x18 */
    VEC3 position;      /* 0x24 */
} Frame;

typedef struct {
    char pad_00[0xAC];
    Frame frame;        /* 0xAC */
    char pad_DC[0x1B8];
    VEC3 heading;       /* 0x294 */
    char pad_2A0[0xC];
    float turnSpeed;    /* 0x2AC */
} GCSTRAWLER_Actor;

extern Frame D_L24_003A30A8;

extern void GCSTRAWLER_AimAtTarget__FP16GCSTRAWLER_ActorPC4VEC3(GCSTRAWLER_Actor *self, const VEC3 *target);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(VEC3 *current, float *speed, const VEC3 *target, float step, float damping);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *forward, const VEC3 *reference, const VEC3 *alternate);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

/* Completes a frame from its forward and up vectors. */
static __inline__ void SetAxes(Frame *frame, VEC3 *forward, const VEC3 *up)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&frame->left, &frame->up, forward, up, &frame->left);
    Copy(&frame->forward, forward);
}

void GCSTRAWLER_AimAtTargetAndUpdate__FP16GCSTRAWLER_ActorPC4VEC3(GCSTRAWLER_Actor *self, const VEC3 *target)
{
    Frame *world = &D_L24_003A30A8;

    GCSTRAWLER_AimAtTarget__FP16GCSTRAWLER_ActorPC4VEC3(self, target);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&self->frame.forward, &self->turnSpeed, &self->heading, 5.0f * (1.0f / 25.0f), 0.8464816808700562f);
    SetAxes(&self->frame, &self->frame.forward, &world->up);
}
