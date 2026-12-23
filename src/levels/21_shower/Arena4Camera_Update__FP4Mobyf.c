/* Arena4Camera_Update__FP4Mobyf -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the camera's state machine and its lower half, starting the two light
 * rays once; outside the shame challenge the camera is hidden and its rays stop.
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
    VEC4 row[4];
} MATRIX4;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct CameraState {
    char pad_000[0x5C];
    Line_Group rays[2];             /* 0x05C */
    VEC3 rayStart[2];               /* 0x11C */
    VEC3 rayEnd[2];                 /* 0x134 */
    char pad_14C[0x10];
    unsigned char raysStarted;      /* 0x15C */
    char pad_15D[0x13];
    char machine[4];                /* 0x170 */
} CameraState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    CameraState *state;             /* 0x58 */
    char pad_5C[0x8];
    int flags;                      /* 0x64 */
} Moby;

extern VEC3 D_L21_002CC130[2];
extern int D_L21_002CC0E8[];
extern struct {
    int id;
} D_L21_0028D108;

extern int Arena4_OnShameChallenge__Fv(void);
extern void Arena4Camera_UpdateCameraBottom__FP4Mobyf(Moby *moby, float dt);
extern void Arena4Camera_DrawEngines__FP4Moby(Moby *moby);
extern void Arena4Camera_Moved__FP4Moby(Moby *moby);
extern void Line_Stop__FP10Line_Group(Line_Group *lines);
extern void Update__12StateMachinef(void *machine, float dt);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void GodRay_Start__FP10Line_GroupiPC4VEC3T2PC13GodRay_Params(Line_Group *lines, int system, const VEC3 *end, const VEC3 *start, const void *params);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void Arena4Camera_Update__FP4Mobyf(Moby *self, float dt)
{
    CameraState *state = self->state;
    unsigned int i;

    if (!Arena4_OnShameChallenge__Fv()) {
        Arena4Camera_UpdateCameraBottom__FP4Mobyf(self, dt);
        if (!(self->flags & 0x20)) {
            for (i = 0; i < 2; i++)
                Line_Stop__FP10Line_Group(&state->rays[i]);
        }
        self->flags |= 0x20;
        return;
    }
    self->flags &= ~0x20;
    Update__12StateMachinef(state->machine, dt);
    if (!state->raysStarted) {
        for (i = 0; i < 2; i++) {
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&state->rayStart[i], &self->matrix, &D_L21_002CC130[i]);
            AddScaled(&state->rayEnd[i], &state->rayStart[i], (const VEC3 *)&self->matrix.row[2], -0.8f);
            GodRay_Start__FP10Line_GroupiPC4VEC3T2PC13GodRay_Params(&state->rays[i], D_L21_0028D108.id, &state->rayEnd[i], &state->rayStart[i], D_L21_002CC0E8);
        }
        state->raysStarted = 1;
    }
    Arena4Camera_DrawEngines__FP4Moby(self);
    if (self->flags & 1) {
        Arena4Camera_Moved__FP4Moby(self);
        Arena4Camera_UpdateCameraBottom__FP4Mobyf(self, dt);
    }
}
