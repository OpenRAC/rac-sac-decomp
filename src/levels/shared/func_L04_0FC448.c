/* func_L04_0FC448 -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Launches Clank from his place to the target of the moby: the launch velocity
 * makes him rise to the given height above the target and come down on it. The
 * moby plays a sound, whose returned handle is not used.
 */

typedef struct Vec3 { float x, y, z; } Vec3;
typedef struct SoundHandle SoundHandle;

typedef struct Moby {
    char pad_00[0x30];
    Vec3 pos;               /* 0x30 */
    char pad_3C[0x18];
    void *params;           /* 0x54 */
} Moby;

typedef struct CLANK {
    char pad_00[0x30];
    Vec3 pos;               /* 0x30 */
} CLANK;

typedef struct LaunchParams {
    Moby *target;           /* 0x00 */
    float height;           /* 0x04 */
} LaunchParams;

extern float g_clank_jump_gravity;
extern const SoundHandle D_L04_003D0A90;
extern float sqrtf(float x);
extern void CLANK_Launch__FP5CLANKPC4VEC3(CLANK *clank, const Vec3 *velocity);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int loop, float distance, unsigned char priority, int follow);

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void func_L04_0FC448(Moby *self, CLANK *clank)
{
    LaunchParams *params = (LaunchParams *)self->params;
    float gravity = g_clank_jump_gravity;
    Vec3 velocity;
    Vec3 delta;
    float height;
    float rise;
    float fall;
    float rate;

    Sub(&delta, &params->target->pos, &clank->pos);
    height = delta.y + params->height;
    rise = sqrtf(height * 2.0f / gravity);
    fall = sqrtf(params->height * 2.0f / gravity);
    rate = 1.0f / (rise + fall);
    velocity.x = rate * delta.x;
    velocity.y = gravity * rise;
    velocity.z = rate * delta.z;
    CLANK_Launch__FP5CLANKPC4VEC3(clank, &velocity);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L04_003D0A90, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
