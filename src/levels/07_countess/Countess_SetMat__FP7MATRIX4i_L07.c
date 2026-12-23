/* Countess_SetMat__FP7MATRIX4i -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the Countess at a matrix, keeps a copy of it and remembers the
 * animation it belongs to.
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

typedef struct AnimTranslator {
    char pad_00[0x60];
    unsigned char active; /* 0x60 */
    char pad_61[7];
} AnimTranslator;

typedef struct CountessState {
    int effects;               /* 0x00 */
    AnimTranslator translator; /* 0x04 */
    MATRIX4 matrix;            /* 0x6C */
    int matchedAnim;           /* 0xAC */
    int jointsAnim;            /* 0xB0 */
    int pendingAnim;           /* 0xB4 */
    VEC3 direction;            /* 0xB8 */
    float fadeTime;            /* 0xC4 */
    unsigned char unk_C8;      /* 0xC8 */
} CountessState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x58 - 0x40];
    CountessState *state; /* 0x58 */
} Moby;

typedef struct MobyPointer {
    Moby *moby;
} MobyPointer;

extern MobyPointer D_L07_0025AF5C;

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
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

void Countess_SetMat__FP7MATRIX4i(const MATRIX4 *matrix, int anim)
{
    CountessState *state = D_L07_0025AF5C.moby->state;

    CopyMatrix(&D_L07_0025AF5C.moby->matrix, matrix);
    CopyMatrix(&state->matrix, &D_L07_0025AF5C.moby->matrix);
    state->pendingAnim = anim;
}
