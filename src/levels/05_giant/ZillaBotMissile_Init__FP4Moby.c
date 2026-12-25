/* ZillaBotMissile_Init__FP4Moby -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a missile up: constructs its projectile content, enlarges it five times and
 * clears its phase and sound.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct ProjectileContent {
    char pad_00[0x4];
    const void *vtable;             /* 0x04 */
} ProjectileContent;

typedef struct MissileState {
    ProjectileContent content;      /* 0x00 */
    char pad_08[0x4];
    int sound;                      /* 0x0C */
} MissileState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x6];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    MissileState *state;            /* 0x58 */
} Moby;

extern int G_invalidSoundHandle;
extern const char _vt$17ProjectileContent[];

/* Constructs the content in place. */
static __inline__ ProjectileContent *Construct(ProjectileContent *content)
{
    if (content != 0) {
        content->vtable = _vt$17ProjectileContent;
    }
    return content;
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void ScaleAxes(MATRIX4 *m, float scale)
{
    Scale(&m->right, scale);
    Scale(&m->up, scale);
    Scale(&m->forward, scale);
}

int ZillaBotMissile_Init__FP4Moby(Moby *self)
{
    MissileState *state = self->state;

    Construct(&state->content);
    ScaleAxes(&self->matrix, 5.0f);
    self->phase = 0;
    state->sound = G_invalidSoundHandle;
    return 1;
}
