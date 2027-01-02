/* BOLTACTOR_Emit__F16BOLTACTOR_FormIDPC4VEC3N41 -- 612 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits a bolt of the given form that spins about a random axis and starts its
 * flight. When no actor is free the player gets the bolt's value at once.
 * The test for a negative spin can never succeed, because the spin is never
 * below its positive minimum.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct BoltActor {
    char pad_00[0x16];
    short form;                             /* 0x16 */
    VEC3 field_18;                          /* 0x18 */
    VEC3 field_24;                          /* 0x24 */
    VEC3 field_30;                          /* 0x30 */
    VEC3 pos;                               /* 0x3C */
    int field_48;                           /* 0x48 */
    unsigned char target;                   /* 0x4C */
    char pad_4D[3];
    void *parent;                           /* 0x50 */
} BoltActor;

typedef struct BoltForm {
    int model;                              /* 0x00 */
    int value;                              /* 0x04 */
    char pad_08[0x24];
} BoltForm;

typedef struct ACTOR_Troupe {
    char pad_00[0x20];
} ACTOR_Troupe;

typedef struct BoltActorGlobals {
    char pad_00[0x28];
    void *models[3];                        /* 0x28 */
    ACTOR_Troupe troupe;                    /* 0x34 */
} BoltActorGlobals;

extern BoltActorGlobals g_boltActor;
extern const BoltForm D_L01_002AAAA8[];
extern BoltActor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, void *troupe, int wanted);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void PLAYER_GrantBolts__Fi(int amount);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(BoltActor *file, const void *geom);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void MU_RandSeedDirectionVec3__FP4VEC3ff(VEC3 *out, float a, float b);
extern void BOLTACTOR_StateSimulateEnter__FP15BOLTACTOR_ActorPC4VEC3T1ff(BoltActor *self, const VEC3 *velocity, const VEC3 *axis, float sine, float cosine);

/* Bolts a form is worth: four times as many in replay mode. */
static __inline__ int BoltValue(const BoltForm *form)
{
    return GLOBALVARS_IsInReplayMode__Fv() ? form->value * 4 : form->value;
}

void BOLTACTOR_Emit__F16BOLTACTOR_FormIDPC4VEC3N41(int form, const VEC3 *pos, const VEC3 *velocity, const VEC3 *c, const VEC3 *d, const VEC3 *e)
{
    VEC3 axis;
    int count;
    BoltActor *actor = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, &g_boltActor.troupe, 1);

    if (count == 0) {
        PLAYER_GrantBolts__Fi(BoltValue(&D_L01_002AAAA8[form]));
    } else {
        float minSpin = 3.0f * (1.0f / 50.0f);
        float axisRand0, axisRand1, spinRand;
        float spin, sine, cosine;

        LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(actor, g_boltActor.models[D_L01_002AAAA8[form].model]);
        actor->form = form;
        actor->field_48 = 0;
        actor->parent = 0;
        actor->field_18 = *c;
        actor->field_24 = *d;
        actor->field_30 = *e;
        actor->pos = *pos;
        actor->target = 0;
        axisRand0 = rand();
        axisRand1 = rand();
        spinRand = rand();
        MU_RandSeedDirectionVec3__FP4VEC3ff(&axis, axisRand0, axisRand1);
        spin = spinRand * 4.656613e-10f * (7.5f * (1.0f / 50.0f) - minSpin) + minSpin;
        cosine = cosf(spin);
        sine = sqrtf(1.0f - cosine * cosine);
        if (spin < 0.0f) {
            sine = -sine;
        }
        BOLTACTOR_StateSimulateEnter__FP15BOLTACTOR_ActorPC4VEC3T1ff(actor, velocity, &axis, sine, cosine);
    }
}
