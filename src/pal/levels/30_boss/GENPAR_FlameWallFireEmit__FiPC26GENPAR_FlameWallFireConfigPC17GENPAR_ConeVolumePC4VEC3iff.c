/* GENPAR_FlameWallFireEmit__FiPC26GENPAR_FlameWallFireConfigPC17GENPAR_ConeVolumePC4VEC3iff -- 3428 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the flames of a wall of fire inside a cone. Each flame gets a random life, size, color and
 * turning speed; it follows the velocity of the caller and is pushed away from the tip of the cone.
 * The second routine belongs to the fire of the Kingpin's cane, declared next in the module: it moves,
 * turns and draws its particles, with an alpha that falls with the life left.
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
    DrawObj obj3D[0x500];
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x500];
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

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
    VEC3 front;                             /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateAndTesselateContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern float cosf(float x);
extern float floorf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern struct DRAW_Card *DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);

/* Lets the manager drop some of the draw objects while a system is drawn. */
static __inline__ void StartDropping(DrawObjManager *mgr, float rate)
{
    mgr->dropObjs = 1;
    mgr->dropRate = rate;
}

static __inline__ void StopDropping(DrawObjManager *mgr)
{
    mgr->dropObjs = 0;
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* The sine of an angle of [-pi, pi] whose cosine is known. */
static __inline__ float SinFromCos(float angle, float c)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

/* Packs four float channels into an ABGR colour. */
static __inline__ unsigned int PackColor(float r, float g, float b, float a)
{
    unsigned int color = (int)a << 24;

    color |= (int)b << 16;
    color |= (int)g << 8;
    color |= (int)r;
    return color;
}

typedef struct GENPAR_FlameWallFireConfig {
    float minLife;                          /* 0x00 */
    char pad_04[0x4];
    float minSize;                          /* 0x08 */
    char pad_0C[0xC];
    unsigned int minColor;                  /* 0x18 */
    unsigned int maxColor;                  /* 0x1C */
    float minSpeed;                         /* 0x20 */
    char pad_24[0x4];
    float minPitch;                         /* 0x28 */
    char pad_2C[0x8];
    float lifeScale;                        /* 0x34 */
    float sizeScale;                        /* 0x38 */
    char pad_3C[0xC];
    float speedScale;                       /* 0x48 */
    float pitchScale;                       /* 0x4C */
} GENPAR_FlameWallFireConfig;

typedef struct GENPAR_ConeVolume {
    VEC3 axisX;                             /* 0x00 */
    VEC3 axisY;                             /* 0x0C */
    VEC3 axisZ;                             /* 0x18 */
    VEC3 apex;                              /* 0x24 */
    char pad_30[4];
    float minDistance;                      /* 0x34 */
    float maxDistance;                      /* 0x38 */
    float minTurn;                          /* 0x3C */
    float maxTurn;                          /* 0x40 */
    float distanceScale;                    /* 0x44 */
    float spreadScale;                      /* 0x48 */
    float turnScale;                        /* 0x4C */
} GENPAR_ConeVolume;

typedef struct FlameWallFireParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_FlameWallFireConfig *config; /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosYaw;                           /* 0x24 */
    float sinYaw;                           /* 0x28 */
    float cosPitch;                         /* 0x2C */
    float sinPitch;                         /* 0x30 */
    unsigned int color;                     /* 0x34 */
} FlameWallFireParticle;

/* Brings an angle that is at most one turn out of range back to -pi..pi. */
static __inline__ float NormalizeAngle(float angle)
{
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

void GENPAR_FlameWallFireEmit__FiPC26GENPAR_FlameWallFireConfigPC17GENPAR_ConeVolumePC4VEC3iff(int system, const GENPAR_FlameWallFireConfig *config, const GENPAR_ConeVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float minLife = config->minLife;
    float lifeScale = config->lifeScale;
    float minSize = config->minSize;
    float sizeScale = config->sizeScale;
    float minPitch = config->minPitch;
    float pitchScale = config->pitchScale;
    float red = (float)(config->minColor & 0xFFu);
    float green = (float)((config->minColor >> 8) & 0xFFu);
    float blue = (float)((config->minColor >> 16) & 0xFFu);
    float alpha = (float)((config->minColor >> 24) & 0xFFu);
    float redEnd = (float)(config->maxColor & 0xFFu);
    float greenEnd = (float)((config->maxColor >> 8) & 0xFFu);
    float blueEnd = (float)((config->maxColor >> 16) & 0xFFu);
    float alphaEnd = (float)((config->maxColor >> 24) & 0xFFu);
    float redScale = (redEnd - red) * 4.656613e-10f;
    float greenScale = (greenEnd - green) * 4.656613e-10f;
    float blueScale = (blueEnd - blue) * 4.656613e-10f;
    float alphaScale = (alphaEnd - alpha) * 4.656613e-10f;
    float minSpeed = config->minSpeed;
    float speedScale = config->speedScale;
    float minDistance = volume->minDistance;
    float distanceScale = volume->distanceScale;
    float spreadScale = volume->spreadScale;
    float minTurn = volume->minTurn;
    float turnScale = volume->turnScale;
    float apexX = volume->apex.x;
    float apexY = volume->apex.y;
    float apexZ = volume->apex.z;
    float m00 = volume->axisX.x;
    float m01 = volume->axisX.y;
    float m02 = volume->axisX.z;
    float m10 = volume->axisY.x;
    float m11 = volume->axisY.y;
    float m12 = volume->axisY.z;
    float m20 = volume->axisZ.x;
    float m21 = volume->axisZ.y;
    float m22 = volume->axisZ.z;
    float start = time;
    int count;

    /* The retail code draws a first random number and does not use it. */
    rand();
    while (wanted > 0) {
        FlameWallFireParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        FlameWallFireParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, life, decay, size, age, yaw, pitch, cosYaw, sinYaw, cosPitch, sinPitch;
            float posX, posY, posZ, velX, velY, velZ, speed;
            float distance, turn, spread, cosTurn, sinTurn, cosSpread, sinSpread, alongX, alongY, dirX, dirY, dirZ;
            float r, g, b, a;

            age = 1.0f - start;
            random = (float)rand();
            life = minLife + lifeScale * random;
            decay = 1.0f / life;
            p->decay = decay;
            random = (float)rand();
            size = minSize + sizeScale * random;
            velX = velocity->x;
            velY = velocity->y;
            velZ = velocity->z;
            posX = apexX + velX * age;
            posY = apexY + velY * age;
            posZ = apexZ + velZ * age;
            random = (float)rand();
            distance = minDistance + distanceScale * random;
            random = (float)rand();
            turn = NormalizeAngle(minTurn + turnScale * random);
            cosTurn = cosf(turn);
            sinTurn = SinFromCos(turn, cosTurn);
            random = (float)rand();
            /* The smallest spread is zero; the retail code adds it all the same. */
            spread = spreadScale * random + 0.0f;
            cosSpread = cosf(spread);
            sinSpread = SinFromCos(spread, cosSpread);
            alongX = cosTurn * sinSpread;
            alongY = sinTurn * sinSpread;
            dirX = cosSpread * m20 + alongY * m10 + alongX * m00;
            dirY = cosSpread * m21 + alongY * m11 + alongX * m01;
            dirZ = cosSpread * m22 + alongY * m12 + alongX * m02;
            posX += dirX * distance;
            posY += dirY * distance;
            posZ += dirZ * distance;
            random = (float)rand();
            speed = minSpeed + speedScale * random;
            velX += dirX * speed;
            velY += dirY * speed;
            velZ += dirZ * speed;
            random = (float)rand();
            yaw = random * 2.9258362e-09f + -3.1415927f;
            random = (float)rand();
            pitch = minPitch + pitchScale * random;
            random = (float)rand();
            pitch *= 1.0f - 2.0f * floorf(random * 4.656613e-10f + 0.5f);
            cosYaw = cosf(yaw);
            sinYaw = SinFromCos(yaw, cosYaw);
            cosPitch = cosf(pitch);
            sinPitch = SinFromCos(pitch, cosPitch);
            p->cosYaw = cosYaw * size;
            p->sinYaw = sinYaw * size;
            p->cosPitch = cosPitch;
            p->sinPitch = sinPitch;
            SetVec3(&p->pos, posX, posY, posZ);
            SetVec3(&p->velocity, velX, velY, velZ);
            start += timeStep;
            random = (float)rand();
            r = red + random * redScale;
            random = (float)rand();
            g = green + random * greenScale;
            random = (float)rand();
            b = blue + random * blueScale;
            random = (float)rand();
            a = alpha + random * alphaScale;
            p->config = config;
            p->color = PackColor(r, g, b, a);
            p->life = 1.0f - age * decay;
        }
        wanted -= count;
    }
}

typedef struct GENPAR_KingpinCaneFireConfig {
    char pad_00[0xC];
    float size;                             /* 0x0C */
    char pad_10[0x14];
    float decay;                            /* 0x24 */
    char pad_28[0x4];
    unsigned int color;                     /* 0x2C */
    float alpha;                            /* 0x30 */
} GENPAR_KingpinCaneFireConfig;

typedef struct KingpinCaneFireParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_KingpinCaneFireConfig *config; /* 0x10 */
    VEC3 velocity;                          /* 0x14 */
    float cosA, sinA;                       /* 0x20 */
    float cosStep, sinStep;                 /* 0x28 */
} KingpinCaneFireParticle;

/* Updates and draws the fire of the cane. */
static int func_L30_13C720(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

    StartDropping(_14DrawObjManager$s_singletonInstance.instance, 50.0f);
    render = context->render;
    limitX = render->limitX;
    limitY = render->limitY;
    scaleX = render->scaleX;
    scaleY = render->scaleY;
    m00 = render->m[0][0];
    m01 = render->m[0][1];
    m03 = render->m[0][3];
    m10 = render->m[1][0];
    m11 = render->m[1][1];
    m13 = render->m[1][3];
    m20 = render->m[2][0];
    m21 = render->m[2][1];
    m23 = render->m[2][3];
    m30 = render->m[3][0];
    m31 = render->m[3][1];
    m33 = render->m[3][3];
    for (node = group->next; node != group; node = node->next) {
        KingpinCaneFireParticle *p = (KingpinCaneFireParticle *)node->data + node->first;
        KingpinCaneFireParticle *end = p + node->count;

        do {
            const GENPAR_KingpinCaneFireConfig *config = p->config;
            float life = p->life - config->decay;
            float velX, velY, velZ, posX, posY, posZ;
            float c, s, ss, cs, cosA, sinA, size;
            float x, y, w, inv, scaled, screenX, screenY, halfW, halfH, sinH, cosH, extentX, extentY;
            unsigned int color;
            VEC3 pos;

            if (life < 0.0f) {
                end--;
                *p = *end;
                continue;
            }
            p->life = life;
            velX = p->velocity.x;
            velY = p->velocity.y;
            velZ = p->velocity.z;
            posX = p->pos.x + velX;
            posY = p->pos.y + velY;
            posZ = p->pos.z + velZ;
            p->pos.x = posX;
            p->pos.y = posY;
            p->pos.z = posZ;
            ss = p->sinStep;
            cs = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = cs * c - ss * s;
            sinA = cs * s + ss * c;
            size = config->size;
            p->cosA = cosA;
            p->sinA = sinA;
            /* Skip the card when it is behind the camera or completely off screen. */
            do {
                x = posX * m00 + posY * m10 + posZ * m20 + m30;
                y = posX * m01 + posY * m11 + posZ * m21 + m31;
                w = posX * m03 + posY * m13 + posZ * m23 + m33;
                if (w < 0.1f)
                    goto next;
                inv = 1.0f / w;
                scaled = size * inv;
                screenX = x * inv;
                screenY = y * inv;
                halfW = scaleX * scaled;
                halfH = scaleY * scaled;
                extentX = fabsf(screenX) - fabsf(cosA * halfW) - fabsf(sinA * halfW);
                sinH = sinA * halfH;
                cosH = cosA * halfH;
                extentY = fabsf(screenY) - fabsf(sinH) - fabsf(cosH);
                if (limitX < extentX || limitY < extentY)
                    goto next;
            } while (0);
            color = config->color | ((int)(config->alpha * life) << 24);
            SetVec3(&pos, posX, posY, posZ);
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                0.5f, 0.5f, color, cosA, sinA, 0, 0.0f, 1.0f, 0.0f, 1.0f);
        next:
            p++;
        } while (p != end);
        node->count = end - ((KingpinCaneFireParticle *)node->data + node->first);
    }
    StopDropping(_14DrawObjManager$s_singletonInstance.instance);
    return 0;
}
