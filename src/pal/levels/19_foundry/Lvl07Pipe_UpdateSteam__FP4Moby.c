/* Lvl07Pipe_UpdateSteam__FP4Moby -- 316 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Blows steam out of a leaking pipe, from a ring just below its middle.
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

typedef struct PipeState {
    char pad_00[8];
    unsigned char leaking;          /* 0x08 */
} PipeState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    PipeState *state;               /* 0x58 */
} Moby;

typedef struct PAR_SystemIdOrGroup {
    int system;                     /* 0x00 */
    int isGroup;                    /* 0x04 */
} PAR_SystemIdOrGroup;

typedef struct SmokeCircleEmitter {
    const MATRIX4 *matrix;          /* 0x00 */
    float coneAngle;                /* 0x04 */
    float radius;                   /* 0x08 */
    const void *config;             /* 0x0C */
} SmokeCircleEmitter;

extern int D_L19_0027878C;                  /* smoke particle system */
extern const char D_L19_002BB790[];         /* look of the steam */

extern float floorf(float x);
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC18SmokeCircleEmitteriff(
    PAR_SystemIdOrGroup *target, const SmokeCircleEmitter *emitter, int count, float first,
    float step);

#define SET_ROW(row, vx, vy, vz, vw) \
    (row).x = (vx); \
    (row).y = (vy); \
    (row).z = (vz); \
    (row).w = (vw)

#define COPY_ROW(out, in) SET_ROW(out, (in).x, (in).y, (in).z, (in).w)

/* Emits the whole particles that have built up, when there are more than the least number. */
static __inline__ void EmitAtRate(int system, const SmokeCircleEmitter *emitter, float start,
                                  float rate, float least)
{
    float step = 1.0f / rate;
    float count = floorf(start + rate);

    if (count > least) {
        PAR_SystemIdOrGroup target;

        target.system = system;
        target.isGroup = 0;
        EmitParticles__FP19PAR_SystemIdOrGroupPC18SmokeCircleEmitteriff(
            &target, emitter, (int)count, (1.0f - start) * step, step);
    }
}

void Lvl07Pipe_UpdateSteam__FP4Moby(Moby *self)
{
    if (self->state->leaking) {
        MATRIX4 matrix;
        SmokeCircleEmitter emitter;

        COPY_ROW(matrix.row[2], self->matrix.row[2]);
        COPY_ROW(matrix.row[0], self->matrix.row[0]);
        COPY_ROW(matrix.row[1], self->matrix.row[1]);
        SET_ROW(matrix.row[3], self->matrix.row[3].x, self->matrix.row[3].y + -0.35f,
                self->matrix.row[3].z, self->matrix.row[3].w);
        emitter.coneAngle = 0.45f;
        emitter.radius = 0.95f;
        emitter.config = D_L19_002BB790;
        emitter.matrix = &matrix;
        EmitAtRate(D_L19_0027878C, &emitter, 15.0f, 200.0f * (1.0f / 50.0f), 0.0f);
    }
}
