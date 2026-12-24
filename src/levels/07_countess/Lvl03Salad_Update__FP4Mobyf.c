/* Lvl03Salad_Update__FP4Mobyf -- 692 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws salad debris from the bowl during a part of the linked character's
 * animation; the salad's mode selects the moment, the amount and the debris.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct SaladParams {
    Moby *character;                /* 0x00 */
} SaladParams;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    SaladParams *params;            /* 0x54 */
};

typedef struct DEBRIS_Config DEBRIS_Config;

typedef struct DEBRIS_PlaneEmitter {
    VEC3 position;                  /* 0x00 */
    VEC3 velocity;                  /* 0x0C */
    const Moby *owner;              /* 0x18 */
    float drag;                     /* 0x1C */
    float spinDrag;                 /* 0x20 */
    float floor;                    /* 0x24 */
    const DEBRIS_Config *config;    /* 0x28 */
} DEBRIS_PlaneEmitter;

extern const VEC3 g_zeroVec3;
extern unsigned int D_L07_0025C044;
extern const DEBRIS_Config D_L07_00299E30;
extern const DEBRIS_Config D_L07_00299E68;
extern const DEBRIS_Config D_L07_00299EA0;
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(int system, const DEBRIS_PlaneEmitter *emitter, int count, float start, float scale);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Lvl03Salad_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    SaladParams *params = self->params;
    float anim = MOBY_GetMobyAnim__FPC4Moby(params->character);
    float time;

    if (anim == 1.0f) {
        time = MOBY_GetMobyAnimTime__FPC4Moby(params->character);
        if (self->mode == 0) {
            if (time >= 1.6f && time <= 2.66666675f) {
                DEBRIS_PlaneEmitter emitter;

                emitter.config = &D_L07_00299E30;
                Copy3(&emitter.position, (const VEC3 *)&self->matrix.pos);
                emitter.floor = self->matrix.pos.y;
                Copy3(&emitter.velocity, &g_zeroVec3);
                emitter.owner = self;
                emitter.drag = 0.98f;
                emitter.spinDrag = 0.99f;
                EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(D_L07_0025C044, &emitter, 1, 0.0f, 1.0f);
            }
        } else if (self->mode == 1) {
            if (time >= 0.666666687f && time <= 0.733333349f) {
                DEBRIS_PlaneEmitter emitter;

                emitter.config = &D_L07_00299E68;
                Copy3(&emitter.position, (const VEC3 *)&self->matrix.pos);
                emitter.floor = self->matrix.pos.y;
                Copy3(&emitter.velocity, &g_zeroVec3);
                emitter.owner = self;
                emitter.drag = 0.98f;
                emitter.spinDrag = 0.99f;
                EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(D_L07_0025C044, &emitter, 15, 0.0f, 1.0f);
            }
        } else if (self->mode == 2) {
            if (time >= 3.0f && time <= 3.0333333f) {
                DEBRIS_PlaneEmitter emitter;
                float height;

                emitter.config = &D_L07_00299EA0;
                Copy3(&emitter.position, (const VEC3 *)&self->matrix.pos);
                height = self->matrix.pos.y;
                Copy3(&emitter.velocity, &g_zeroVec3);
                emitter.owner = self;
                emitter.drag = 0.95f;
                emitter.spinDrag = 0.99f;
                emitter.floor = height - 0.15f;
                EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(D_L07_0025C044, &emitter, 30, 0.0f, 1.0f);
            }
        }
    }
}
