/* DroneShot_Init__FP4Moby -- 772 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a drone's shot: builds its content, spawns the glow and the five particles of the trail
 * behind it, each a little further along the flight direction and turned by a random angle. Gives up
 * and returns 0 when no particle is left, otherwise returns 1.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    VEC3 left;
    float leftW;
    VEC3 up;
    float upW;
    VEC3 at;
    float atW;
    VEC3 pos;
    float posW;
} MATRIX4;

typedef struct PART_TypeC {
    int unk_00;
    int unk_04;
    unsigned int color;
    char pad_0C[0xC];
    float size;
    unsigned int endColor;
    char pad_20[0xC];
    float endSize;
} PART_TypeC;

typedef struct PART_TypeA {
    int unk_00;
    int unk_04;
    unsigned int color;
    VEC3 pos;
    float size;
    float sine;
    float cosine;
} PART_TypeA;

typedef struct ShotState {
    int unk_00;
    const void *vtable;
    PART_TypeC *glow;
    PART_TypeA *trail[5];
} ShotState;

typedef struct ShotParams {
    int unk_00;
    struct Moby *parent;
} ShotParams;

typedef struct Moby {
    MATRIX4 mat;
    char pad_40[0x14];
    ShotParams *params;
    ShotState *state;
    char pad_5C[0x14];
    float timer;
} Moby;

extern const char _vt$17ProjectileContent[];
extern int g_ParticleTextureHandles[];

extern void *memset(void *dst, int value, unsigned int size);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void *PART_EMU_SpawnTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(unsigned int layer, int blend, unsigned short texture, int access, int resolution);
extern PART_TypeA *PART_EMU_SpawnTypeAInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(unsigned int layer, int blend, unsigned short texture, int access, int resolution);
extern void DroneShot_Term__FP4Moby(Moby *self);
extern void func_L16_0E2870(Moby *self);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Vec3Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Vec3Scale(VEC3 *out, const VEC3 *a, float s)
{
    out->x = a->x * s;
    out->y = a->y * s;
    out->z = a->z * s;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float RandomRange(float min, float max)
{
    return min + (max - min) * ((float)rand() * (1.0f / 2147483648.0f));
}

/* The sine that belongs to a known cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void ProjectileContent(ShotState *state)
{
    if (state != 0) {
        state->vtable = _vt$17ProjectileContent;
    }
}

int DroneShot_Init__FP4Moby(Moby *self)
{
    ShotState *state = self->state;
    ShotParams *params = self->params;
    PART_TypeC *glow;
    VEC3 pos;
    VEC3 step;
    unsigned int i;

    ProjectileContent(state);

    glow = PART_EMU_SpawnTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(3, 3, g_ParticleTextureHandles[187], 1, 0);
    state->glow = glow;
    if (glow == 0) {
        return 0;
    }
    glow->unk_00 = 0;
    glow->color = glow->endColor = 0xFFFFFFFF;
    glow->endSize = glow->size = 0.05f;
    func_L16_0E2870(self);

    self->timer = 0.0f;
    params->parent = 0;

    Vec3Scale(&pos, &self->mat.at, -0.375f);
    Vec3Add(&pos, &self->mat.pos, &pos);
    Vec3Scale(&step, &self->mat.at, 0.15f);
    memset(state->trail, 0, sizeof(state->trail));

    for (i = 0; i < 5; i++) {
        PART_TypeA *part = PART_EMU_SpawnTypeAInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(0, 3, g_ParticleTextureHandles[124], 1, 0);
        float angle;
        float cosine;

        state->trail[i] = part;
        if (part == 0) {
            DroneShot_Term__FP4Moby(self);
            return 0;
        }
        part->color = 0x550000FF;
        part->unk_00 = 0;
        part->size = 0.6f;

        angle = RandomRange(-3.1415927f, 3.1415927f);
        cosine = cosf(angle);
        part->sine = SineOf(angle, cosine);
        part->cosine = cosine;

        Vec3Copy(&part->pos, &pos);
        Vec3Add(&pos, &pos, &step);
    }
    return 1;
}
