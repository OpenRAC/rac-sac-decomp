/* JackHat_Bounce__FP4MobyPC4VEC2 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the hat on a new path in the given direction and plays its bounce sound.
 * Returns 0 when the hat has no bounce left.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;

typedef struct Cubic { float a, b, c, d; } Cubic;
typedef struct Cubic3D { Cubic x, y, z; } Cubic3D;

/* What a thrown hat keeps. */
typedef struct JackHat {
    Cubic3D path;               /* 0x00 */
    VEC2 endStep;               /* 0x30 */
    char ribbon[0x1C];          /* 0x38 */
    struct Moby *target;        /* 0x54 */
    struct Moby *owner;         /* 0x58 */
    float height;               /* 0x5C */
    float field_60;             /* 0x60 */
    float speed;                /* 0x64 */
    float timeScale;            /* 0x68 */
    float field_6C;             /* 0x6C */
    int leadTime;               /* 0x70 */
    int sound;                  /* 0x74 */
    VEC3 axis;                  /* 0x78 */
    float rotation[4];          /* 0x84 */
    int life;                   /* 0x94 */
} JackHat;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x04];
    struct MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x0D];
    void *params;               /* 0x54 */
    JackHat *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

typedef struct SOUND_ASSET_HANDLE { unsigned int word_00, word_04; } SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L11_003C92D0;
extern int JackHat_NewEndDir__FP4MobyP4VEC2(Moby *moby, VEC2 *out);
extern void JackHat_CalcPath__FP4MobyPC4VEC3PC4VEC2T2(Moby *moby, const VEC3 *start, const VEC2 *startDir, const VEC2 *endDir);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

int JackHat_Bounce__FP4MobyPC4VEC2(Moby *moby, const VEC2 *dir)
{
    VEC2 endDir;

    if (JackHat_NewEndDir__FP4MobyP4VEC2(moby, &endDir)) {
        JackHat_CalcPath__FP4MobyPC4VEC3PC4VEC2T2(moby, &moby->pos, dir, &endDir);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L11_003C92D0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        return 1;
    }
    return 0;
}
