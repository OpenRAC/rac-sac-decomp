/* Arena4CameraBottom_UpdateFlashlight__FP4Moby -- 264 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Places the camera's flashlight on the floor ahead of the lens, creating it when
 * needed, and advances the scrolling of the light cone.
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

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct CameraBottomState {
    char pad_00[0x8];
    struct Moby *top;               /* 0x08 */
    struct Flashlight *light;       /* 0x0C */
    VEC3 lightPos;                  /* 0x10 */
    char pad_1C[0x4];
    unsigned char lit;              /* 0x20 */
    char pad_21[0x7];
    float scroll;                   /* 0x28 */
} CameraBottomState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    CameraBottomState *state;       /* 0x58 */
} Moby;

extern VEC3 D_L21_002CC148;
extern int D_L21_0028D110[];

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const MATRIX4 *m);
extern float Arena4Camera_GetFloorHeight__FP4Moby(Moby *moby);
extern struct Flashlight *Flashlight_Create__FPC8MATRIX43UiPC16FlashlightParams(const MATRIX43 *m, unsigned int color, const void *params);
extern void Flashlight_UpdateMatrix__FP10FlashlightPC8MATRIX43(struct Flashlight *light, const MATRIX43 *m);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void Arena4CameraBottom_UpdateFlashlight__FP4Moby(Moby *self)
{
    CameraBottomState *state = self->state;
    MATRIX43 m;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&state->lightPos, &self->matrix, &D_L21_002CC148);
    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&m, &self->matrix);
    AddScaled(&m.row[3], &m.row[3], &m.row[2], 2.5f);
    m.row[3].y = Arena4Camera_GetFloorHeight__FP4Moby(state->top);
    if (state->light == 0)
        state->light = Flashlight_Create__FPC8MATRIX43UiPC16FlashlightParams(&m, 0xCCCCCCCC, D_L21_0028D110);
    else
        Flashlight_UpdateMatrix__FP10FlashlightPC8MATRIX43(state->light, &m);
    state->scroll += 1.0f / 50.0f;
    if (state->scroll > 1.0f)
        state->scroll -= 1.0f;
    state->lit = 1;
}
