/* GCSCORVETTE_Animate__FP12ACTOR_Troupe -- 528 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Poses every living corvette: turrets, launcher doors and the state's own
 * adjustments. A destroyed one deals blast damage around itself instead.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Turret {
    char pad_00[0x30];
} Turret;

typedef struct TurretForm {
    char pad_00[0xCC];
} TurretForm;

typedef struct TurretTransform {
    char pad_00[0x250];
} TurretTransform;

typedef struct Door {
    float open;                             /* 0x00 */
    float speed;                            /* 0x04 */
} Door;

typedef struct DoorForm {
    int bone;                               /* 0x00 */
    char pad_04[0x18];
} DoorForm;

typedef struct BoneComponents {
    char pad_00[0x18];
    float angle;                            /* 0x18 */
    char pad_1C[0x14];
} BoneComponents;

typedef struct Config {
    int type;                               /* 0x00 */
} Config;

typedef struct Actor {
    struct Actor *next;                     /* 0x000 */
    int state;                              /* 0x004 */
    char pad_008;
    unsigned char dead;                     /* 0x009 */
    char pad_00A[0xB6];
    VEC3 pos;                               /* 0x0C0 */
    char pad_0CC[0x198];
    float timer;                            /* 0x264 */
    char pad_268[0x10];
    Turret turrets[8];                      /* 0x278 */
    Door doors[2];                          /* 0x3F8 */
    char pad_408[0x28];
    const Config *config;                   /* 0x430 */
    char pad_434[4];
    struct LWANIM_Instance *anim;           /* 0x438 */
} Actor;

typedef struct ActorList {
    Actor *first;                           /* 0x00 */
} ActorList;

typedef struct ActorBlock {
    struct ActorBlock *next;                /* 0x00 */
    char pad_04[8];
    ActorList *actors;                      /* 0x0C */
} ActorBlock;

typedef struct LWMODEL_Material {
    int handle;                             /* 0x00 */
} LWMODEL_Material;

typedef struct LWMODEL_File {
    char pad_00[0x1C];
} LWMODEL_File;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ActorBlock *blocks;                     /* 0x08 */
    char pad_0C[0x10];
    LWMODEL_Material material;              /* 0x1C */
    LWMODEL_File model;                     /* 0x20 */
} ACTOR_Troupe;

typedef struct StateInfo {
    int unk_00;                             /* 0x00 */
    int unk_04;                             /* 0x04 */
    void (*enter)(Actor *self);             /* 0x08 */
    void (*exit)(Actor *self);              /* 0x0C */
    int unk_10;                             /* 0x10 */
    void (*postAnimate)(Actor *self);       /* 0x14 */
    int unk_18;                             /* 0x18 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;                /* 0x00 */
    int count;                              /* 0x04 */
} StateTable;

extern StateTable D_L24_0025B6B0[];
extern const char D_L24_0025AF98[];
extern TurretTransform D_L24_003597A8[];
extern const TurretForm D_L24_0025B050[];
extern const DoorForm D_L24_0025B018[];
extern BoneComponents boneComponents[];

extern float fabsf(float x);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const LWMODEL_File *model, int index);
extern void GCSWORLD_DamageInSphere__FPC4VEC3fPC11GCS_HitInfoii(const VEC3 *pos, float radius,
    const void *hit, int include, int exclude);
extern void LWANIM_InstanceAnimateBegin__FP15LWANIM_Instance(struct LWANIM_Instance *anim);
extern void LWANIM_InstanceAnimate__FP15LWANIM_Instance(struct LWANIM_Instance *anim);
extern void LWANIM_InstanceAnimateEnd__FP15LWANIM_Instance(struct LWANIM_Instance *anim);
extern void GCSENEMY_TurretAnimate__FPC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformP18GDE_BoneComponentsP15ApeGeomInstanceP17ApeAnimCompositor(
    const Turret *turret, const TurretForm *form, const TurretTransform *transform,
    BoneComponents *bones, void *geom, void *compositor);

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

static __inline__ void PostAnimate(Actor *self)
{
    const StateTable *table = &D_L24_0025B6B0[self->config->type];
    const StateInfo *info = &table->states[self->state];

    if (info->postAnimate != 0) {
        info->postAnimate(self);
    }
}

static __inline__ void AnimateTurrets(const Turret *turrets)
{
    int i;

    for (i = 0; i < 8; i++) {
        GCSENEMY_TurretAnimate__FPC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformP18GDE_BoneComponentsP15ApeGeomInstanceP17ApeAnimCompositor(
            &turrets[i], &D_L24_0025B050[i], &D_L24_003597A8[i], boneComponents, 0, 0);
    }
}

static __inline__ void AnimateDoors(const Door *doors)
{
    int i;

    for (i = 0; i < 2; i++) {
        BoneComponents *bone = &boneComponents[D_L24_0025B018[i].bone];

        bone->angle *= doors[i].open;
    }
}

void GCSCORVETTE_Animate__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    ActorBlock *block;
    Actor *actor;

    LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(&troupe->model, 0);
    for (block = troupe->blocks; block != 0; block = block->next) {
        for (actor = block->actors->first; actor != 0; actor = actor->next) {
            if (actor->dead) {
                GCSWORLD_DamageInSphere__FPC4VEC3fPC11GCS_HitInfoii(&actor->pos,
                    Min(1.0f, actor->timer * (1.0f / 25.0f)) * 200.0f, D_L24_0025AF98, 16, 16);
            } else {
                struct LWANIM_Instance *anim = actor->anim;

                LWANIM_InstanceAnimateBegin__FP15LWANIM_Instance(anim);
                LWANIM_InstanceAnimate__FP15LWANIM_Instance(anim);
                AnimateTurrets(actor->turrets);
                AnimateDoors(actor->doors);
                LWANIM_InstanceAnimateEnd__FP15LWANIM_Instance(anim);
                PostAnimate(actor);
            }
        }
    }
}
