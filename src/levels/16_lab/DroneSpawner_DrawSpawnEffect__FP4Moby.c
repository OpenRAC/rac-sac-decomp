/* DroneSpawner_DrawSpawnEffect__FP4Moby -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puffs a cone of smoke out of the mouth of the spawner.
 * The whole matrix is copied first and its position and w components are then
 * overwritten, as in the original code.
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

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    void *params;                  /* 0x54 */
    void *state;                   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PAR_SystemIdOrGroup {
    unsigned int id;                /* 0x00 */
    int group;                      /* 0x04 */
} PAR_SystemIdOrGroup;

typedef struct SmokeConeEmitter {
    const MATRIX4 *matrix;          /* 0x00 */
    float angle;                    /* 0x04 */
    const void *config;             /* 0x08 */
} SmokeConeEmitter;

extern const VEC3 D_L16_002B8D10;
extern unsigned int D_L16_002762BC;
extern const char D_L16_002B8D50[];

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff(
    PAR_SystemIdOrGroup *system, const SmokeConeEmitter *emitter, int count, float time,
    float step);

static __inline__ void Matrix4Copy(MATRIX4 *out, const MATRIX4 *m)
{
    out->row[2].x = m->row[2].x;
    out->row[2].y = m->row[2].y;
    out->row[2].z = m->row[2].z;
    out->row[2].w = m->row[2].w;
    out->row[0].x = m->row[0].x;
    out->row[0].y = m->row[0].y;
    out->row[0].z = m->row[0].z;
    out->row[0].w = m->row[0].w;
    out->row[1].x = m->row[1].x;
    out->row[1].y = m->row[1].y;
    out->row[1].z = m->row[1].z;
    out->row[1].w = m->row[1].w;
    out->row[3].x = m->row[3].x;
    out->row[3].y = m->row[3].y;
    out->row[3].z = m->row[3].z;
    out->row[3].w = m->row[3].w;
}

/* Emits smoke for one particle system. */
static __inline__ void EmitSmoke(unsigned int id, const SmokeConeEmitter *emitter, int count,
    float time, float step)
{
    PAR_SystemIdOrGroup system;

    system.id = id;
    system.group = 0;
    EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff(&system, emitter, count, time,
        step);
}

void DroneSpawner_DrawSpawnEffect__FP4Moby(Moby *self)
{
    MATRIX4 matrix;
    SmokeConeEmitter emitter;

    Matrix4Copy(&matrix, &self->matrix);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((VEC3 *)&matrix.row[3], &self->matrix,
        &D_L16_002B8D10);
    matrix.row[0].w = 0.0f;
    matrix.row[1].w = 0.0f;
    matrix.row[2].w = 0.0f;
    matrix.row[3].w = 1.0f;
    emitter.matrix = &matrix;
    emitter.config = D_L16_002B8D50;
    emitter.angle = 0.3926991f;
    EmitSmoke(D_L16_002762BC, &emitter, 10, 0.0f, 0.0f);
}
