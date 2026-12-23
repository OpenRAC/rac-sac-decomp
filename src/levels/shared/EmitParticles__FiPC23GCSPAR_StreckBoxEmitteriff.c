/* EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff -- 916 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits streak particles at random places of a box, each with a random width,
 * length and brightness between the two ends of the configuration.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct StreckConfig {
    float minWidth;                         /* 0x00 */
    float maxWidth;                         /* 0x04 */
    float minBright;                        /* 0x08 */
    float maxBright;                        /* 0x0C */
    float minLength;                        /* 0x10 */
    float maxLength;                        /* 0x14 */
    unsigned int color;                     /* 0x18 */
    float life;                             /* 0x1C */
} StreckConfig;

typedef struct GCSPAR_StreckBoxEmitter {
    VEC3 min;                               /* 0x00 */
    VEC3 max;                               /* 0x0C */
    const MATRIX43 *matrix;                 /* 0x18 */
    const StreckConfig *config;             /* 0x1C */
} GCSPAR_StreckBoxEmitter;

typedef struct StreckParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    unsigned int color;                     /* 0x10 */
    float inner;                            /* 0x14 */
    float outer;                            /* 0x18 */
    const StreckConfig *config;             /* 0x1C */
} StreckParticle;

extern int rand(void);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

/* Packs three float channels into a BGR colour. */
static __inline__ unsigned int PackColor(float r, float g, float b)
{
    return ((int)b << 16) | ((int)g << 8) | (int)r;
}

void EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff(int system, const GCSPAR_StreckBoxEmitter *emitter, int wanted, float time, float timeStep)
{
    const StreckConfig *config = emitter->config;
    float minX = emitter->min.x;
    float scaleX = (emitter->max.x - minX) * 4.656613e-10f;
    float minY = emitter->min.y;
    float scaleY = (emitter->max.y - minY) * 4.656613e-10f;
    float minZ = emitter->min.z;
    float scaleZ = (emitter->max.z - minZ) * 4.656613e-10f;
    float minWidth = config->minWidth;
    float widthScale = (config->maxWidth - minWidth) * 4.656613e-10f;
    float minBright = config->minBright;
    float brightScale = (config->maxBright - minBright) * 4.656613e-10f;
    float minLength = config->minLength;
    float lengthScale = (config->maxLength - minLength) * 4.656613e-10f;
    float red = (float)(config->color & 0xFFu);
    float green = (float)((config->color >> 8) & 0xFFu);
    float blue = (float)((config->color >> 16) & 0xFFu);
    const MATRIX43 *matrix = emitter->matrix;
    float life = config->life;
    float randomX = (float)rand();
    int count;

    while (wanted > 0) {
        StreckParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        StreckParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float randomY = (float)rand();
            float randomZ = (float)rand();
            float randomWidth = (float)rand();
            float randomBright = (float)rand();
            float randomLength = (float)rand();
            float width, bright, length;
            VEC3 pos;

            pos.x = minX + scaleX * randomX;
            pos.y = minY + scaleY * randomY;
            pos.z = minZ + scaleZ * randomZ;
            width = minWidth + widthScale * randomWidth;
            bright = minBright + brightScale * randomBright;
            length = minLength + lengthScale * randomLength;
            VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&p->pos, matrix, &pos);
            p->life = life;
            p->inner = width;
            p->outer = length + width;
            p->config = config;
            p->color = PackColor(bright * red, bright * green, bright * blue);
            randomX = randomLength;
        }
        wanted -= count;
    }
}
