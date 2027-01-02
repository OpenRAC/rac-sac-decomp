/* SimpleSpark_Spawn__FUcPC4VEC4T1fffUiUiffUcfUcb -- 448 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Spawns a spark: a short line that starts at a position, points along a direction
 * and flies that way at the given speed for the given time.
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

typedef struct SparkData {
    VEC3 velocity;                  /* 0x00 */
    float progress;                 /* 0x0C */
    float duration;                 /* 0x10 */
    float tail;                     /* 0x14 */
    float field_18;                 /* 0x18 */
    unsigned int startColor;        /* 0x1C */
    unsigned int endColor;          /* 0x20 */
    float field_24;                 /* 0x24 */
    float speed;                    /* 0x28 */
    float field_2C;                 /* 0x2C */
    float rate;                     /* 0x30 */
    unsigned char field_34;         /* 0x34 */
    unsigned char field_35;         /* 0x35 */
    unsigned char group;            /* 0x36 */
} SparkData;

typedef struct ParticleTypeC {
    void (*update)(struct ParticleTypeC *self); /* 0x00 */
    char pad_04[4];
    unsigned int color0;            /* 0x08 */
    VEC3 pos0;                      /* 0x0C */
    float width0;                   /* 0x18 */
    unsigned int color1;            /* 0x1C */
    VEC3 pos1;                      /* 0x20 */
    float width1;                   /* 0x2C */
    SparkData data;                 /* 0x30 */
} ParticleTypeC;

extern unsigned short D_L03_0035048C;

extern ParticleTypeC *PART_EMU_SpawnTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
    unsigned int count, int blend, unsigned short type, int access, int resolution);
extern void SimpleSpark_Update__FP13ParticleTypeC(ParticleTypeC *self);

static __inline__ void Scale(VEC3 *out, const VEC4 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void SimpleSpark_Spawn__FUcPC4VEC4T1fffUiUiffUcfUcb(unsigned char group, const VEC4 *pos,
    const VEC4 *direction, float speed, float length, float width, unsigned int startColor,
    unsigned int endColor, float param_9, float duration, unsigned char param_11, float param_12,
    unsigned char param_13, int lowResolution)
{
    ParticleTypeC *spark = PART_EMU_SpawnTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
        group, 3, D_L03_0035048C, 0, lowResolution != 0);

    if (spark != 0) {
        SparkData *data = &spark->data;

        spark->update = SimpleSpark_Update__FP13ParticleTypeC;
        spark->color1 = spark->color0 = startColor;
        spark->pos0.x = pos->x;
        spark->pos0.y = pos->y;
        spark->pos0.z = pos->z;
        spark->width1 = spark->width0 = width;
        AddScaled(&spark->pos1, &spark->pos0, direction, length);
        Scale(&data->velocity, direction, speed);
        data->startColor = startColor;
        data->endColor = endColor;
        data->tail = -length;
        data->field_18 = param_9;
        data->field_34 = param_11;
        data->field_24 = param_12;
        data->progress = 0.0f;
        data->duration = duration;
        data->field_35 = param_13;
        data->rate = (1.0f / 25.0f) / duration;
        data->group = group;
        data->speed = speed;
        data->field_2C = 0.0f;
    }
}
