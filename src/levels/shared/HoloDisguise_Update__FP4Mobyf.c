/* HoloDisguise_Update__FP4Mobyf -- 2572 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the disguise the player wears: it is taken off when its time is over or when the player
 * does something else, follows the animations of the player, and is stretched while it changes.
 * The fourth components of the local matrix rows, and of the scale measured from them, are never
 * set; they are copied to the object with the others.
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

/* Vector, matrix and object types, and the placement of an object by a world matrix. */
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
    ApeObj *mesh;                   /* 0x48 */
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
    unsigned char unk_78;           /* 0x78 */
    char unk_79[2];
    unsigned char section;          /* 0x7B */
    int unk_7C;
} Moby;

extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recursive);

typedef struct State {
    int unk_00;
} State;

typedef struct StateMachine {
    int unk_00;
    State *current;                 /* 0x04 */
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *body;                     /* 0x260 */
    int unk_264;
    int flags;                      /* 0x268 */
    char pad_26C[0x148];
    Moby *weapon;                   /* 0x3B4 */
    char pad_3B8[0x6FC];
    StateMachine moves;             /* 0xAB4 */
    char pad_ABC[0x2C];
    State stateAE8;
    char pad_AEC[0xA0];
    State stateB8C;
    char pad_B90[8];
    State stateB98;
    char pad_B9C[0x5C];
    State stateBF8;
    char pad_BFC[8];
    State stateC04;
    char pad_C08[8];
    State stateC10;
    char pad_C14[0xD4];
    State stateCE8;
    char pad_CEC[0x54];
    StateMachine actions;           /* 0xD40 */
    char pad_D48[0x44];
    State stateD8C;
    char pad_D90[0x3C];
    State stateDCC;
    char pad_DD0[0x3C];
    State stateE0C;
    char pad_E10[0xC];
    State stateE1C;
    char pad_E20[0x2C];
    State stateE4C;
    char pad_E50[0x4C];
    State stateE9C;
    char pad_EA0[0x20];
    State stateEC0;
    char pad_EC4[0x50];
    State stateF14;
    char pad_F18[0x2C];
    State stateF44;
    char pad_F48[0x298];
    Moby *disguise;                 /* 0x11E0 */
} PLAYER;

typedef struct DisguiseAnims {
    char pad_00[0x3C];
    unsigned int stand;             /* 0x3C */
    unsigned int walk;              /* 0x40 */
    unsigned int run;               /* 0x44 */
} DisguiseAnims;

typedef struct DisguiseVars {
    const DisguiseAnims *anims;     /* 0x00 */
    int unk_04;
    float duration;                 /* 0x08 */
} DisguiseVars;

typedef struct ObjVtEntry {
    short delta;
    short index;
    void (*fn)(void *self);
} ObjVtEntry;

typedef struct ObjVtable {
    ObjVtEntry entries[3];
} ObjVtable;

extern PLAYER *g_pActivePlayer;
extern const char D_L01_002A7C48[];
extern float D_L01_0026BD58;
extern float D_L01_0026BD5C;
extern int rand(void);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern int WEAPON_PlayerHasFirstPersonHUD__FP6PLAYER(PLAYER *player);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int duration, int a, int b);
extern void HoloDisguise_Destroy__FP4Moby(Moby *moby);
extern void HUDHOLOMONOCLEBATTERY_SetProgress__Ff(float progress);
extern void HUDHOLOMONOCLEBATTERY_Show__FUi(unsigned int frames);
extern unsigned int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float time, int a, int b, float start);
extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int now);

/* What the player is doing: 0 when the disguise can stay on, 2 when an action takes it off. */
static __inline__ int PlayerActivity(PLAYER *player)
{
    if (player->actions.current == &player->stateD8C || player->actions.current == &player->stateDCC ||
        player->actions.current == &player->stateE0C || player->actions.current == &player->stateE1C ||
        player->actions.current == &player->stateF44 || player->actions.current == &player->stateE4C ||
        player->actions.current == &player->stateE9C || player->actions.current == &player->stateEC0 ||
        player->actions.current == &player->stateF14) {
        return 2;
    }
    if (player->moves.current == &player->stateB8C || player->moves.current == &player->stateBF8 ||
        player->moves.current == &player->stateC04 || player->moves.current == &player->stateCE8 ||
        player->moves.current == &player->stateB98 || player->moves.current == &player->stateAE8 ||
        player->moves.current == &player->stateC10) {
        return 0;
    }
    return 1;
}

static __inline__ int IsActive(const StateMachine *machine, const State *state)
{
    return machine->current == state;
}

/* Stretches the object: its height has its own factor. */
static __inline__ void Stretch(ApeObj *object, float width, float height)
{
    AVec3 scale;

    scale.q = object->scale.q;
    scale.v.x = width;
    scale.v.y = height;
    scale.v.z = width;
    SetScale(object, &scale);
}

static __inline__ void DestroyObject(Moby *moby)
{
    if (moby->object != 0) {
        ObjVtable *vtable = moby->object->vtable;

        vtable->entries[2].fn((char *)moby->object + vtable->entries[2].delta);
        moby->object = 0;
    }
}

void HoloDisguise_Update__FP4Mobyf(Moby *moby, float dt)
{
    DisguiseVars *vars = moby->vars;
    switch (moby->state) {
    case 0: {
        PLAYER *player = g_pActivePlayer;

        SetActiveState__12StateMachineP5State(&player->moves, &player->stateCE8);
        player->disguise = moby;
        moby->state = 1;
    }
    case 1: {
        PLAYER *player = g_pActivePlayer;

        moby->timer += dt;
        if (PlayerActivity(player) != 0) {
            HoloDisguise_Destroy__FP4Moby(moby);
            return;
        }
        if (moby->timer >= 0.8f) {
            player->body->flags |= 0x40;
            player->body->color = 0xFFFFFF;
            if (IsActive(&player->moves, &player->stateCE8)) {
                SetActiveState__12StateMachineP5State(&player->moves, &player->stateB8C);
            }
            D_L01_0026BD5C = D_L01_0026BD58;
            moby->state = 2;
            moby->timer = 0.0f;
        }
        break;
    }
    case 2: {
        PLAYER *player = g_pActivePlayer;
        int activity;
        unsigned int anim;
        unsigned int own;
        Bool done;

        if (player->weapon != 0) {
            player->weapon->flags |= 0x20;
        }
        player->flags |= 2;
        if (player->body->object != 0) {
            player->body->flags |= 0x20;
            SetVisible__6ApeObjbT1(player->body->object, 0, 0);
        }
        moby->flags = (moby->flags & ~0x20) | ((FIRSTPERSON_IsActive__FP6PLAYER(player) & 1) << 5);
        moby->timer += dt;
        activity = PlayerActivity(player);
        done.value = activity != 0 || moby->timer >= vars->duration;
        if (done.value) {
            if (activity == 2) {
                if ((float)rand() * (1.0f / 2147483648.0f) < 0.1f) {
                    do {
                        HUDHELP_showHelp__FPCciUibT3(D_L01_002A7C48, -0x17F, 0xFFFFFFFF, 1, 0);
                    } while (0);
                }
            }
            HoloDisguise_Destroy__FP4Moby(moby);
            return;
        }
        if (!FIRSTPERSON_IsActive__FP6PLAYER(player) || !WEAPON_PlayerHasFirstPersonHUD__FP6PLAYER(player)) {
            HUDHOLOMONOCLEBATTERY_SetProgress__Ff(1.0f - moby->timer / vars->duration);
            HUDHOLOMONOCLEBATTERY_Show__FUi(5);
        }
        anim = MOBY_GetMobyAnim__FPC4Moby(player->body);
        own = MOBY_GetMobyAnim__FPC4Moby(moby);
        if ((anim == 1 || anim == 0x20) && own != vars->anims->walk) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, vars->anims->walk, 0.125f, 0, 1, 0.0f);
        } else if (anim == 2 && own != vars->anims->run) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, vars->anims->run, 0.125f, 0, 1, 0.0f);
        } else if (anim == 0 && own != vars->anims->stand) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, vars->anims->stand, 0.125f, 0, 1, 0.0f);
        }
        break;
    }
    case 4:
        g_pActivePlayer->body->flags &= ~0x40;
        MOBY_DestroyMobyCompletely__FP4Mobyb(moby, 1);
        DestroyObject(moby);
        break;
    }
    if (moby->object != 0) {
        PlaceObject(moby->object, &moby->mat);
        Stretch(moby->object, D_L01_0026BD58, D_L01_0026BD5C);
    }
}
