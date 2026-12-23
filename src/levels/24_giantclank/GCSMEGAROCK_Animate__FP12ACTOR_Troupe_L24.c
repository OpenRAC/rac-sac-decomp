/* GCSMEGAROCK_Animate__FP12ACTOR_Troupe -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Animates every actor of the troupe: advances its animation, poses its four turrets,
 * squashes the spring-driven bone and runs the state's post-animation callback.
 */

typedef struct GCSMEGAROCK_Actor GCSMEGAROCK_Actor;

typedef struct StateFuncs {
    int unk_00;
    void (*destroy)(GCSMEGAROCK_Actor *actor);          /* 0x04 */
    int unk_08;
    void (*exit)(GCSMEGAROCK_Actor *actor);             /* 0x0C */
    int unk_10;
    void (*postAnimate)(GCSMEGAROCK_Actor *actor);      /* 0x14 */
    int unk_18;
} StateFuncs;

typedef struct StateSet {
    StateFuncs *states;
    int count;
} StateSet;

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
    char pad_000[0x250];
} TurretTransform;

typedef struct Spring {
    float value;
    float velocity;
} Spring;

typedef struct SpringConfig {
    unsigned int bone;
    char pad_04[0x18];
} SpringConfig;

struct GCSMEGAROCK_Actor {
    GCSMEGAROCK_Actor *next;    /* 0x000 */
    int state;                  /* 0x004 */
    char pad_008[0x3AC];
    Turret turret[4];           /* 0x3B4 */
    char pad_474[0x114];
    Spring spring[1];           /* 0x588 */
    char pad_590[0x14];
    int *config;                /* 0x5A4 */
    char pad_5A8[0x28];
    struct LWANIM_Instance *animation;  /* 0x5D0 */
    char pad_5D4[8];
    void *compositor;           /* 0x5DC */
    char pad_5E0[0x3E4];
    void *instance;             /* 0x9C4 */
};

typedef struct ActorList {
    GCSMEGAROCK_Actor *first;
} ActorList;

typedef struct Block {
    struct Block *next;         /* 0x00 */
    char pad_04[8];
    ActorList *actors;          /* 0x0C */
} Block;

typedef struct Troupe {
    char pad_00[8];
    Block *blocks;              /* 0x08 */
    char pad_0C[0x14];
    char model[0x14];           /* 0x20 */
} Troupe;

extern StateSet D_L24_0025C040[];
extern TurretTransform D_L24_0035B958[4];
extern const TurretForm D_L24_0025BC68[4];
extern const SpringConfig D_L24_0025BF98[1];
extern struct GDE_BoneComponents boneComponents;

extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(void *model, int i);
extern void LWANIM_InstanceAnimateBegin__FP15LWANIM_Instance(struct LWANIM_Instance *instance);
extern void LWANIM_InstanceAnimate__FP15LWANIM_Instance(struct LWANIM_Instance *instance);
extern void LWANIM_InstanceAnimateEnd__FP15LWANIM_Instance(struct LWANIM_Instance *instance);
extern void ANIM_ApplyManipulators__FP10ANIM_Mixerb(void *mixer, int apply);
extern void GCSENEMY_TurretAnimate__FPC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformP18GDE_BoneComponentsP15ApeGeomInstanceP17ApeAnimCompositor(const Turret *turret, const TurretForm *form, const TurretTransform *transform, struct GDE_BoneComponents *bones, void *instance, void *compositor);
extern void *ANIM_GetBoneComponents__FP15ApeGeomInstanceP17ApeAnimCompositorUi(void *instance, void *compositor, unsigned int bone);
extern VEC3 GetScale__20APEGDE_BoneComponent(void *self);
extern void SetScale__20APEGDE_BoneComponentR4VEC3(void *self, VEC3 *scale);

void GCSMEGAROCK_Animate__FP12ACTOR_Troupe(Troupe *troupe)
{
    Block *block;
    GCSMEGAROCK_Actor *actor;

    LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(troupe->model, 0);
    for (block = troupe->blocks; block != 0; block = block->next) {
        for (actor = block->actors->first; actor != 0; actor = actor->next) {
            struct LWANIM_Instance *animation = actor->animation;
            StateSet *set;
            StateFuncs *current;
            int i;

            LWANIM_InstanceAnimateBegin__FP15LWANIM_Instance(animation);
            LWANIM_InstanceAnimate__FP15LWANIM_Instance(animation);
            ANIM_ApplyManipulators__FP10ANIM_Mixerb(&actor->compositor, 1);
            for (i = 0; i < 4; i++) {
                GCSENEMY_TurretAnimate__FPC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformP18GDE_BoneComponentsP15ApeGeomInstanceP17ApeAnimCompositor(
                    &actor->turret[i], &D_L24_0025BC68[i], &D_L24_0035B958[i], &boneComponents,
                    actor->instance, actor->compositor);
            }
            for (i = 0; i < 1; i++) {
                void *bone = ANIM_GetBoneComponents__FP15ApeGeomInstanceP17ApeAnimCompositorUi(actor->instance, actor->compositor, D_L24_0025BF98[i].bone);
                VEC3 scale = GetScale__20APEGDE_BoneComponent(bone);
                scale.y *= actor->spring[i].value;
                scale.z *= actor->spring[i].value;
                SetScale__20APEGDE_BoneComponentR4VEC3(bone, &scale);
            }
            LWANIM_InstanceAnimateEnd__FP15LWANIM_Instance(animation);
            set = &D_L24_0025C040[*actor->config];
            current = &set->states[actor->state];
            if (current->postAnimate)
                current->postAnimate(actor);
        }
    }
}
