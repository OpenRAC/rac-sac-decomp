/* VehicleObstacle_SetupTrigger__FP4MobyP7TriggerPC4VEC3 -- 648 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a trigger around the obstacle: the given size scaled by the lengths of the moby's
 * axes, placed at the offset of its table row, with the inverse matrix beside it.
 * As in the retail code, the last column of the copied identity matrix is written again.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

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
    int unk_00;                     /* 0x00 */
    MATRIX4 localToWorld;           /* 0x04 */
    MATRIX4 worldToLocal;           /* 0x44 */
    unsigned int door;              /* 0x84 */
    unsigned char shape;            /* 0x88 */
} Trigger;

/* One row of the table that describes the kinds of obstacle. */
typedef struct ObstacleConfig {
    unsigned int id;                /* 0x00 */
    int reaction;                   /* 0x04 */
    unsigned char shape;            /* 0x08 */
    VEC3 offset;                    /* 0x0C */
    VEC3 bodySize;                  /* 0x18 */
    VEC3 innerSize;                 /* 0x24 */
    VEC3 reactionSize;              /* 0x30 */
    int unk_3C;                     /* 0x3C */
} ObstacleConfig;

typedef struct ObstacleState {
    char pad_00[0xC];
    ObstacleConfig *config;         /* 0x0C */
} ObstacleState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    ObstacleState *state;           /* 0x58 */
    unsigned int door;              /* 0x5C */
} Moby;

extern const MATRIX4 g_identityMatrix;
extern float sqrtf(float x);
extern void MatrixMul__FP7MATRIX417MatrixOpScaleEnumPC7MATRIX4fff(MATRIX4 *out, int op,
                                                                  const MATRIX4 *in, float x,
                                                                  float y, float z);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX418HintOrthogonalEnum(MATRIX4 *out,
                                                                      const MATRIX4 *in, int hint);

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* Gives a matrix the last column of a plain transform. */
static __inline__ void SetAffine(MATRIX4 *m)
{
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].w = 1.0f;
}

static __inline__ void SetPosition(MATRIX4 *m, const VEC4 *pos)
{
    m->row[3].x = pos->x;
    m->row[3].y = pos->y;
    m->row[3].z = pos->z;
}

void VehicleObstacle_SetupTrigger__FP4MobyP7TriggerPC4VEC3(Moby *self, Trigger *trigger,
                                                           const VEC3 *size)
{
    ObstacleState *state = self->state;
    MATRIX4 frame = g_identityMatrix;
    VEC3 scale;

    scale.x = Length(&self->matrix.row[0]) * size->x;
    scale.y = Length(&self->matrix.row[1]) * size->y;
    scale.z = Length(&self->matrix.row[2]) * size->z;
    SetAffine(&frame);
    SetPosition(&frame, &self->matrix.row[3]);
    MatrixMul__FP7MATRIX417MatrixOpScaleEnumPC7MATRIX4fff(&trigger->localToWorld, 0, &frame,
                                                          scale.x, scale.y, scale.z);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((VEC3 *)&trigger->localToWorld.row[3], &self->matrix,
                                              &state->config->offset);
    SetAffine(&trigger->localToWorld);
    VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX418HintOrthogonalEnum(&trigger->worldToLocal,
                                                              &trigger->localToWorld, 0);
    SetAffine(&trigger->worldToLocal);
    trigger->door = self->door;
    trigger->shape = state->config->shape;
}
