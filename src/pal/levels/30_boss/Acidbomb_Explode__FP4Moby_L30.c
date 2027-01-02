/* Acidbomb_Explode__FP4Moby -- 1988 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * The burst of an acid bomb. Shows a flash between the bomb and the camera, plays the
 * sound, then throws fifteen trails from the bomb at random angles around the line to the
 * camera, and two groups of ten drops from random places near the bomb. The drops of a
 * group are spread evenly over half a turn around that line, with a small random part, and
 * lifted a little. Some of them remember the bomb and get the update that lets them touch
 * the scenery.
 *
 * As in the retail code, it tests twice whether the camera has been updated: to see whether
 * there is a camera matrix, and to get it.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/levels/01_pokitaru/LEVEL_01_137D28.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct SoundHandle SoundHandle;

typedef struct Particle {
    void (*update)(struct Particle *self); /* 0x00 */
    char pad_04[0x58];
    Moby *bomb;                     /* 0x5C */
} Particle;

/* The trails and the drops never exist at the same time. */
typedef union Work {
    struct {
        MATRIX4 rotation;
        VEC4 heading;
    } trail;
    struct {
        VEC4 start;
        MATRIX4 rotation;
        VEC4 velocity;
    } drop;
} Work;

extern unsigned char D_L30_0023EBA5;
extern MATRIX4 D_L30_002C37D8;
extern MATRIX4 D_L30_002A8CB0;
extern VEC3 D_L30_002A8D68;
extern const SoundHandle D_L30_0039DB28;
extern const unsigned int D_L30_002972E8[10];
extern const int D_L30_00297310[10];
extern const int D_L30_00297338[10];
extern const int D_L30_00297360[10];
extern int rand(void);
extern float sqrtf(float x);
extern void VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(MATRIX4 *out, float x, float y, float z, float angle);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *matrix, const VEC4 *vector);
extern void Acidbomb_SpriteUpdate__FP8Particle(Particle *self);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern void SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(unsigned int system, const VEC4 *pos, const VEC3 *velocity, float size, float growth, float life, float fade, float turn, float spin, unsigned int color, float alpha, int blend, unsigned int texture, float drag, int a, int b, int c);

extern void SimpleSpark_Spawn__FUcPC4VEC4T1fffUiUiffUcfUcb(
    int kind, const VEC4 *pos, const VEC4 *velocity, float size, float startScale, float endScale,
    unsigned int startColor, unsigned int endColor, float drag, float life, int fade, float spin,
    int flag, int force);

extern Particle *SparkSprite_SpawnEmu__FUiPC4VEC4T1ffffffUif14DRAW_BlendModeUibT13_iT13_(unsigned int system, const VEC4 *pos, const VEC4 *velocity, float size, float gravity, float life, float fade, float turn, float drag, unsigned int color, float alpha, int blend, unsigned int texture, int a, int b, int c, int d);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    if (D_L30_0023EBA5)
        return &D_L30_002C37D8;
    return 0;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void SetLength(VEC4 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 9.53674316e-07f)
        return;
    Scale(v, length / sqrtf(square));
}

static __inline__ float RandomRange(float low, float range)
{
    return rand() * 4.65661287e-10f * range + low;
}

static __inline__ float RandomScaled(float range)
{
    return rand() * 4.65661287e-10f * range;
}

static __inline__ float RandomSpread(float range)
{
    return rand() * 4.65661287e-10f * range - range * 0.5f;
}

static __inline__ void Follow(Particle *drop, Moby *bomb)
{
    drop->update = Acidbomb_SpriteUpdate__FP8Particle;
    drop->bomb = bomb;
}

static __inline__ void Flash(const VEC4 *pos, unsigned int color)
{
    SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(1, pos, &D_L30_002A8D68, 0.5f, 0.0f, 16.0f, 6.0f, 0.03f, 0.2f,
        color, 0.0f, 1, 0x11B, 0.0f, 1, 0, 0);
}

static __inline__ void Scatter(VEC4 *out, const Moby *moby)
{
    out->x = moby->matrix.pos.x + RandomRange(-0.6f, 1.2f);
    out->y = moby->matrix.pos.y + RandomRange(-0.6f, 1.2f);
    out->z = moby->matrix.pos.z + RandomRange(-0.6f, 1.2f);
}

void Acidbomb_Explode__FP4Moby(Moby *self)
{
    const MATRIX4 *camera;
    VEC4 direction;
    VEC4 position;
    Work work;
    float angle;
    float side;
    float step;
    unsigned int i;
    unsigned int j;
    unsigned int k;

    if (GetCameraMatrix() != 0)
        camera = GetCameraMatrix();
    else
        camera = &D_L30_002A8CB0;
    Subtract(&direction, &camera->pos, &self->matrix.pos);
    Scale(&direction, 0.25f);
    Add(&position, &self->matrix.pos, &direction);
    SetLength(&direction, 1.0f);
    Flash(&position, 0xFFA0FFA0);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L30_0039DB28, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    for (i = 0; i < 15; i++) {
        VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(&work.trail.rotation, direction.x, direction.y, direction.z, RandomScaled(6.2831853f) + -3.14159265f);
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&work.trail.heading, &work.trail.rotation, &camera->right);
        SimpleSpark_Spawn__FUcPC4VEC4T1fffUiUiffUcfUcb(0, &self->matrix.pos, &work.trail.heading, 0.24f, 1.0f, 0.2f, 0x8040FFA0, 0xA0FFA0,
            0.004f, 60.0f * (1.0f / 25.0f), 0, 1.0f, 3, 0);
    }
    side = 1.0f;
    angle = 0.0f;
    step = 0.314159274f;
    for (j = 0; j < 10; j++) {
        Particle *drop;

        Scatter(&work.drop.start, self);
        VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(&work.drop.rotation, direction.x, direction.y, direction.z, angle + RandomSpread(0.174532935f));
        angle -= step;
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&work.drop.velocity, &work.drop.rotation, &camera->right);
        Scale(&work.drop.velocity, 0.1f);
        work.drop.velocity.y += 0.09f;
        drop = SparkSprite_SpawnEmu__FUiPC4VEC4T1ffffffUif14DRAW_BlendModeUibT13_iT13_(0, &work.drop.start, &work.drop.velocity, 0.15f, 0.01f, 66.0f, 4.0f, side * 0.03f, 0.03f, 0xFF80FF40, 1.0f, 3, 0xE9, 1, 0, 0, 0);
        side = -side;
        if (j == 0 || j == 9) {
            if (drop != 0)
                Follow(drop, self);
        }
    }
    angle = 0.0f;
    for (k = 0; k < 10; k++) {
        Particle *drop;

        Scatter(&work.drop.start, self);
        VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(&work.drop.rotation, direction.x, direction.y, direction.z, angle + RandomSpread(0.174532935f));
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&work.drop.velocity, &work.drop.rotation, &camera->right);
        Scale(&work.drop.velocity, 0.04f);
        work.drop.velocity.y += 0.08f;
        drop = SparkSprite_SpawnEmu__FUiPC4VEC4T1ffffffUif14DRAW_BlendModeUibT13_iT13_(D_L30_00297360[k], &work.drop.start, &work.drop.velocity, 0.5f, 0.01f, 66.0f, 4.0f, side * 0.03f, 0.03f, D_L30_002972E8[k], 1.0f, D_L30_00297338[k], D_L30_00297310[k], 0, 0, 0, 0);
        if (drop != 0 && k != 4 && k != 6)
            Follow(drop, self);
        angle -= step;
        side = -side;
    }
}
