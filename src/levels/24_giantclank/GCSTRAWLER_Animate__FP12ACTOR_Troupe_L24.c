/* GCSTRAWLER_Animate__FP12ACTOR_Troupe -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Poses every living trawler: its animation, manipulators and three turrets,
 * then the state's own adjustments.
 */

typedef struct Turret {
    char pad_00[0x30];
} Turret;

typedef struct TurretForm {
    char pad_00[0xCC];
} TurretForm;

typedef struct TurretTransform {
    char pad_00[0x250];
} TurretTransform;

typedef struct BoneComponents {
    char pad_00[0x30];
} BoneComponents;

typedef struct Config {
    int type;                               /* 0x00 */
} Config;

typedef struct ANIM_Mixer {
    void *compositor;                       /* 0x00 */
} ANIM_Mixer;

typedef struct GCSTRAWLER_Actor {
    struct GCSTRAWLER_Actor *next;          /* 0x000 */
    int state;                              /* 0x004 */
    char pad_008[0x2AC];
    Turret turrets[3];                      /* 0x2B4 */
    const Config *config;                   /* 0x344 */
    char pad_348[4];
    struct LWANIM_Instance *anim;           /* 0x34C */
    char pad_350[8];
    ANIM_Mixer mixer;                       /* 0x358 */
    char pad_35C[0x184];
    void *geom;                             /* 0x4E0 */
} GCSTRAWLER_Actor;

typedef struct ActorList {
    GCSTRAWLER_Actor *first;                /* 0x00 */
} ActorList;

typedef struct ActorBlock {
    struct ActorBlock *next;                /* 0x00 */
    char pad_04[8];
    ActorList *actors;                      /* 0x0C */
} ActorBlock;

typedef struct LWMODEL_File {
    char pad_00[0x1C];
} LWMODEL_File;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ActorBlock *blocks;                     /* 0x08 */
    char pad_0C[0x14];
    LWMODEL_File model;                     /* 0x20 */
} ACTOR_Troupe;

typedef struct StateInfo {
    int unk_00;                             /* 0x00 */
    void (*destroy)(struct GCSTRAWLER_Actor *self); /* 0x04 */
    void (*enter)(struct GCSTRAWLER_Actor *self);   /* 0x08 */
    void (*exit)(struct GCSTRAWLER_Actor *self);    /* 0x0C */
    int unk_10;                             /* 0x10 */
    void (*postAnimate)(struct GCSTRAWLER_Actor *self); /* 0x14 */
    int unk_18;                             /* 0x18 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;                /* 0x00 */
    int count;                              /* 0x04 */
} StateTable;

extern StateTable D_L24_0025C608[];
extern TurretTransform D_L24_0035C778[];
extern const TurretForm D_L24_0025C278[];
extern BoneComponents boneComponents[];

extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const LWMODEL_File *model, int index);
extern void LWANIM_InstanceAnimateBegin__FP15LWANIM_Instance(struct LWANIM_Instance *anim);
extern void LWANIM_InstanceAnimate__FP15LWANIM_Instance(struct LWANIM_Instance *anim);
extern void LWANIM_InstanceAnimateEnd__FP15LWANIM_Instance(struct LWANIM_Instance *anim);
extern void ANIM_ApplyManipulators__FP10ANIM_Mixerb(ANIM_Mixer *mixer, int b);
extern void GCSENEMY_TurretAnimate__FPC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformP18GDE_BoneComponentsP15ApeGeomInstanceP17ApeAnimCompositor(
    const Turret *turret, const TurretForm *form, const TurretTransform *transform,
    BoneComponents *bones, void *geom, void *compositor);

static __inline__ void PostAnimate(GCSTRAWLER_Actor *self)
{
    const StateInfo *info = &D_L24_0025C608[self->config->type].states[self->state];

    if (info->postAnimate != 0) {
        info->postAnimate(self);
    }
}

static __inline__ void AnimateTurrets(const GCSTRAWLER_Actor *self)
{
    int i;

    for (i = 0; i < 3; i++) {
        GCSENEMY_TurretAnimate__FPC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformP18GDE_BoneComponentsP15ApeGeomInstanceP17ApeAnimCompositor(
            &self->turrets[i], &D_L24_0025C278[i], &D_L24_0035C778[i], boneComponents, self->geom,
            self->mixer.compositor);
    }
}

void GCSTRAWLER_Animate__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    ActorBlock *block;
    GCSTRAWLER_Actor *actor;

    LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(&troupe->model, 0);
    for (block = troupe->blocks; block != 0; block = block->next) {
        for (actor = block->actors->first; actor != 0; actor = actor->next) {
            struct LWANIM_Instance *anim = actor->anim;

            LWANIM_InstanceAnimateBegin__FP15LWANIM_Instance(anim);
            LWANIM_InstanceAnimate__FP15LWANIM_Instance(anim);
            ANIM_ApplyManipulators__FP10ANIM_Mixerb(&actor->mixer, 1);
            AnimateTurrets(actor);
            LWANIM_InstanceAnimateEnd__FP15LWANIM_Instance(anim);
            PostAnimate(actor);
        }
    }
}
