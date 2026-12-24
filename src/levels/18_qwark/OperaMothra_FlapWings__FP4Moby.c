/* OperaMothra_FlapWings__FP4Moby -- 588 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Swings the opera moth's two wings in mirror image, bobs its body with them and
 * plays a sound each time the wings change direction. The mirrored matrix is first
 * copied whole and its first two axes are then overwritten with their negatives; the
 * retail code also stores parts of the second axis twice.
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

typedef struct MATRIX3 {
    VEC4 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    void *state;                    /* 0x58 */
} Moby;

typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;

typedef struct MothraState {
    char pad_000[0x164];
    Moby *leftWing;                 /* 0x164 */
    Moby *rightWing;                /* 0x168 */
    float swing;                    /* 0x16C */
    float swingRate;                /* 0x170 */
    float baseHeight;               /* 0x174 */
    char pad_178[0xE];
    unsigned char flapDirection;    /* 0x186 */
} MothraState;

extern float D_L18_00214438;
extern float D_L18_0021443C;
extern const SOUND_ASSET_HANDLE D_L18_0034AFC8;
extern const SOUND_ASSET_HANDLE D_L18_0034AFD0;
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in,
                                                                   const MATRIX3 *rotation);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *handle, const VEC3 *pos, float volume, float pitch, int a, float b, float c,
    float d);

static __inline__ void CopyMatrix4(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

void OperaMothra_FlapWings__FP4Moby(Moby *self)
{
    MothraState *state = self->state;
    MATRIX3 rotation;
    MATRIX4 mirrored;
    Moby *wing;
    float previous = state->swing;
    float rate = state->swingRate;
    float swing = previous * D_L18_0021443C - rate * D_L18_00214438;
    int direction = 1;

    state->swing = swing;
    state->swingRate = rate * D_L18_0021443C + previous * D_L18_00214438;

    wing = state->leftWing;
    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (VEC3 *)&self->matrix.row[2], swing * 0.6f);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&wing->matrix, &self->matrix, &rotation);

    wing = state->rightWing;
    CopyMatrix4(&mirrored, &self->matrix);
    Negate((VEC3 *)&mirrored.row[0], (VEC3 *)&self->matrix.row[0]);
    Negate((VEC3 *)&mirrored.row[1], (VEC3 *)&self->matrix.row[1]);
    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (VEC3 *)&self->matrix.row[2], -swing * 0.6f);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&wing->matrix, &mirrored, &rotation);

    self->matrix.row[3].y = state->baseHeight + swing * 0.3f;
    if (swing < previous)
        direction = 2;
    if (state->flapDirection == 1) {
        if (direction != 1)
            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L18_0034AFD0, (VEC3 *)&self->matrix.row[3], 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    } else if (state->flapDirection == 2) {
        if (direction != 2)
            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L18_0034AFC8, (VEC3 *)&self->matrix.row[3], 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
    state->flapDirection = direction;
}
