/* OperaLemurVerse_Update__FP4Mobyf -- 464 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts the time of the lemur verse; when it is over and no last wave is left,
 * moves the trigger volume of the verse out of reach and ends the count.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Trigger {
    int field_00;                   /* 0x00 */
    MATRIX4 matrix;                 /* 0x04 */
    MATRIX4 inverse;                /* 0x44 */
} Trigger;

struct Moby;

typedef struct LemurVerseParams {
    float duration;                 /* 0x00 */
    Trigger *trigger;               /* 0x04 */
    struct Moby *lastWave;          /* 0x08 */
} LemurVerseParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    LemurVerseParams *params;       /* 0x54 */
    char pad_58[0x18];
    float time;                     /* 0x70 */
} Moby;

extern const VEC4 G_OneVector;
extern MATRIX4 *VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *in);

/* Copies a matrix, the forward row first. */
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

static __inline__ void ScaleRow(VEC4 *out, const VEC4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void CopyRow(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

/* Scales the three axes of a matrix and keeps its position. */
static __inline__ void ScaleMatrix(MATRIX4 *out, const MATRIX4 *in, const VEC4 *scale)
{
    ScaleRow(&out->row[0], &in->row[0], scale->x);
    ScaleRow(&out->row[1], &in->row[1], scale->y);
    ScaleRow(&out->row[2], &in->row[2], scale->z);
    CopyRow(&out->row[3], &in->row[3]);
}

static __inline__ void SetTriggerMatrix(Trigger *trigger, const MATRIX4 *matrix, const VEC4 *scale)
{
    ScaleMatrix(&trigger->matrix, matrix, scale);
    VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&trigger->inverse, &trigger->matrix);
}

void OperaLemurVerse_Update__FP4Mobyf(Moby *self, float dt)
{
    LemurVerseParams *params = self->params;
    MATRIX4 matrix;

    if (self->mode == 1) {
        self->time += 1.0f / 25.0f;
        if (self->time >= params->duration && params->lastWave == 0) {
            CopyMatrix(&matrix, &params->trigger->matrix);
            matrix.row[3].x = 1000.0f;
            SetTriggerMatrix(params->trigger, &matrix, &G_OneVector);
            self->mode = 2;
        }
    }
}
