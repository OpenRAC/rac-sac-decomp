/* GCSHIP_WeaponPostMotionUpdate__Fv -- 1156 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the weapon effects of the player's ship after it has moved: bullet trails from
 * its fourteen guns, the flash and speed of the charged shot, or the laser, and the sound
 * that belongs to each.
 */

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y; } AVec2;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct { u128 q; } AVec3;
typedef struct { AVec3 row[4]; } AMtx;
struct AglTexture;

typedef struct TexVtbl {
    char pad_00[0x10];
    short relDelta;                         /* 0x10 */
    short relIndex;
    void (*release)(void *self);            /* 0x14 */
} TexVtbl;

typedef struct AglTexture {
    short refCount;                         /* 0x00 */
    char pad_02[0xA];
    TexVtbl *vtbl;                          /* 0x0C */
    char pad_10[4];
    int id;                                 /* 0x14 */
    char pad_18[0x18];
    unsigned int hash;                      /* 0x30 */
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
} AglTexture;

typedef struct DrawVert {
    AVec3 pos;                              /* 0x00 */
    AVec2 uv;                               /* 0x10 */
    APERGBA color;                          /* 0x18 */
    int pad_1C;
} DrawVert;

typedef struct DrawObj {
    DrawVert *verts;                        /* 0x00 */
    AglTexture *texture;                    /* 0x04 */
    APERGBA color;                          /* 0x08 */
    AglTexture *material;                   /* 0x0C */
    char *mesh;                             /* 0x10 */
    short nVerts;                           /* 0x14 */
    short pad_16;
    AMtx *mtx;                              /* 0x18 */
    unsigned char scissor;                  /* 0x1C */
    unsigned char layer;                    /* 0x1D */
    unsigned char prim;                     /* 0x1E */
    unsigned char format;                   /* 0x1F */
    struct {
        unsigned int colored : 1;
        unsigned int is2D : 1;
        unsigned int f2 : 1;
        unsigned int scissorOn : 1;
        unsigned int scissorFirst : 1;
        unsigned int scissorLast : 1;
        unsigned int f6 : 1;
        unsigned int rest : 25;
    } flags;                                /* 0x20 */
} DrawObj;

typedef struct BinMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    unsigned short elemSize;                /* 0x04 */
    void *f08;                              /* 0x08 */
    const char *name;                       /* 0x0C */
    void *data;                             /* 0x10 */
    unsigned int flags;                     /* 0x14 */
    int f18;                                /* 0x18 */
} BinMap;

typedef struct Scissor {
    unsigned short x, y, w, h;
} Scissor;

typedef struct StreamTxt {
    int id;                                 /* 0x00 */
    AglTexture *texture;                    /* 0x04 */
} StreamTxt;

typedef struct StreamTable {
    const char **names;                     /* 0x00 */
    unsigned short count;                   /* 0x04 */
} StreamTable;

typedef struct DrawObjManager {
    int tex0;                               /* 0x00 */
    int tex1;                               /* 0x04 */
    DrawObj obj3D[0x300];
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x300];
    BinMap materials;
    short n3D;
    short n2D;
    unsigned short nMesh;
    short nMtx;
    DrawVert vert[0x1800];
    int nVert;                              /* +0x00 */
    AglTexture *defMaterial;                /* +0x04 */
    AglTexture *material2D;                 /* +0x08 */
    void *m0C;
    void *m10;
    void *m14;
    void *m18;
    AglTexture *hackMaterial2D;             /* +0x1C */
    AglTexture *plainMaterial;              /* +0x20 */
    void *m24;
    void *m28;
    BinMap textures;
    char *meshStart;                        /* +0x48 */
    char *meshEnd;                          /* +0x4C */
    char *meshCur;                          /* +0x50 */
    char *meshTop;                          /* +0x54 */
    int fontTex[2];                         /* +0x58 */
    AglTexture *mapHidden;                  /* +0x60 */
    AglTexture *mapReveal;                  /* +0x64 */
    unsigned char levelLoaded;              /* +0x68 */
    unsigned char b69, b6A, b6B;
    int w6C;
    int w70;
    unsigned char b74;
    int w78;
    int w7C;
    unsigned char b80, b81, b82;
    APERGBA hackColor;                      /* +0x83 */
    unsigned char useHackColor;             /* +0x87 */
    unsigned char useHackMaterial;          /* +0x88 */
    unsigned char hackLayer;                /* +0x89 */
    unsigned char useHackLayer;             /* +0x8A */
    unsigned char vignette;                 /* +0x8B */
    Scissor scissor[8];                     /* +0x8C */
    unsigned char scissorOn;                /* +0xCC */
    unsigned char nScissor;                 /* +0xCD */
    unsigned short nScissored;              /* +0xCE */
    StreamTxt stream[2];                    /* +0xD0 */
    StreamTable streamTable[2];             /* +0xE0 */
    int wF0;
    AglTexture *hackInst[4];        /* +0xF4 */
    int hackMode;                           /* +0x104 */
    unsigned char dropObjs;                 /* +0x108 */
    float dropRate;                         /* +0x10C */
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;

static __inline__ DrawObj *GetLast2D(DrawObjManager *mgr)
{
    return mgr->n2D > 0 ? &mgr->obj2D[mgr->n2D - 1] : &mgr->obj2D[0];
}

typedef struct MATRIX43 { VEC3 right, up, forward, pos; } MATRIX43;
typedef struct MATRIX3 { VEC3 right, up, forward; } MATRIX3;
typedef struct GCSSOUND_Handle { int id[4]; } GCSSOUND_Handle;
typedef struct Moby Moby;

typedef struct GCSHIP {
    char pad_000[0x44];
    GCSSOUND_Handle gunSound;               /* 0x044 */
    GCSSOUND_Handle chargeSound;            /* 0x054 */
    char pad_064[0x38];
    MATRIX43 matrix;                        /* 0x09C */
    MATRIX43 previousMatrix;                /* 0x0CC */
    char pad_0FC[0x64];
    unsigned char weaponUpdated;            /* 0x160 */
    int weapon;                             /* 0x164 */
    float gunTime[14];               /* 0x168 */
    char pad_1A0[0x48];
    float animTime;                         /* 0x1E8 */
    char pad_1EC[8];
    Moby *laser;                            /* 0x1F4 */
} GCSHIP;

typedef struct GunAngles { float yaw, pitch; } GunAngles;

typedef struct GCSPAR_PlayerBulletTrailEmitter {
    VEC3 from;                              /* 0x00 */
    VEC3 to;                                /* 0x0C */
    VEC3 fromDirection;                     /* 0x18 */
    VEC3 toDirection;                       /* 0x24 */
    const void *config;                     /* 0x30 */
} GCSPAR_PlayerBulletTrailEmitter;

extern GCSHIP g_gcship;
extern const GunAngles D_L24_00227508[14 / 2];
extern const char D_L24_00227540[];
extern int D_L24_0035EEA0;
extern const VEC3 D_L24_0025C8E0;
extern float cosf(float x);
extern float sqrtf(float x);
extern float floorf(float x);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void EmitParticles__FiPC31GCSPAR_PlayerBulletTrailEmitteriff(int system, const GCSPAR_PlayerBulletTrailEmitter *emitter, int count, float first, float step);
extern int GCSSOUND_IsPlaying__FP15GCSSOUND_Handle(GCSSOUND_Handle *sound);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source, const VEC3 *pos, GCSSOUND_Handle *sound, unsigned char loop, unsigned char force);
extern void GCSSOUND_LoopFaderUpdate__FP15GCSSOUND_HandlePC4VEC3f(GCSSOUND_Handle *sound, const VEC3 *pos, float volume);
extern int GCSHIP_AnimGetActive__Fv(void);
extern void GCSHIP_AnimSetSpeed__Ff(float speed);
extern DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x, short y, short w, short h, unsigned int color);
extern void GCLASER_ControlDown__FP4Moby(Moby *laser);

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void EmitTrail(int system, const GCSPAR_PlayerBulletTrailEmitter *emitter, float *start, float step)
{
    float rate = 1.0f / step;
    float old = *start;
    float time = old + step;
    float count = floorf(time);

    if (count > 0.0f) {
        EmitParticles__FiPC31GCSPAR_PlayerBulletTrailEmitteriff(system, emitter, (int)count, (1.0f - old) * rate, rate);
        *start = time - count;
    } else {
        *start = time;
    }
}

void GCSHIP_WeaponPostMotionUpdate__Fv(void)
{
    float volume = 0.0f;

    switch (g_gcship.weapon) {
    case 0: {
        GCSPAR_PlayerBulletTrailEmitter emitter;
        int system = D_L24_0035EEA0;
        const MATRIX43 *previousMatrix = &g_gcship.previousMatrix;
        const MATRIX43 *matrix = &g_gcship.matrix;
        int i;

        emitter.config = D_L24_00227540;
        for (i = 0; i < 14; i++) {
            VEC3 direction;
            VEC3 offset = D_L24_0025C8E0;
            float yaw, pitch, cosYaw, sinYaw, cosPitch, sinPitch;
            int mirrored = !(i & 1);

            if (mirrored) {
                offset.x = -offset.x;
            }
            yaw = D_L24_00227508[i / 2].yaw;
            pitch = D_L24_00227508[i / 2].pitch;
            cosYaw = cosf(yaw);
            sinYaw = SineOf(yaw, cosYaw);
            cosPitch = cosf(pitch);
            sinPitch = SineOf(pitch, cosPitch);
            direction.x = cosPitch * sinYaw;
            direction.y = -sinPitch;
            direction.z = cosPitch * cosYaw;
            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&emitter.fromDirection, (const MATRIX3 *)previousMatrix, &direction);
            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&emitter.toDirection, (const MATRIX3 *)matrix, &direction);
            VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&emitter.from, previousMatrix, &offset);
            VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&emitter.to, matrix, &offset);
            EmitTrail(system, &emitter, &g_gcship.gunTime[i], 1.0f / 25.0f);
        }
        volume = 1.0f;
        if (!GCSSOUND_IsPlaying__FP15GCSSOUND_Handle(&g_gcship.gunSound)) {
            GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(6, &g_gcship.matrix.pos, &g_gcship.gunSound, 0, 0);
        }
        break;
    }
    case 1:
        if (GCSHIP_AnimGetActive__Fv() == 3) {
            float left = 1.0f - g_gcship.animTime;
            float cube = left * left * left;
            float flash = 1.0f - cube;
            float speed = cube * -3.5f + 4.0f;

            if (flash > 0.98f) {
                flash = (1.0f - flash) * 50.0f;
            } else {
                flash = flash * 1.0204082f;
            }
            if (HUD_DrawRectangleSimpleArea__FssssUi(0, 0, 480, 272, (unsigned int)(flash * 198.0f) << 24)) {
                GetLast2D(_14DrawObjManager$s_singletonInstance.instance)->flags.f6 = 1;
            }
            GCSHIP_AnimSetSpeed__Ff(speed);
        }
        if (!GCSSOUND_IsPlaying__FP15GCSSOUND_Handle(&g_gcship.chargeSound)) {
            GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(4, &g_gcship.matrix.pos, &g_gcship.chargeSound, 0, 0);
        }
        break;
    case 2:
        GCLASER_ControlDown__FP4Moby(g_gcship.laser);
        break;
    }
    GCSSOUND_LoopFaderUpdate__FP15GCSSOUND_HandlePC4VEC3f(&g_gcship.gunSound, &g_gcship.matrix.pos, volume);
    g_gcship.weaponUpdated = 1;
}
