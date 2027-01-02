/* func_L01_12D0A0 -- 200 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits one particle of the given system at the position of its owner and
 * sets its size and fade rate from the effect parameters.
 */

typedef unsigned int u32;

typedef struct { float x, y, z; } VEC3;

typedef struct {
    char pad_00[0xC];
    VEC3 pos;               /* 0x0C */
} Source;

typedef struct {
    char pad_00[0x8];
    float size;             /* 0x08 */
    float rate;             /* 0x0C */
    float duration;         /* 0x10 */
} Params;

typedef struct {
    VEC3 pos;               /* 0x00 */
    float size;             /* 0x0C */
    char pad_10[0x4];
    float unk_14;           /* 0x14 */
    Source *source;         /* 0x18 */
    Params *params;         /* 0x1C */
    float life;             /* 0x20 */
    float lifeRate;         /* 0x24 */
    unsigned char active;   /* 0x28 */
    char pad_29[0x3];
} Particle;

extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void *memset(void *dst, int value, u32 size);

void func_L01_12D0A0(int system, Source *source, Params *params)
{
    int count;
    Particle *p = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        memset(p, 0, sizeof(Particle));
        p->unk_14 = 1.0f;
        p->pos = source->pos;
        p->size = params->size;
        p->life = 1.0f;
        p->source = source;
        p->lifeRate = params->rate * (1.0f / 25.0f) / params->duration;
        p->active = 1;
        p->params = params;
    }
}
