/* OperaSeaGodVerse_Begin__Fv -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the sea god verse of the opera: enters its first mode, moves the trigger
 * volume back into place and gives Qwark's blaster rapid fire.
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

typedef struct SeaGodVerseParams {
    int field_00;                   /* 0x00 */
    Trigger *trigger;               /* 0x04 */
} SeaGodVerseParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    SeaGodVerseParams *params;      /* 0x54 */
    char pad_58[0x18];
    int timer;                      /* 0x70 */
} Moby;

typedef struct SeaGodVerse {
    Moby *moby;                     /* 0x00 */
} SeaGodVerse;

extern SeaGodVerse D_L18_002144F0;
extern const VEC4 G_OneVector;
extern int VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *in);
extern void QwarkBlaster_EnableRapidFire__Fb(int enable);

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

void OperaSeaGodVerse_Begin__Fv(void)
{
    SeaGodVerseParams *params;
    MATRIX4 matrix;

    params = D_L18_002144F0.moby->params;
    D_L18_002144F0.moby->mode = 1;
    D_L18_002144F0.moby->timer = 0;
    CopyMatrix(&matrix, &params->trigger->matrix);
    matrix.row[3].x = 0.0f;
    SetTriggerMatrix(params->trigger, &matrix, &G_OneVector);
    QwarkBlaster_EnableRapidFire__Fb(1);
}
