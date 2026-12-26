/* func_L01_1B8240 -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the animation data of a placed object: drops a type that is not loaded, and for
 * a type whose form has a skeleton allocates and clears the animation state and creates
 * its instances. The retail code also reads the mesh of the form and stores it back in the
 * same place.
 */

typedef struct MobyForm {
    int unk_00;
    int mesh;                               /* 0x04 */
    void *skeleton;                         /* 0x08 */
    char pad_0C[0x28];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0xC];
    void *data;                             /* 0x14 */
    char pad_18[0x30];
    unsigned char active;                   /* 0x48 */
    unsigned char hasSecondary;             /* 0x49 */
} MobyType;

typedef struct ANIM_Instance {
    char pad_00[0x20];
} ANIM_Instance;

typedef struct AnimState {
    char pad_00[0x48];
    ANIM_Instance first;                    /* 0x48 */
    ANIM_Instance second;                   /* 0x68 */
    ANIM_Instance secondary;                /* 0x88 */
    char pad_A8[0x34];
} AnimState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[3];
    AnimState *anim;                        /* 0x48 */
} Moby;

typedef struct GDE_AnimationHeader GDE_AnimationHeader;
typedef struct GDE_SkeletonInfo GDE_SkeletonInfo;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void *memset(void *dst, int value, unsigned int size);

extern void ANIM_CreateInstance__FPC19GDE_AnimationHeaderUiPP16GDE_SkeletonInfoP13ANIM_Instance(
    const GDE_AnimationHeader *header, unsigned int id, GDE_SkeletonInfo **skeleton, ANIM_Instance *instance);

void func_L01_1B8240(Moby *moby)
{
    MobyForm *form;

    if (moby->type->data == 0) {
        moby->type = 0;
        return;
    }
    if (moby->type->active == 0)
        return;
    form = &moby->type->forms[moby->form];
    if (form->skeleton != 0) {
        AnimState *anim;
        ANIM_Instance *secondary;

        moby->anim = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(AnimState), 0, 16);
        memset(moby->anim, 0, sizeof(AnimState));
        anim = moby->anim;
        ANIM_CreateInstance__FPC19GDE_AnimationHeaderUiPP16GDE_SkeletonInfoP13ANIM_Instance(0, 0xFFFFFFFF, 0, &anim->first);
        secondary = &anim->secondary;
        ANIM_CreateInstance__FPC19GDE_AnimationHeaderUiPP16GDE_SkeletonInfoP13ANIM_Instance(0, 0xFFFFFFFF, 0, &anim->second);
        if (moby->type->hasSecondary)
            ANIM_CreateInstance__FPC19GDE_AnimationHeaderUiPP16GDE_SkeletonInfoP13ANIM_Instance(0, 0xFFFFFFFF, 0, secondary);
    }
    moby->type->forms[moby->form].mesh = form->mesh;
}
