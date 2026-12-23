/* DamPill_Draw__F10DRAW_LayerPv -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a pill rolling about its own axis at the pace it moves.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MATRIX3 {
    VEC4 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct MobyForm {
    char pad_00[4];
    struct ApeGeomDef *geometry;    /* 0x04 */
    char pad_08[0x2C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct DamPillState {
    char pad_00[0x1C];
    float speed;                    /* 0x1C */
    char pad_20[0x20];
    float roll;                     /* 0x40 */
} DamPillState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    DamPillState *state;            /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

extern float floorf(float x);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in,
                                                                   const MATRIX3 *rotation);
extern int LIGHT_AllocAllLightsNearPoint__FPC4VEC3UiUi(const VEC3 *point, unsigned int count, unsigned int mask);
extern void GDEMESH_RenderTieMeshImmediate__FP7MATRIX4P10ApeGeomDefUiUibT4(MATRIX4 *matrix, struct ApeGeomDef *geometry,
                                                                           unsigned int flags, unsigned int hiddenGroups,
                                                                           int lit, int fogged);

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * (1.0f / 6.2831855f) + 0.5f) * 6.2831855f;
}

void DamPill_Draw__F10DRAW_LayerPv(int layer, void *data)
{
    Moby *self = data;
    DamPillState *state = self->state;
    MATRIX4 matrix;
    MATRIX3 rotation;

    state->roll += state->speed * 5.0f;
    state->roll = WrapAngle(state->roll);
    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (VEC3 *)&self->matrix.row[0], state->roll);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&matrix, &self->matrix, &rotation);
    matrix.row[3].y += 0.2f;
    matrix.row[0].w = 0.0f;
    matrix.row[1].w = 0.0f;
    matrix.row[2].w = 0.0f;
    matrix.row[3].w = 1.0f;
    LIGHT_AllocAllLightsNearPoint__FPC4VEC3UiUi((VEC3 *)&self->matrix.row[3], 2, 0xFFFFFFFF);
    GDEMESH_RenderTieMeshImmediate__FP7MATRIX4P10ApeGeomDefUiUibT4(&matrix, self->type->forms[self->form].geometry, 0,
                                                                   (unsigned short)~self->drawFlags, 1, 0);
}
