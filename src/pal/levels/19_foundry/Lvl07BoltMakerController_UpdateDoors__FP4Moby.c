/* Lvl07BoltMakerController_UpdateDoors__FP4Moby -- 1788 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Keeps the two conveyors of the bolt maker running and works its two doors in turn: waits, drops a pile
 * of bolts on the conveyor, raises the door, waits, and lowers it again with a sound.
 *
 * As in the retail code, the fourth components of the measured scale and of the matrix rows copied to the
 * render objects of the doors are never set.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef union AVec3 {
    u128 q;
    VEC3 v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];                   /* 0x00 */
} AMtx;

typedef struct Color { unsigned char r, g, b, a; } Color;

typedef struct ApeDef {
    char pad_00[0x60];
    int kind;                       /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0xC];
    void *vtable;                   /* 0x0C */
    AMtx matrix;                    /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                    /* 0x90 */
    unsigned long flags : 34;       /* 0xA0 */
    unsigned long hasScale : 1;
    unsigned long moreFlags : 6;
    unsigned long opacity : 8;
    unsigned long lastFlags : 15;
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
    char pad_D0[0x48];
    int lightMask;                  /* 0x118 */
    char pad_11C[0x14];
    Color tint;                     /* 0x130 */
} ApeObj;

extern const AVec3 _10AVec3Const$ONE;
extern AVec3 *__aml__5AVec3f(AVec3 *self, float scale);
extern void Dirty__6ApeObj(ApeObj *self);

static __inline__ AVec3 *Row(const AMtx *self, int i)
{
    return (AVec3 *)&self->row[i];
}

static __inline__ void SetVector(AVec3 *out, float x, float y, float z)
{
    out->v.x = x;
    out->v.y = y;
    out->v.z = z;
}

static __inline__ void SetFrom(AVec3 *out, const VEC4 *in)
{
    SetVector(out, in->x, in->y, in->z);
}

static __inline__ void SetMatrix(AMtx *out, const MATRIX4 *in)
{
    SetFrom(Row(out, 0), &in->row[0]);
    SetFrom(Row(out, 1), &in->row[1]);
    SetFrom(Row(out, 2), &in->row[2]);
    SetFrom(Row(out, 3), &in->row[3]);
}

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
{
    u128 r0 = in->row[0].q;
    u128 r1 = in->row[1].q;
    u128 r2 = in->row[2].q;
    u128 r3 = in->row[3].q;

    out->row[0].q = r0;
    out->row[1].q = r1;
    out->row[2].q = r2;
    out->row[3].q = r3;
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Unit(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNear(float a, float b, float tolerance)
{
    Bool result;

    result.value = EeAbs(a - b) < tolerance;
    return result;
}

static __inline__ Bool IsNearVec3(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool result;

    result.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value &&
                   IsNear(a->v.z, b->v.z, tolerance).value;
    return result;
}

static __inline__ void SetScale(ApeObj *self, const AVec3 *scale)
{
    self->scale.q = scale->q;
    self->hasScale = !IsNearVec3(&self->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(self);
}

static __inline__ void SetObjectMatrix(ApeObj *self, const AMtx *matrix)
{
    CopyMatrix(&self->matrix, matrix);
    Dirty__6ApeObj(self);
}

/* Splits the length of the axes from the matrix: the object keeps the two apart. */
static __inline__ void PlaceObject(ApeObj *self, const MATRIX4 *world)
{
    AVec3 scale;
    AMtx matrix;
    AMtx copy;
    int scaled = 0;

    SetMatrix(&copy, world);
    CopyMatrix(&matrix, &copy);
    scale.v.x = Dot(Row(&matrix, 0), Row(&matrix, 0));
    scale.v.y = Dot(Row(&matrix, 1), Row(&matrix, 1));
    scale.v.z = Dot(Row(&matrix, 2), Row(&matrix, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Unit(Row(&matrix, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Unit(Row(&matrix, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Unit(Row(&matrix, 2));
    }
    if (scaled) {
        SetScale(self, &scale);
    } else if (self->def->kind == 0x6B11F90E) {
        SetScale(self, &_10AVec3Const$ONE);
    }
    SetObjectMatrix(self, &matrix);
}

typedef struct Moby {
    MATRIX4 mat;                    /* 0x00 */
    void *cls;                      /* 0x40 */
    char unk_44;
    unsigned char state;            /* 0x45 */
    unsigned char unk_46;           /* 0x46 */
    unsigned char unk_47;
    void *anim;                     /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    int unk_50;
    void *config;                   /* 0x54 */
    void *vars;                     /* 0x58 */
    int unk_5C[2];
    int flags;                      /* 0x64 */
    unsigned int color;             /* 0x68 */
    unsigned int shownColor;        /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short lights;          /* 0x74 */
    unsigned short unk_76;
    unsigned char frame;            /* 0x78: of the animation */
    char unk_79[2];
    unsigned char section;          /* 0x7B */
    int unk_7C;
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    int words[2];
} SOUND_ASSET_HANDLE;

extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int positional, float range, unsigned char number, int looped);

static __inline__ VEC3 *Position(Moby *moby)
{
    return (VEC3 *)&moby->mat.row[3];
}

static __inline__ VEC3 *Forward(Moby *moby)
{
    return (VEC3 *)&moby->mat.row[2];
}

/* A piece of level geometry; its render object is at another offset than that of a moby. */
typedef struct Tie {
    MATRIX4 mat;                    /* 0x00 */
    char pad_40[8];
    ApeObj *object;                 /* 0x48 */
} Tie;

typedef struct TieLink {
    Tie *tie;                       /* 0x00 */
} TieLink;

typedef struct DoorsConfig {
    TieLink doors[2];               /* 0x00 */
    Moby *conveyors[2];             /* 0x08 */
    Moby *spawns[2];                /* 0x10 */
} DoorsConfig;

typedef struct DoorsVars {
    int state;                      /* 0x00 */
    unsigned char door;             /* 0x04 */
    float timer;                    /* 0x08 */
    float height;                   /* 0x0C */
} DoorsVars;

extern SOUND_ASSET_HANDLE D_L19_003BEF80;
extern Moby *Lvl07PileOfLucre_Spawn__FP4VEC3P4MobyPC4VEC3(VEC3 *position, Moby *carrier, const VEC3 *travel);

static __inline__ void PlaceTie(const TieLink *link)
{
    if (link->tie->object != 0) {
        PlaceObject(link->tie->object, &link->tie->mat);
    }
}

void Lvl07BoltMakerController_UpdateDoors__FP4Moby(Moby *moby)
{
    DoorsConfig *config = moby->config;
    DoorsVars *vars = moby->vars;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 2; i++) {
        config->conveyors[i]->frame += 9;
    }
    switch (vars->state) {
    case 0:
        vars->timer += 1.0f;
        if (vars->timer > 0.3f * 25.0f) {
            Moby *spawn = config->spawns[vars->door];

            Lvl07PileOfLucre_Spawn__FP4VEC3P4MobyPC4VEC3(Position(spawn), config->conveyors[vars->door], Forward(spawn));
            vars->timer = 0.0f;
            vars->state = 1;
        }
        break;
    case 1: {
        float top;

        config->doors[vars->door].tie->mat.row[3].y += 0.1f;
        top = vars->height + 1.5f;
        if (config->doors[vars->door].tie->mat.row[3].y > top) {
            config->doors[vars->door].tie->mat.row[3].y = top;
            vars->state = 2;
        }
        break;
    }
    case 2:
        vars->timer += 1.0f;
        if (vars->timer > 0.75f * 25.0f) {
            vars->timer = 0.0f;
            vars->state = 3;
        }
        break;
    case 3:
        config->doors[vars->door].tie->mat.row[3].y -= 0.2f;
        if (config->doors[vars->door].tie->mat.row[3].y < vars->height) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L19_003BEF80, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            config->doors[vars->door].tie->mat.row[3].y = vars->height;
            vars->state = 0;
            vars->timer = 0.0f;
            vars->door ^= 1;
        }
        break;
    }
    for (j = 0; j < 2; j++) {
        PlaceTie(&config->doors[j]);
    }
}
