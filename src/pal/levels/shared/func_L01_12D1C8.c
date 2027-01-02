/* func_L01_12D1C8 -- 376 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Spawns a two-point particle through the owner's position, along its
 * direction, and ties it to the owner and the effect parameters.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct {
    char pad_00[0xC];
    VEC3 pos;               /* 0x0C */
    VEC3 dir;               /* 0x18 */
} Source;

typedef struct {
    unsigned int color;     /* 0x00 */
    char pad_04[0x8];
    float rate;             /* 0x0C */
    float duration;         /* 0x10 */
} Params;

typedef struct {
    Source *source;         /* 0x00 */
    Params *params;         /* 0x04 */
    VEC3 pos;               /* 0x08 */
    char pad_14[0xC];
    float life;             /* 0x20 */
    float lifeRate;         /* 0x24 */
    unsigned char unk_28;   /* 0x28 */
    unsigned char unk_29;   /* 0x29 */
} FxData;

typedef struct {
    unsigned int color;     /* 0x00 */
    VEC3 pos;               /* 0x04 */
    float size;             /* 0x10 */
} FxPoint;

typedef struct Fx {
    void (*update)(struct Fx *self); /* 0x00 */
    char pad_04[0x4];
    FxPoint start;          /* 0x08 */
    FxPoint end;            /* 0x1C */
    FxData data;            /* 0x30 */
} Fx;

extern unsigned short D_L01_0032570C;
extern void func_L01_12C5B0(Fx *self);
extern Fx *PART_EMU_SpawnTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
    unsigned int count, int blend, unsigned short type, int access, int resolution);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_L01_12D1C8(Source *source, Params *params)
{
    Fx *fx = PART_EMU_SpawnTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
        1, 3, D_L01_0032570C, 0, 0);

    if (fx != 0) {
        FxData *data = &fx->data;
        unsigned int color = params->color;

        fx->start.color = color;
        fx->start.size = 0.1f;
        fx->end.color = color;
        fx->end.size = 0.1f;
        fx->update = func_L01_12C5B0;
        data->source = source;
        data->life = 1.0f;
        data->lifeRate = params->rate * (1.0f / 25.0f) / params->duration;
        data->unk_28 = 1;
        data->params = params;
        data->unk_29 = 1;
        CopyVec(&data->pos, &source->pos);
        AddScaled(&fx->start.pos, &data->pos, &source->dir, fx->start.size);
        AddScaled(&fx->end.pos, &data->pos, &source->dir, -fx->start.size);
    }
}
