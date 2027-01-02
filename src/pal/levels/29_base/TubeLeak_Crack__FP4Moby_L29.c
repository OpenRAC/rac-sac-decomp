/* TubeLeak_Crack__FP4Moby -- 492 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Cracks the tube: the first crack shows the help message and marks the linked
 * tubes, then the leak sound plays and two sprays of particles leave the tube
 * along its up vector.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct GENPAR_SphereVolume {
    VEC3 center;                /* 0x00 */
    float radius;               /* 0x0C */
    float maxRadius;            /* 0x10 */
    float radiusStep;           /* 0x14 */
} GENPAR_SphereVolume;

struct Moby;

typedef struct TubeLeakParams {
    char pad_00[0x8];
    struct Moby *tubes[3];      /* 0x08 */
} TubeLeakParams;

typedef struct TubeLeakState {
    char pad_00[0x14];
    unsigned int leakSound;     /* 0x14 */
} TubeLeakState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                    /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    TubeLeakParams *params;     /* 0x54 */
    TubeLeakState *state;       /* 0x58 */
} Moby;

extern const char D_L29_002BE228[];
extern char D_L29_0027F918[];
extern int D_L29_0027F890;
extern int D_L29_0027F894;
extern SOUND_ASSET_HANDLE D_L29_003C4F88;

extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(int system, const void *config, const GENPAR_SphereVolume *volume, const VEC3 *velocity, int count, float a, float b);

/* Shows a help message even when it was shown before. */
#define SHOW_HELP_AGAIN(text, id) do { \
    HUDHELP_ForgetHelpWasShown__Fi(id); \
    HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
} while (0)

static __inline__ void InitSphereVolume(GENPAR_SphereVolume *volume, const VEC3 *center, float radius, float maxRadius)
{
    volume->center.x = center->x;
    volume->center.y = center->y;
    volume->center.z = center->z;
    volume->radius = radius;
    volume->maxRadius = maxRadius;
    volume->radiusStep = volume->maxRadius - volume->radius;
}

static __inline__ void ScaleVec(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

void TubeLeak_Crack__FP4Moby(Moby *self)
{
    TubeLeakParams *params = self->params;
    TubeLeakState *state = self->state;
    GENPAR_SphereVolume volume;
    VEC3 velocity;
    unsigned int i;

    if (self->mode == 2) {
        self->mode = 3;
    } else if (self->mode == 0) {
        SHOW_HELP_AGAIN(D_L29_002BE228, -0xAE);
        self->mode = 1;
        for (i = 0; i < 3; i++) {
            if (params->tubes[i] != 0) {
                params->tubes[i]->mode = 2;
            }
        }
    } else {
        return;
    }

    if (SOUND_IsHandleValid__FUi(state->leakSound)) {
        state->leakSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003C4F88, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    InitSphereVolume(&volume, &self->pos, 0.0f, 0.0f);
    ScaleVec(&velocity, &self->up, 5.0f * (1.0f / 25.0f));
    GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(D_L29_0027F890, D_L29_0027F918, &volume, &velocity, 10, 0.0f, 0.0f);
    GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(D_L29_0027F894, D_L29_0027F918, &volume, &velocity, 10, 0.0f, 0.0f);
}
