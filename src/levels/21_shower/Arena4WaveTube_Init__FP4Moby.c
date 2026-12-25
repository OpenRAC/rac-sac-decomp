/* Arena4WaveTube_Init__FP4Moby -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the matrices of the two objects that mark the ends of the tube, and clears the
 * tube's state. Fails when one of them is missing.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    int unk_70;                     /* 0x70 */
} Moby;

typedef struct WaveTubeParams {
    Moby *start;                    /* 0x00 */
    Moby *end;                      /* 0x04 */
} WaveTubeParams;

typedef struct WaveTubeState {
    MATRIX4 start;                  /* 0x00 */
    MATRIX4 end;                    /* 0x40 */
    int unk_80;                     /* 0x80 */
    int unk_84;                     /* 0x84 */
} WaveTubeState;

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

int Arena4WaveTube_Init__FP4Moby(Moby *self)
{
    WaveTubeParams *params = self->params;
    WaveTubeState *state = self->state;

    self->mode = 0;
    self->unk_70 = 0;
    if (params->start == 0 || params->end == 0)
        return 0;
    CopyMatrix(&state->start, &params->start->matrix);
    CopyMatrix(&state->end, &params->end->matrix);
    state->unk_80 = 0;
    state->unk_84 = 0;
    return 1;
}
