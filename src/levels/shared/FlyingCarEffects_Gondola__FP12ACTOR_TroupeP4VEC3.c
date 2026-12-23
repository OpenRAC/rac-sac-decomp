/* FlyingCarEffects_Gondola__FP12ACTOR_TroupeP4VEC3 -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the jet flames of the gondola cars of a troupe, at the given nozzle
 * offset and against the direction of flight.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct FlyingCar_Actor {
    struct FlyingCar_Actor *next;   /* 0x00 */
    char pad_04[0x40];
    MATRIX4 matrix;                 /* 0x44 */
} FlyingCar_Actor;

typedef struct FlyingCar_ActorList {
    FlyingCar_Actor *first;         /* 0x00 */
} FlyingCar_ActorList;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;       /* 0x00 */
    char pad_04[8];
    FlyingCar_ActorList *actors;    /* 0x0C */
} ACTOR_Block;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ACTOR_Block *blocks;            /* 0x08 */
} ACTOR_Troupe;

typedef struct JetTuning {
    char pad_00[0x24];
    float speed;                    /* 0x24 */
} JetTuning;

typedef struct JetEmitter {
    const struct GENPAR_FlyingCarJetsConfig *config;    /* 0x00 */
    const VEC3 *volume;             /* 0x04 */
    const VEC3 *velocity;           /* 0x08 */
} JetEmitter;

typedef struct JetClock {
    float time;                     /* 0x00 */
} JetClock;

extern JetClock D_L01_0026BA04;
extern int D_L01_0026B988;
extern JetTuning D_L01_0026B990;
extern JetEmitter g_fce_gondola_jetFireEmitter;

extern float floorf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void GENPAR_FlyingCarJetsEmit__FiPC26GENPAR_FlyingCarJetsConfigPC18GENPAR_PointVolumePC4VEC3iff(int system,
    const struct GENPAR_FlyingCarJetsConfig *config, const VEC3 *volume, const VEC3 *velocity, int count, float start, float step);

static __inline__ void Emit(const JetEmitter *emitter, int system, float time, float step)
{
    float count = floorf(time + step);

    if (count > 0.0f) {
        GENPAR_FlyingCarJetsEmit__FiPC26GENPAR_FlyingCarJetsConfigPC18GENPAR_PointVolumePC4VEC3iff(system,
            emitter->config, emitter->volume, emitter->velocity, (int)count, step - time, step);
    }
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

void FlyingCarEffects_Gondola__FP12ACTOR_TroupeP4VEC3(ACTOR_Troupe *troupe, VEC3 *nozzles)
{
    ACTOR_Block *block;
    FlyingCar_Actor *car;
    FlyingCar_Actor *next;
    int i;

    D_L01_0026BA04.time += 0.0f;
    for (block = troupe->blocks; block != 0; block = block->next) {
        for (car = block->actors->first; car != 0; car = next) {
            VEC3 velocity;
            VEC3 position;

            next = car->next;
            Scale(&velocity, (VEC3 *)&car->matrix.row[2], -D_L01_0026B990.speed);
            g_fce_gondola_jetFireEmitter.velocity = &velocity;
            for (i = 0; i < 1; i++) {
                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&position, &car->matrix, &nozzles[i]);
                g_fce_gondola_jetFireEmitter.volume = &position;
                Emit(&g_fce_gondola_jetFireEmitter, D_L01_0026B988, D_L01_0026BA04.time, 1.0f);
            }
        }
    }
    D_L01_0026BA04.time -= (unsigned int)D_L01_0026BA04.time;
}
