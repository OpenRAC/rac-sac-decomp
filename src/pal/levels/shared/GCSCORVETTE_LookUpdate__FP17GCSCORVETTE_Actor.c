/* GCSCORVETTE_LookUpdate__FP17GCSCORVETTE_Actor -- 124 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Eases the corvette's look direction toward its target with a damped
 * spring, then rebuilds the look axes from it.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 row[4];
} MATRIX43;

typedef struct GCSCORVETTE_Actor {
    char pad_00[0x3C];
    VEC3 left;                  /* 0x3C */
    VEC3 up;                    /* 0x48 */
    VEC3 look;                  /* 0x54 */
    char pad_60[0x254 - 0x60];
    VEC3 lookTarget;            /* 0x254 */
    char pad_260[0x274 - 0x260];
    float lookSpeed;            /* 0x274 */
} GCSCORVETTE_Actor;

extern MATRIX43 D_L24_003A30A8;

extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(VEC3 *dir, float *speed, const VEC3 *target, float dt, float damping);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *look, const VEC3 *worldUp, const VEC3 *worldLeft);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Makes the corvette look along the given direction. */
static __inline__ void SetLook(GCSCORVETTE_Actor *self, const VEC3 *look, const MATRIX43 *frame)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&self->left, &self->up, look, &frame->row[1], &self->left);
    VEC_Copy(&self->look, look);
}

void GCSCORVETTE_LookUpdate__FP17GCSCORVETTE_Actor(GCSCORVETTE_Actor *self)
{
    const MATRIX43 *frame = &D_L24_003A30A8;

    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&self->look, &self->lookSpeed, &self->lookTarget, 1.0f / 25.0f, 0.967216074f);
    SetLook(self, &self->look, frame);
}
