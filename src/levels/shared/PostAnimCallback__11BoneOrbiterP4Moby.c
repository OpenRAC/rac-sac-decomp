/* PostAnimCallback__11BoneOrbiterP4Moby -- 856 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ages the effect and ends it when its life is over; until then draws its cards,
 * faded in and out, on a circle around the bone and turns the circle.
 */

typedef struct Moby Moby;

typedef struct VEC3 {
    float x;                        /* 0x0 */
    float y;                        /* 0x4 */
    float z;                        /* 0x8 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x0 */
    float y;                        /* 0x4 */
    float z;                        /* 0x8 */
    float w;                        /* 0xC */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float w;                        /* 0x3C */
} MATRIX4;

typedef struct VMethod {
    short offset;                   /* 0x0 */
    short index;                    /* 0x2 */
    void (*call)(void *self, Moby *moby); /* 0x4 */
} VMethod;

typedef struct BoneOrbiterConfig {
    unsigned int bone;              /* 0x00 */
    float radius;                   /* 0x04 */
    int axis;                       /* 0x08 */
    unsigned int material;          /* 0x0C */
    float size;                     /* 0x10 */
    union {
        unsigned int packed;
        unsigned char rgba[4];
    } color;                        /* 0x14 */
    float angle;                    /* 0x18 */
    unsigned int count;             /* 0x1C */
    float unk_20;                   /* 0x20 */
    float ageStep;                  /* 0x24 */
    float fadeInEnd;                /* 0x28 */
    float fadeOutStart;             /* 0x2C */
    float offset;                   /* 0x30 */
} BoneOrbiterConfig;

typedef struct BoneOrbiter {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const VMethod *vtable;          /* 0x08 */
    const BoneOrbiterConfig *config; /* 0x0C */
    float spacingCos;               /* 0x10 */
    float spacingSin;               /* 0x14 */
    float sinAngle;                 /* 0x18 */
    float cosAngle;                 /* 0x1C */
    float turnSin;                  /* 0x20 */
    float turnCos;                  /* 0x24 */
    float age;                      /* 0x28 */
    float fade;                     /* 0x2C */
    Moby *moby;                     /* 0x30 */
} BoneOrbiter;

extern const VEC3 G_UpVector;
extern const VEC3 G_AtVector;
extern const VEC3 G_LeftVector;

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int flag, unsigned int unk);
struct DrawObj;
extern struct DrawObj *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int material, float w, float h, unsigned int color, int unused, float angle);

/* out = base + dir * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

void PostAnimCallback__11BoneOrbiterP4Moby(BoneOrbiter *self, Moby *moby)
{
    MATRIX4 bone;
    VEC3 pos;
    unsigned int color;
    const VEC3 *upDir;
    const VEC3 *sideDir;
    const VEC3 *normal;
    float sinAngle;
    float cosAngle;
    float newSin;
    unsigned int i;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &bone, self->config->bone, 1, 0);

    self->age += self->config->ageStep;
    if (self->age > 1.0f)
        self->age = 1.0f;

    color = self->config->color.packed;
    if (self->age >= 1.0f) {
        self->vtable[2].call((char *)self + self->vtable[2].offset, moby);
        return;
    }

    if (self->age <= self->config->fadeInEnd) {
        float rate = 1.0f / self->config->fadeInEnd;

        self->fade += self->config->ageStep * rate;
        color = (color & 0x00FFFFFF) | ((int)(self->config->color.rgba[3] * self->fade) << 24);
    } else if (self->age >= self->config->fadeOutStart) {
        float rate = 1.0f / (1.0f - self->config->fadeOutStart);

        self->fade += self->config->ageStep * rate;
        color = (color & 0x00FFFFFF) | (((int)(-self->config->color.rgba[3] * self->fade) + self->config->color.rgba[3]) << 24);
    } else {
        self->fade = 0.0f;
    }

    if (self->config->axis == 0) {
        upDir = &G_UpVector;
        sideDir = &G_AtVector;
        normal = &G_LeftVector;
    } else if (self->config->axis == 1) {
        upDir = &G_LeftVector;
        sideDir = &G_AtVector;
        normal = &G_UpVector;
    } else {
        upDir = &G_LeftVector;
        sideDir = &G_UpVector;
        normal = &G_AtVector;
    }

    sinAngle = self->sinAngle;
    cosAngle = self->cosAngle;
    for (i = 0; i < self->config->count; i++) {
        AddScaled(&pos, &bone.pos, upDir, cosAngle * self->config->radius);
        AddScaled(&pos, &pos, sideDir, sinAngle * self->config->radius);
        AddScaled(&pos, &pos, normal, self->config->offset);
        DRAW_Draw2DCard__FPC4VEC3UiffUiif(&pos, self->config->material, self->config->size, self->config->size,
                                          color, 0, self->config->angle);
        newSin = sinAngle * self->spacingCos + cosAngle * self->spacingSin;
        cosAngle = cosAngle * self->spacingCos - sinAngle * self->spacingSin;
        sinAngle = newSin;
    }

    newSin = self->sinAngle * self->turnCos + self->cosAngle * self->turnSin;
    self->cosAngle = self->cosAngle * self->turnCos - self->sinAngle * self->turnSin;
    self->sinAngle = newSin;
}
