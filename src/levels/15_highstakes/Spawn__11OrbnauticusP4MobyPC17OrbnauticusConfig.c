/* Spawn__11OrbnauticusP4MobyPC17OrbnauticusConfig -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches the effect to a moby and a configuration through its virtual AttachEffect
 * method, resets the texture scroll and plays the effect's sound at the configured position.
 * The result of AttachEffect is not used.
 */

typedef struct Moby Moby;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct UV {
    float u;
    float v;
} UV;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char data[8];
} SOUND_ASSET_HANDLE;

typedef struct OrbnauticusConfig {
    float scale;                    /* 0x00 */
    unsigned int color;             /* 0x04 */
    UV scrollSpeed;                 /* 0x08 */
    VEC3 pos;                       /* 0x10 */
} OrbnauticusConfig;

typedef struct OrbnauticusVtbl {
    char pad_00[0x18];
    short attachDelta;              /* 0x18 */
    short attachIndex;              /* 0x1A */
    int (*attachEffect)(void *self, Moby *moby);        /* 0x1C */
} OrbnauticusVtbl;

typedef struct Orbnauticus {
    char pad_00[0x8];
    const OrbnauticusVtbl *vtable;  /* 0x08 */
    const OrbnauticusConfig *config;        /* 0x0C */
    UV scroll;                      /* 0x10 */
    unsigned int sound;             /* 0x18 */
    Moby *moby;                     /* 0x1C */
} Orbnauticus;

extern SOUND_ASSET_HANDLE D_L15_0039B748;

extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *handle, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);

void Spawn__11OrbnauticusP4MobyPC17OrbnauticusConfig(Orbnauticus *self, Moby *moby, const OrbnauticusConfig *config)
{
    self->config = config;
    self->moby = moby;
    self->vtable->attachEffect((char *)self + self->vtable->attachDelta, moby);
    self->scroll.u = 0.0f;
    self->scroll.v = 0.0f;
    self->sound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &D_L15_0039B748, &config->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}
