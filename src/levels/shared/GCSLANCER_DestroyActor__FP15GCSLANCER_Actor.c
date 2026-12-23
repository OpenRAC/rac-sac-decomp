/* GCSLANCER_DestroyActor__FP15GCSLANCER_Actor -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the actor's current state, runs every state's destroy handler and
 * releases the shield and laser effects.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct MATRIX43 { MATRIX3 rotation; VEC3 pos; } MATRIX43;

typedef struct GCSLANCER_Type {
    char pad_00[0x14];
    float maxSpeed;                         /* 0x014 */
    float acceleration;                     /* 0x018 */
    char pad_1C[0x0C];
    float engineScale;                      /* 0x028 */
    char pad_2C[0xE0];
    float shieldScale;                      /* 0x10C */
} GCSLANCER_Type;

typedef struct GCSWORLD_Collider { char pad_00[0x74]; } GCSWORLD_Collider;
typedef struct GCSSHIELD_Effect { char pad_00[0x8C]; } GCSSHIELD_Effect;
typedef struct GCSLASER_Instance { char pad_00[0x04]; } GCSLASER_Instance;

typedef struct GCSLANCER_Actor {
    struct GCSLANCER_Actor *next;           /* 0x000 */
    int state;                              /* 0x004 */
    VEC3 direction;                         /* 0x008 */
    float speed;                            /* 0x014 */
    float timer;                            /* 0x018 */
    char pad_01C[0x2C];
    MATRIX43 local;                         /* 0x048 */
    MATRIX43 world;                         /* 0x078 */
    QUAT rotation;                          /* 0x0A8 */
    VEC3 pos;                               /* 0x0B8 */
    unsigned char flags_C4;                 /* 0x0C4 */
    unsigned char flags_C5;                 /* 0x0C5 */
    char pad_0C6[0x136];
    QUAT targetRotation;                    /* 0x1FC */
    float scale;                            /* 0x20C */
    char pad_210[0x04];
    float health;                           /* 0x214 */
    float shield;                           /* 0x218 */
    float armor;                            /* 0x21C */
    float turnSpeed;                        /* 0x220 */
    GCSLANCER_Type *type;                   /* 0x224 */
    GCSWORLD_Collider collider;             /* 0x228 */
    float engine;                           /* 0x29C */
    GCSSHIELD_Effect shieldEffect;          /* 0x2A0 */
    GCSLASER_Instance laser;                /* 0x32C */
} GCSLANCER_Actor;

typedef struct StateHandlers {
    void *unk_00;                           /* 0x00 */
    void (*destroy)(GCSLANCER_Actor *);     /* 0x04 */
    void *unk_08;                           /* 0x08 */
    void (*leave)(GCSLANCER_Actor *);       /* 0x0C */
    char pad_10[0x0C];
} StateHandlers;

typedef struct StateTable {
    StateHandlers *states;                  /* 0x00 */
    int count;                              /* 0x04 */
} StateTable;

extern StateTable D_L24_0025B778;

extern void GCSSHIELD_Destroy__FP16GCSSHIELD_Effect(GCSSHIELD_Effect *effect);
extern void GCSLASER_Destroy__FP17GCSLASER_Instance(GCSLASER_Instance *laser);

static __inline__ StateHandlers *GetState(StateTable *table, int index)
{
    return &table->states[index];
}

void GCSLANCER_DestroyActor__FP15GCSLANCER_Actor(GCSLANCER_Actor *actor)
{
    StateHandlers *state;
    StateHandlers *end;

    if (GetState(&D_L24_0025B778, actor->state)->leave != 0)
        GetState(&D_L24_0025B778, actor->state)->leave(actor);

    state = GetState(&D_L24_0025B778, 0);
    end = GetState(&D_L24_0025B778, D_L24_0025B778.count);
    for (; state != end; state++) {
        if (state->destroy != 0)
            state->destroy(actor);
    }
    GCSSHIELD_Destroy__FP16GCSSHIELD_Effect(&actor->shieldEffect);
    GCSLASER_Destroy__FP17GCSLASER_Instance(&actor->laser);
}
