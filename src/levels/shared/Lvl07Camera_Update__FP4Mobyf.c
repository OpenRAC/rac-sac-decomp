/* Lvl07Camera_Update__FP4Mobyf -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the camera's state machine, starts its two engine rays once, and
 * draws the engines and the camera's lower half.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct GodRay_Params GodRay_Params;

typedef struct RaySystem {
    int id;
} RaySystem;

typedef struct StateMachine {
    int unk_00;
} StateMachine;

typedef struct Lvl07CameraState {
    char pad_00[0x78];
    Line_Group rays[2]; /* 0x078 */
    VEC3 rayStart[2];   /* 0x138 */
    VEC3 rayEnd[2];     /* 0x150 */
    char pad_168[0x10];
    unsigned char raysStarted; /* 0x178 */
    char pad_179[0x13];
    StateMachine machine; /* 0x18C */
} Lvl07CameraState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward; /* 0x20 */
    char pad_2C[0x2C];
    Lvl07CameraState *state; /* 0x58 */
    char pad_5C[8];
    unsigned int flags; /* 0x64 */
} Moby;

extern const VEC3 D_L01_002ACD08[2];
extern const GodRay_Params D_L01_002ACCB0;
extern RaySystem D_L01_0026C4E0;

extern void Update__12StateMachinef(StateMachine *self, float dt);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *matrix, const VEC3 *v);
extern void GodRay_Start__FP10Line_GroupiPC4VEC3T2PC13GodRay_Params(
    Line_Group *group, int system, const VEC3 *end, const VEC3 *start, const GodRay_Params *params);
extern void Lvl07Camera_DrawEngines__FP4Moby(Moby *moby);
extern void Lvl07Camera_Moved__FP4Moby(Moby *moby);
extern void Lvl07Camera_UpdateCameraBottom__FP4Mobyf(Moby *moby, float dt);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void Lvl07Camera_Update__FP4Mobyf(Moby *moby, float dt)
{
    Lvl07CameraState *state = moby->state;
    unsigned int i;

    Update__12StateMachinef(&state->machine, dt);
    if (!state->raysStarted) {
        for (i = 0; i < 2; i++) {
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&state->rayStart[i], moby, &D_L01_002ACD08[i]);
            AddScaled(&state->rayEnd[i], &state->rayStart[i], &moby->forward, -0.8f);
            GodRay_Start__FP10Line_GroupiPC4VEC3T2PC13GodRay_Params(
                &state->rays[i], D_L01_0026C4E0.id, &state->rayEnd[i], &state->rayStart[i], &D_L01_002ACCB0);
        }
        state->raysStarted = 1;
    }
    Lvl07Camera_DrawEngines__FP4Moby(moby);
    if (moby->flags & 1) {
        Lvl07Camera_Moved__FP4Moby(moby);
        Lvl07Camera_UpdateCameraBottom__FP4Mobyf(moby, dt);
    }
}
