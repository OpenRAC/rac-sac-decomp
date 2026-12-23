/* Lvl07CameraBottom_PreDrawCallback__FP4Moby -- 496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the scrolling light cone below the camera, tilted by 60 degrees and
 * coloured by the camera's mode.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct UV {
    float u, v;
} UV;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct DRAW_VertexUVPos DRAW_VertexUVPos;

typedef struct CameraBottomState {
    char pad_00[0x10];
    VEC3 pos; /* 0x10 */
    char pad_1C[8];
    float scroll; /* 0x24 */
    char pad_28[0x10];
    int mode; /* 0x38 */
} CameraBottomState;

typedef struct Moby {
    VEC3 right; /* 0x00 */
    char pad_0C[0x14];
    VEC3 forward; /* 0x20 */
    char pad_2C[0x2C];
    CameraBottomState *state; /* 0x58 */
    char pad_5C[8];
    unsigned int flags; /* 0x64 */
} Moby;

extern const DRAW_VertexUVPos *D_L01_0026C510;
extern unsigned int D_L01_0026C50C;
extern unsigned int D_L01_003B24C0;
extern const UV D_L01_002ACD30;

extern void DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const DRAW_VertexUVPos *vertices, unsigned int count, const MATRIX43 *matrix, const UV *offset, const UV *scale,
    unsigned int color, unsigned int material, int cull);

static __inline__ void SetTiltedAxes(MATRIX43 *out, const VEC3 *right, const VEC3 *forward)
{
    out->row[0].x = right->x;
    out->row[0].y = right->y;
    out->row[0].z = right->z;
    out->row[1].x = forward->x * 0.5f;
    out->row[1].y = 0.8660254f;
    out->row[1].z = forward->z * 0.5f;
    out->row[2].x = forward->x * 0.8660254f;
    out->row[2].z = forward->z * 0.8660254f;
    out->row[2].y = -0.5f;
}

static __inline__ void GetScrollOffset(UV *out, const CameraBottomState *state)
{
    UV offset = { state->scroll };

    *out = offset;
}

void Lvl07CameraBottom_PreDrawCallback__FP4Moby(Moby *moby)
{
    if ((moby->flags & 0xF) == 1) {
        CameraBottomState *state = moby->state;
        const VEC3 *pos = &state->pos;
        MATRIX43 matrix;
        UV offset;
        unsigned int color;

        SetTiltedAxes(&matrix, &moby->right, &moby->forward);
        matrix.row[3].x = pos->x + matrix.row[2].x * 0.05f;
        matrix.row[3].y = pos->y + matrix.row[2].y * 0.05f;
        matrix.row[3].z = pos->z + matrix.row[2].z * 0.05f;
        matrix.row[0].x *= 0.3f;
        matrix.row[0].y *= 0.3f;
        matrix.row[0].z *= 0.3f;
        matrix.row[1].x *= 0.3f;
        matrix.row[1].y *= 0.3f;
        matrix.row[1].z *= 0.3f;
        matrix.row[2].x *= 0.5f;
        matrix.row[2].y *= 0.5f;
        matrix.row[2].z *= 0.5f;
        matrix.row[3].x += matrix.row[2].x;
        matrix.row[3].y += matrix.row[2].y;
        matrix.row[3].z += matrix.row[2].z;
        color = state->mode == 3 ? 0x406666FF : 0x40CCCCCC;
        GetScrollOffset(&offset, state);
        DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
            D_L01_0026C510, D_L01_0026C50C, &matrix, &offset, &D_L01_002ACD30, color, D_L01_003B24C0, 2);
    }
}
