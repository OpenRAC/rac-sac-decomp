/* Serialize__11ApeLightDefRQ33IFF8LightDef6Header -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a light definition from its file header: a sphere around the origin with the radius of the light
 * and its box, name, numbers, the colour as fractions, the square root of the intensity and the attenuation.
 */

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union AVec3 {
    struct {
        float x, y, z, w;
    } f;
    u128 block;
} AVec3;

typedef struct ApeAABox {
    AVec3 min;                              /* 0x00 */
    AVec3 max;                              /* 0x10 */
} ApeAABox;

typedef struct ApeSphere {
    float x, y, z, radius;
} ApeSphere;

typedef struct ApeRGBA { unsigned char r, g, b, a; } ApeRGBA;

typedef struct ApeLightDef {
    char pad_00[0x10];
    ApeAABox bounds;                        /* 0x10 */
    ApeSphere sphere;                       /* 0x30 */
    char name[0x20];                        /* 0x40 */
    unsigned int unk_60;                    /* 0x60 */
    unsigned int unk_64;                    /* 0x64 */
    unsigned int unk_68;                    /* 0x68 */
    unsigned int unk_6C;                    /* 0x6C */
    unsigned int type;                      /* 0x70 */
    char pad_74[0xC];
    AVec3 colour;                           /* 0x80 */
    float intensity;                        /* 0x90 */
    float attenuation[3];                   /* 0x94 */
} ApeLightDef;

typedef struct LightDefHeader {
    unsigned char type;                     /* 0x00 */
    unsigned char noQuadratic;              /* 0x01 */
    unsigned int unk_04;                    /* 0x04 */
    ApeRGBA colour;                         /* 0x08 */
    float intensity;                        /* 0x0C */
    float attenuation[3];                   /* 0x10 */
    unsigned int unk_1C;                    /* 0x1C */
    unsigned int unk_20;                    /* 0x20 */
    char name[0x20];                        /* 0x24 */
    float radius;                           /* 0x44 */
} LightDefHeader;

extern ApeAABox *__8ApeAABoxRC9ApeSphere(ApeAABox *self, const ApeSphere *sphere);
extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);
extern void Set__7ApeRGBAUcUcUcUc(ApeRGBA *self, unsigned char r, unsigned char g, unsigned char b, unsigned char a);

static __inline__ void SetSphere(ApeSphere *sphere, const AVec3 *center, const float *radius)
{
    sphere->x = center->f.x;
    sphere->y = center->f.y;
    sphere->z = center->f.z;
    sphere->radius = *radius;
}

static __inline__ void SetZero(AVec3 *v)
{
    v->f.x = 0.0f;
    v->f.y = 0.0f;
    v->f.z = 0.0f;
}

static __inline__ void PlaceAtOrigin(ApeSphere *sphere, const float *radius)
{
    AVec3 center;

    SetZero(&center);
    SetSphere(sphere, &center, radius);
}

static __inline__ void UpdateBounds(ApeLightDef *self)
{
    ApeAABox box;
    u128 min;
    u128 max;

    __8ApeAABoxRC9ApeSphere(&box, &self->sphere);
    min = box.min.block;
    max = box.max.block;
    self->bounds.min.block = min;
    self->bounds.max.block = max;
}

static __inline__ void CopyColour(ApeRGBA *dst, const ApeRGBA *src)
{
    Set__7ApeRGBAUcUcUcUc(dst, src->r, src->g, src->b, src->a);
}

static __inline__ void SetVec3(AVec3 *v, float x, float y, float z)
{
    v->f.x = x;
    v->f.y = y;
    v->f.z = z;
}

static __inline__ void SetColour(AVec3 *out, const ApeRGBA *colour)
{
    SetVec3(out, colour->r * (1.0f / 255.0f), colour->g * (1.0f / 255.0f), colour->b * (1.0f / 255.0f));
}

void Serialize__11ApeLightDefRQ33IFF8LightDef6Header(ApeLightDef *self, const LightDefHeader *header)
{
    PlaceAtOrigin(&self->sphere, &header->radius);
    UpdateBounds(self);
    Strcpy__9ApeStringPcPCc(self->name, header->name);
    self->unk_60 = header->unk_1C;
    self->unk_64 = header->unk_20;
    self->unk_68 = header->unk_04;
    self->type = header->type;
    {
        ApeRGBA colour;

        CopyColour(&colour, &header->colour);
        SetColour(&self->colour, &colour);
    }
    self->intensity = EeSqrt(header->intensity);
    if (header->noQuadratic == 0) {
        self->attenuation[0] = header->attenuation[0];
        self->attenuation[1] = header->attenuation[1];
        self->attenuation[2] = header->attenuation[2];
    } else {
        self->attenuation[0] = header->attenuation[0];
        self->attenuation[1] = header->attenuation[1];
    }
}
