/* MOBY_InitMobys__Fv -- 740 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the mobies of a level: runs the group callbacks, counts the active
 * mobies, releases the objects still attached to them, and initializes the
 * ones in use, switching off those that must not respawn.
 */

typedef struct Moby Moby;
typedef struct MobyGroup MobyGroup;

typedef struct AnimVtbl {
    char pad_00[0x10];
    short deleteDelta;                          /* 0x10 */
    short deleteIndex;
    void (*destroy)(void *self, int flags);     /* 0x14 */
} AnimVtbl;

typedef struct AnimObj {
    char pad_00[0x24];
    AnimVtbl *vtbl;             /* 0x24 */
} AnimObj;

typedef struct Sub {
    AnimObj *anim;              /* 0x00 */
} Sub;

typedef struct ApeVtbl {
    char pad_00[0x10];
    short releaseDelta;                         /* 0x10 */
    short releaseIndex;
    void (*release)(void *self);                /* 0x14 */
} ApeVtbl;

typedef struct ApeObj {
    char pad_00[0xC];
    ApeVtbl *vtbl;              /* 0x0C */
} ApeObj;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;            /* 0x20 */
    char pad_24[0x34 - 0x24];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x14 - 0x8];
    int (*init)(Moby *moby);    /* 0x14 */
    char pad_18[0x48 - 0x18];
    unsigned char formCount;    /* 0x48 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[3];
    Sub *sub;                   /* 0x48 */
    ApeObj *object;             /* 0x4C */
    char pad_50[0x5C - 0x50];
    unsigned int door;          /* 0x5C */
    char pad_60[4];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x80 - 0x68];
};

typedef struct GroupType {
    char pad_00[0x58];
    void (*preInit)(MobyGroup *group);  /* 0x58 */
    void (*postInit)(MobyGroup *group); /* 0x5C */
} GroupType;

struct MobyGroup {
    char pad_00[0x10];
    GroupType *type;            /* 0x10 */
    char pad_14[0x50 - 0x14];
};

typedef struct UberBOG {
    char pad_00[0x34];
    MobyGroup *groups;          /* 0x34 */
    int groupCount;             /* 0x38 */
    char pad_3C[0x44 - 0x3C];
    Moby *mobys;                /* 0x44 */
    int mobyCount;              /* 0x48 */
} UberBOG;

/* Length of one of the callback lists. */
typedef struct CallbackCount {
    unsigned int count;         /* 0x00 */
} CallbackCount;

extern UberBOG *G_UberBOG;
extern int G_nActiveMobys;
extern CallbackCount D_L01_00321FFC;
extern CallbackCount D_L01_003220C0;
extern CallbackCount D_L01_00322348;
extern unsigned char g_moby_firstInit;

extern void func_L01_05DC80(MobyGroup *group);
extern int LEVEL_CheckDontRespawnMoby__FP4Moby(Moby *moby);
extern int func_L01_05DCE8(Moby *moby);
extern void func_L01_05DBC8(Moby *moby);
extern void MOBY_ChangeForm__FP4MobyUi(Moby *moby, unsigned int form);
extern void MOBY_SetActive__FP4Mobyb(Moby *moby, int active);
extern void MOBY_FirstPostInit__Fv(void);

static __inline__ void DeleteAnim(AnimObj *anim)
{
    if (anim != 0)
        anim->vtbl->destroy((char *)anim + anim->vtbl->deleteDelta, 3);
}

void MOBY_InitMobys__Fv(void)
{
    MobyGroup *group;
    MobyGroup *groupEnd;
    Moby *moby;
    Moby *end;

    group = G_UberBOG->groups;
    groupEnd = group + G_UberBOG->groupCount;
    for (; group != groupEnd; group++) {
        if (group->type->preInit != 0)
            group->type->preInit(group);
        func_L01_05DC80(group);
    }

    D_L01_00321FFC.count = 0;
    D_L01_003220C0.count = 0;
    D_L01_00322348.count = 0;
    G_nActiveMobys = 0;

    moby = G_UberBOG->mobys;
    end = moby + G_UberBOG->mobyCount;
    for (; moby < end; moby++) {
        if (moby->flags & 1) {
            if (moby->type != 0)
                G_nActiveMobys++;
            else
                MOBY_SetActive__FP4Mobyb(moby, 0);
        }
    }

    moby = G_UberBOG->mobys;
    end = moby + G_UberBOG->mobyCount;
    for (; moby < end; moby++) {
        if (moby->sub != 0 && moby->sub->anim != 0) {
            DeleteAnim(moby->sub->anim);
            moby->sub->anim = 0;
        }
        if (moby->object != 0) {
            moby->object->vtbl->release((char *)moby->object + moby->object->vtbl->releaseDelta);
            moby->object = 0;
        }
    }

    moby = G_UberBOG->mobys;
    end = moby + G_UberBOG->mobyCount;
    for (; moby < end; moby++) {
        if (moby->door != 0 && moby->type != 0) {
            if (!LEVEL_CheckDontRespawnMoby__FP4Moby(moby) && func_L01_05DCE8(moby)) {
                func_L01_05DBC8(moby);
                if (moby->form < moby->type->formCount)
                    MOBY_ChangeForm__FP4MobyUi(moby, moby->type->forms[moby->form].id);
                if (moby->type->init(moby) == 1)
                    continue;
            }
            MOBY_SetActive__FP4Mobyb(moby, 0);
            G_nActiveMobys--;
        }
    }

    if (g_moby_firstInit)
        MOBY_FirstPostInit__Fv();

    group = G_UberBOG->groups;
    groupEnd = group + G_UberBOG->groupCount;
    for (; group != groupEnd; group++) {
        if (group->type->postInit != 0)
            group->type->postInit(group);
    }
}
