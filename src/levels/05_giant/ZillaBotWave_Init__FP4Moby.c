/* ZillaBotWave_Init__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the shock wave up: constructs its projectile content, stores it as the current
 * wave and resets its speed, scale and sound.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct ProjectileContent {
    char pad_00[0x4];
    const void *vtable;             /* 0x04 */
} ProjectileContent;

typedef struct SoundHandle {
    int id;
} SoundHandle;

typedef struct WaveState {
    ProjectileContent content;      /* 0x00 */
    float speed;                    /* 0x08 */
    VEC2 unk_0C;                    /* 0x0C */
    float scale;                    /* 0x14 */
    SoundHandle sound;              /* 0x18 */
} WaveState;

typedef struct Moby {
    char pad_00[0x58];
    WaveState *state;               /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern Moby *D_L05_002038DC;
extern const VEC3 g_zeroVec3;
extern SoundHandle G_invalidSoundHandle;
extern const char _vt$17ProjectileContent[];

/* Constructs the content in place. */
static __inline__ ProjectileContent *Construct(ProjectileContent *content)
{
    if (content != 0) {
        content->vtable = _vt$17ProjectileContent;
    }
    return content;
}

static __inline__ void SetXZ(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->z;
}

int ZillaBotWave_Init__FP4Moby(Moby *self)
{
    WaveState *state = self->state;

    Construct(&state->content);
    D_L05_002038DC = self;
    state->speed = 2.0f;
    SetXZ(&state->unk_0C, &g_zeroVec3);
    self->timer = 0.0f;
    state->scale = 0.0f;
    state->sound = G_invalidSoundHandle;
    return 1;
}
