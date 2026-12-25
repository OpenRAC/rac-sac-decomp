/* DestructibleCover_SpawnBreakables__FP4MobyPC4VEC3 -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws off the pieces of the stage the cover has reached, each with a random
 * speed and a puff of smoke. The radius of the smoke is read from the bounding
 * sphere the model code returns when it is given no geometry.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 row[4];                    /* 0x00 */
} MATRIX43;

typedef struct ShrapnelParams {
    char pad_00[8];
    float speedMin;                 /* 0x08 */
    float speedMax;                 /* 0x0C */
} ShrapnelParams;

typedef struct CoverConfig {
    char pad_00[0xC];
    const ShrapnelParams *shrapnel; /* 0x0C */
    char pad_10[8];
    unsigned int pieceCounts[10];   /* 0x18 */
} CoverConfig;

typedef struct CoverState {
    char pad_00[0x18];
    unsigned int stage;             /* 0x18 */
    unsigned int nextPiece;         /* 0x1C */
    const CoverConfig *config;      /* 0x20 */
} CoverState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    CoverState *state;              /* 0x58 */
} Moby;

typedef struct ApeGeomDef ApeGeomDef;

typedef struct LWMODEL_File {
    char pad_00[0x34];
} LWMODEL_File;

typedef struct LWSHRAPNEL_Troupe {
    char pad_00[0x20];
    const LWMODEL_File *models;     /* 0x20 */
} LWSHRAPNEL_Troupe;

extern LWSHRAPNEL_Troupe D_L03_003DCDA8;
extern int rand(void);
extern float sqrtf(float x);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const MATRIX4 *in);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern VEC3 *LWSHRAPNEL_Emit__FP17LWSHRAPNEL_TroupeiPC8MATRIX43fPC4VEC3f(LWSHRAPNEL_Troupe *troupe, int piece,
    const MATRIX43 *matrix, float scale, const VEC3 *origin, float speed);
extern const VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const LWMODEL_File *model, const ApeGeomDef *geom);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float radius);

static __inline__ float Lerp(float min, float max, float t)
{
    return min + (max - min) * t;
}

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void DestructibleCover_SpawnBreakables__FP4MobyPC4VEC3(Moby *self, const VEC3 *origin)
{
    CoverState *state = self->state;
    float scale = Length(&self->matrix.row[2]);
    MATRIX43 matrix;
    float inverse;
    unsigned int piece;
    unsigned int end;

    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&matrix, &self->matrix);
    inverse = 1.0f / scale;
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(&matrix, 0, &matrix, inverse, inverse, inverse);
    end = state->nextPiece + state->config->pieceCounts[state->stage];
    for (piece = state->nextPiece; piece < end; piece++) {
        float roll = rand() * 4.656612873e-10f;
        VEC3 *pos = LWSHRAPNEL_Emit__FP17LWSHRAPNEL_TroupeiPC8MATRIX43fPC4VEC3f(&D_L03_003DCDA8, piece, &matrix, scale, origin,
            Lerp(state->config->shrapnel->speedMin, state->config->shrapnel->speedMax, roll));

        if (pos != 0) {
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(pos,
                LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(&D_L03_003DCDA8.models[piece], 0)->w);
        }
        state->nextPiece++;
    }
}
