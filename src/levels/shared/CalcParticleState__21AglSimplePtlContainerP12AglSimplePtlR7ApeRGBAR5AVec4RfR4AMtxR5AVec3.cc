/* CalcParticleState__21AglSimplePtlContainerP12AglSimplePtlR7ApeRGBAR5AVec4RfR4AMtxR5AVec3 -- 1528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out how a particle looks at the current time: colour, texture window, size, rotation
 * and position, each from the table of its emitter for the age of the particle. Returns 0 for
 * a particle that is over or fully transparent. The retail code also stores the mixed colour
 * after each step of its computation, although only the final values are read.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AVec3 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec3;

typedef struct AVec4 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec4;

typedef struct AMtx {
    u128 x;
    u128 y;
    u128 z;
    u128 w;
} AMtx;

typedef struct ApeRGBA {
    unsigned char r, g, b, a;
} ApeRGBA;

/* Colours over the life of a particle, faded at both ends. */
typedef struct ColorTable {
    char pad_00[8];
    unsigned int count;             /* 0x08 */
    float fadeIn;                   /* 0x0C */
    float fadeOut;                  /* 0x10 */
    char pad_14[0xC];
    AVec4 colors[1];                /* 0x20 */
} ColorTable;

typedef struct SizeTable {
    char pad_00[8];
    unsigned int count;             /* 0x08 */
    char pad_0C[4];
    float sizes[1];                 /* 0x10 */
} SizeTable;

typedef struct RotationTable {
    char pad_00[0x10];
    AVec3 axis;                     /* 0x10 */
    char pad_20[4];
    unsigned int count;             /* 0x24 */
    float angles[1];                /* 0x28 */
} RotationTable;

/* Frames of an animated texture, side by side. */
typedef struct TextureAnim {
    char pad_00[0xC];
    float width;                    /* 0x0C */
    float count;                    /* 0x10 */
    unsigned char type;             /* 0x14 */
    float step;                     /* 0x18 */
    float speed;                    /* 0x1C */
    float length;                   /* 0x20 */
} TextureAnim;

typedef struct AglEmitProperties {
    int unk_00;                     /* 0x00 */
    float lifetime;                 /* 0x04 */
    char pad_08[0x50];
    ColorTable *colors;             /* 0x58 */
    SizeTable *sizes;               /* 0x5C */
    int unk_60;                     /* 0x60 */
    RotationTable *rotation;        /* 0x64 */
    TextureAnim *texture;           /* 0x68 */
} AglEmitProperties;

typedef struct AglSimplePtl {
    char pad_00[0xC];
    float birthTime;                /* 0x0C */
    char pad_10[0xC];
    unsigned char aging;            /* 0x1C */
    unsigned char size;             /* 0x1D */
    signed char spin;               /* 0x1E */
} AglSimplePtl;

typedef struct AglSimplePtlContainer {
    char pad_00[0x10];
    AglEmitProperties *properties;  /* 0x10 */
    float time;                     /* 0x14 */
} AglSimplePtlContainer;

extern "C" const ApeRGBA _12ApeRGBAConst$WHITE;
extern "C" const AMtx _9AMtxConst$IDENTITY;
extern "C" void Set__7ApeRGBAffff(ApeRGBA *self, float r, float g, float b, float a);
extern "C" void CalcParticlePosition__21AglSimplePtlContainerP12AglSimplePtlR5AVec3f(AglSimplePtlContainer *self, AglSimplePtl *particle, AVec3 *position, float age);
extern "C" void MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(AMtx *out, const AVec3 *axis, float angle);

static __inline__ float FMin(float a, float b)
{
    return a <? b;
}

static __inline__ float Max(float a, float b)
{
    return a <= b ? b : a;
}

static __inline__ void Sub(AVec4 *out, const AVec4 *a, const AVec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    out->w = a->w - b->w;
}

static __inline__ void Scale(AVec4 *out, float scale)
{
    out->x *= scale;
    out->y *= scale;
    out->z *= scale;
    out->w *= scale;
}

static __inline__ void Add(AVec4 *out, const AVec4 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
    out->w += a->w;
}

static __inline__ void Set(AVec4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ float SampleSize(const SizeTable *table, float t)
{
    float at = t * (float)(table->count - 1);
    const float *values = table->sizes;
    int index = (int)at;
    int next = index + 1;
    const float *from = &values[index];
    const float *to = &values[next];

    return *from + (*to - *from) * (at - (float)index);
}

static __inline__ float SampleAngle(const RotationTable *table, float t)
{
    float at = t * (float)(table->count - 1);
    const float *values = table->angles;
    int index = (int)at;
    int next = index + 1;
    const float *from = &values[index];
    const float *to = &values[next];

    return *from + (*to - *from) * (at - (float)index);
}

static __inline__ void SampleColor(AVec4 *out, const ColorTable *table, float t)
{
    float at = t * (float)(table->count - 1);
    int index = (int)at;
    const AVec4 *from = &table->colors[index];
    const AVec4 *to = &table->colors[index + 1];
    float fadeIn;
    float fadeOut;

    Sub(out, to, from);
    Scale(out, at - (float)index);
    Add(out, from);
    fadeIn = FMin(t * table->fadeIn, 1.0f);
    fadeOut = FMin((1.0f - t) * table->fadeOut, 1.0f);
    out->w *= fadeIn * fadeOut;
}

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
{
    u128 x = in->x;
    u128 y = in->y;
    u128 z = in->z;
    u128 w = in->w;

    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void SetParts(ApeRGBA *out, float r, float g, float b, float a)
{
    Set__7ApeRGBAffff(out, r, g, b, a);
}

static __inline__ void SetWindow(AVec4 *window, const TextureAnim *anim, float frame)
{
    float left = frame * anim->step;

    Set(window, left, left + anim->width - 0.00001f, 0.0f, 1.0f);
}

extern "C" int CalcParticleState__21AglSimplePtlContainerP12AglSimplePtlR7ApeRGBAR5AVec4RfR4AMtxR5AVec3(AglSimplePtlContainer *self, AglSimplePtl *particle, ApeRGBA *color, AVec4 *window, float *size, AMtx *rotation, AVec3 *position)
{
    float birth = particle->birthTime;
    float age = self->time - birth;
    float life = age / self->properties->lifetime;
    float t = life * ((float)particle->aging * (1.0f / 127.0f));

    if (t >= 1.0f) {
        return 0;
    }
    if (self->properties->colors != 0) {
        ColorTable *table = self->properties->colors;
        AVec4 value;
        ApeRGBA packed;

        SampleColor(&value, table, t);
        SetParts(&packed, value.x, value.y, value.z, value.w);
        *color = packed;
    } else {
        *color = _12ApeRGBAConst$WHITE;
    }
    if (color->a == 0) {
        return 0;
    }
    CalcParticlePosition__21AglSimplePtlContainerP12AglSimplePtlR5AVec3f(self, particle, position, age);
    if (self->properties->sizes != 0) {
        const SizeTable *table = self->properties->sizes;
        float scale = (float)particle->size * (1.0f / 255.0f);

        *size = SampleSize(table, life) * scale;
    } else {
        *size = 1.0f;
    }
    if (self->properties->texture != 0) {
        TextureAnim *anim = self->properties->texture;

        switch (anim->type) {
        case 1:
            SetWindow(window, anim, (float)(int)(life * anim->count));
            break;
        case 2: {
            float at = age * anim->speed;

            at -= (float)(int)at;
            SetWindow(window, anim, (float)(int)(at * anim->count));
            break;
        }
        case 3: {
            float at = age * anim->speed;
            float frame;
            float back;

            at -= (float)(int)at;
            frame = (float)(int)(at * anim->length);
            back = (frame - anim->count + 1.0f) * 2.0f;
            frame -= Max(0.0f, back);
            SetWindow(window, anim, frame);
            break;
        }
        case 0:
        default:
            Set(window, 0.0f, 1.0f, 0.0f, 1.0f);
            break;
        }
    } else {
        Set(window, 0.0f, 1.0f, 0.0f, 1.0f);
    }
    if (self->properties->rotation != 0) {
        RotationTable *table = self->properties->rotation;
        float scale = (float)particle->spin * (1.0f / 127.0f);
        float angle = SampleAngle(table, life) * scale;

        MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(rotation, &table->axis, angle);
    } else {
        CopyMatrix(rotation, &_9AMtxConst$IDENTITY);
    }
    return 1;
}
