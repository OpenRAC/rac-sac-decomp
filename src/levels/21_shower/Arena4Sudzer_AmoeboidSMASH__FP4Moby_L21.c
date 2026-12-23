/* Arena4Sudzer_AmoeboidSMASH__FP4Moby -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Smashes the sudzer: stops its sound, hides it, takes it out of the world grid and
 * throws three pieces of shrapnel, each trailing smoke.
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

typedef struct MATRIX43 {
    float m[4][3];                  /* 0x00 */
} MATRIX43;

typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const void *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct SudzerTrigger {
    char pad_00[0x78];
    float field_78;                 /* 0x78 */
} SudzerTrigger;

typedef struct SudzerParams {
    SudzerTrigger *trigger;         /* 0x00 */
} SudzerParams;

typedef struct SudzerState {
    WorldGridIntersectResult link;  /* 0x00 */
    char pad_08[0x4C];
    unsigned int sound;             /* 0x54 */
} SudzerState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    SudzerParams *params;           /* 0x54 */
    SudzerState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct ShrapnelConfig {
    char pad_00[8];
    float minSpeed;                 /* 0x08 */
    float maxSpeed;                 /* 0x0C */
} ShrapnelConfig;

typedef struct ModelFile {
    char pad_00[0x34];
} ModelFile;

typedef struct ShrapnelTroupe {
    char pad_00[0x20];
    ModelFile *models;              /* 0x20 */
} ShrapnelTroupe;

extern WorldGrid G_dynaGrid[];
extern ShrapnelConfig D_L21_0028D320;
extern ShrapnelTroupe D_L21_003D28B0;

extern int rand(void);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const MATRIX4 *in);
extern VEC3 *LWSHRAPNEL_Emit__FP17LWSHRAPNEL_TroupeiPC8MATRIX43fPC4VEC3f(ShrapnelTroupe *troupe, int piece,
    const MATRIX43 *matrix, float scale, const VEC3 *origin, float speed);
extern VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const ModelFile *model,
    const void *geom);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float radius);

static __inline__ void RemoveCell(WorldGrid *grid, unsigned short *cell)
{
    if (*cell != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *cell);
        *cell = 0xFFFF;
    }
}

static __inline__ float RandomSpeed(const ShrapnelConfig *config)
{
    return config->minSpeed + (config->maxSpeed - config->minSpeed) * (rand() * (1.0f / 2147483648.0f));
}

void Arena4Sudzer_AmoeboidSMASH__FP4Moby(Moby *self)
{
    SudzerParams *params = self->params;
    SudzerState *state = self->state;
    MATRIX43 matrix;
    int i;

    if (self->mode == 1)
        MOBY_StopSound__FUi(state->sound);
    self->mode = 3;
    self->flags |= 0x20;
    params->trigger->field_78 = -1000.0f;
    RemoveCell(&G_dynaGrid[state->link.grid], &state->link.cell);
    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&matrix, &self->matrix);
    for (i = 0; i < 3; i++) {
        float speed = RandomSpeed(&D_L21_0028D320);
        VEC3 *piece = LWSHRAPNEL_Emit__FP17LWSHRAPNEL_TroupeiPC8MATRIX43fPC4VEC3f(
            &D_L21_003D28B0, i, &matrix, 1.0f, (const VEC3 *)&self->matrix.row[3],
            speed);

        if (piece != 0) {
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(
                piece, LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
                           &D_L21_003D28B0.models[i], 0)->w);
        }
    }
}
