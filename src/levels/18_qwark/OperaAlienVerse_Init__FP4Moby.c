/* OperaAlienVerse_Init__FP4Moby -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the alien verse of the opera up: resolves its trigger and its two linked
 * mobys, and moves the trigger volume out of reach.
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

typedef struct AlienVerseParams {
    int unk_00;                     /* 0x00 */
    Trigger *trigger;               /* 0x04 */
    struct Moby *linkA;             /* 0x08 */
    struct Moby *linkB;             /* 0x0C */
} AlienVerseParams;

typedef struct Moby {
    char pad_00[0x54];
    AlienVerseParams *params;      /* 0x54 */
} Moby;

typedef struct AlienVerse {
    Moby *moby;                     /* 0x00 */
} AlienVerse;

extern AlienVerse D_L18_002141D0;
extern const VEC4 G_OneVector;
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(void *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *link, int optional);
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

int OperaAlienVerse_Init__FP4Moby(Moby *self)
{
    AlienVerseParams *params;
    MATRIX4 matrix;

    D_L18_002141D0.moby = self;
    params = self->params;
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger))
        return 0;
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->linkA, 0))
        return 0;
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->linkB, 0))
        return 0;
    CopyMatrix(&matrix, &params->trigger->matrix);
    matrix.row[3].x = 1000.0f;
    SetTriggerMatrix(params->trigger, &matrix, &G_OneVector);
    return 1;
}
