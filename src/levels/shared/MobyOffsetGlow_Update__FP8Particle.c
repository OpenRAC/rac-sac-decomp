/* MobyOffsetGlow_Update__FP8Particle -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a glow that hangs at a fixed offset from an object: removes it when its time is over or its
 * object is gone, and otherwise lets it grow, fade and turn and moves it with the object.
 *
 * The macro clears the pointer after the particle is gone. Nothing reads the pointer again and the
 * compiler removes the store; the retail code shows it in the branch round it and in a second register for
 * the pointer.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct MobyOffsetGlow_Data {
    VEC3 offset;                    /* 0x00 */
    Moby *moby;                     /* 0x0C */
    int field_10;                   /* 0x10 */
    float spinSin;                  /* 0x14 */
    float spinCos;                  /* 0x18 */
    float timeLeft;                 /* 0x1C */
    char pad_20[0xC];
    float growth;                   /* 0x2C */
    char pad_30[0xC];
    float fadeStep;                 /* 0x3C */
} MobyOffsetGlow_Data;

typedef struct Particle {
    void (*update)(struct Particle *self); /* 0x00 */
    char pad_04[4];
    unsigned int color;             /* 0x08 */
    VEC3 pos;                       /* 0x0C */
    float size;                     /* 0x18 */
    float sinA;                     /* 0x1C */
    float cosA;                     /* 0x20 */
    MobyOffsetGlow_Data data;       /* 0x24 */
} Particle;

extern Particle *g_part_updatingPar;

extern void PAR_UnitDestroy__FPv(void *unit);
extern unsigned int fptoui(float x);
extern void MobyOffsetGlow_SetPosition__FP8ParticleP19MobyOffsetGlow_Data(Particle *self, MobyOffsetGlow_Data *data);

/* Returns a particle to the system, or only marks it when the system is updating it, and
 * clears the pointer. */
#define DESTROY_PARTICLE(p) \
    do { \
        if ((p) != 0) { \
            if ((p) == g_part_updatingPar) { \
                g_part_updatingPar = 0; \
            } else { \
                PAR_UnitDestroy__FPv(p); \
            } \
            (p) = 0; \
        } \
    } while (0)

void MobyOffsetGlow_Update__FP8Particle(Particle *self)
{
    MobyOffsetGlow_Data *data = &self->data;

    if (data->timeLeft > 0.0f) {
        data->timeLeft -= 1.0f;
        if (data->timeLeft <= 0.0f) {
            DESTROY_PARTICLE(self);
            return;
        }
    }
    if (data->moby == 0 || (data->moby->flags & 6) != 0) {
        DESTROY_PARTICLE(self);
        return;
    }
    self->size += data->growth;
    if (data->fadeStep != 0.0f) {
        float alpha = (float)(self->color >> 24) - data->fadeStep;
        unsigned int color = self->color;

        if (alpha < 0.0f)
            alpha = 0.0f;
        self->color = (fptoui(alpha) << 24) | (color & 0xFFFFFF);
    }
    {
        float s = data->spinSin;
        float c = data->spinCos;
        float cosA = self->cosA;
        float sinA = self->sinA;

        self->cosA = c * cosA - s * sinA;
        self->sinA = c * sinA + s * cosA;
    }
    MobyOffsetGlow_SetPosition__FP8ParticleP19MobyOffsetGlow_Data(self, data);
}
