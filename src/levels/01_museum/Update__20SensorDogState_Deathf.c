/* Update__20SensorDogState_Deathf -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the sensor dog's death: it slides along the floor with half of the movement of
 * its animation, and when the animation is over its slot in the enemy controller
 * is cleared and it is destroyed. The results of the floor movement and of the ground
 * check are not used, nor is the pointer that memset returns.
 */

typedef struct {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    float w; /* 0x0C */
} VEC4;

typedef struct {
    char pad_00[0x68];
} AnimTranslator;

typedef struct Trigger Trigger;

typedef struct {
    char pad_00[0x1A];
    unsigned short active : 1; /* 0x1A */
    char pad_1C[4];
} EnemySlot;

/* The dogs a controller has spawned. */
typedef struct {
    EnemySlot slots[12];       /* 0x000 */
    char pad_180[0x14];
    unsigned char activeCount; /* 0x194 */
} EnemySlotList;

typedef struct Navigate {
    char pad_00[0x10];
    Trigger *trigger; /* 0x10 */
    char pad_14[0x20];
    struct Moby *controller; /* 0x34 */
} Navigate;

typedef struct {
    VEC4 vel;      /* 0x00 */
    VEC4 dir;      /* 0x10 */
    VEC4 accel;    /* 0x20 */
    float rate_a;  /* 0x30 */
    float rate_b;  /* 0x34 */
    float rate_c;  /* 0x38 */
} SensorDogSteer;

typedef struct {
    char pad_00[0x10];
    int slot;                   /* 0x10 */
    int anim;                   /* 0x14 */
    float travel;               /* 0x18 */
    AnimTranslator translator;  /* 0x1C */
    char machine[0x5C];         /* 0x84 */
    SensorDogSteer leap_steer;  /* 0xE0 */
    SensorDogSteer wind_steer;  /* 0x11C */
    char pad_158[0x38];
    char idle_state[0xC];       /* 0x190 */
    char chase_state[0xC];      /* 0x19C */
} SensorDogVars;

typedef struct Moby {
    VEC4 right;          /* 0x00 */
    VEC4 up;             /* 0x10 */
    VEC4 fwd;            /* 0x20 */
    VEC4 pos;            /* 0x30 */
    char pad_40[6];
    unsigned char state; /* 0x46 */
    char pad_47[0xD];
    Navigate *nav;       /* 0x54 */
    void *vars;          /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} SensorDogOwner;

typedef struct {
    char pad_00[4];
    SensorDogOwner *owner; /* 0x04 */
} SensorDogState_Death;

extern const VEC3 *AnimTranslator_GetFrameTrans__FP14AnimTranslator(AnimTranslator *translator);
extern void AnimTranslator_Stop__FP14AnimTranslator(AnimTranslator *translator);
extern int GU_MoveAlongFloor__FP4VEC4PC4VEC3P7TriggerPff(VEC4 *pos, const VEC3 *move, Trigger *trigger, float *height, float radius);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void SensorDog_Moved__FP4Moby(Moby *moby);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void *memset(void *dst, int value, unsigned int size);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void ReleaseSlot(Moby *controller, int index)
{
    if (index != 0xFF) {
        EnemySlotList *list = controller->vars;
        EnemySlot *slot = &list->slots[index];

        if (slot->active)
            list->activeCount--;
        memset(slot, 0, sizeof(EnemySlot));
    }
}

void Update__20SensorDogState_Deathf(SensorDogState_Death *self, float dt)
{
    Moby *moby = self->owner->moby;
    Navigate *nav = moby->nav;
    SensorDogVars *vars = moby->vars;
    VEC3 move;

    Scale(&move, AnimTranslator_GetFrameTrans__FP14AnimTranslator(&vars->translator), 0.5f);
    GU_MoveAlongFloor__FP4VEC4PC4VEC3P7TriggerPff(&moby->pos, &move, nav->trigger, 0, 0.2f);
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(nav, &moby->pos, 0, 5);
    SensorDog_Moved__FP4Moby(moby);
    GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.5f, 0.5f, 0);
    if (MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 0.96666664f) {
        AnimTranslator_Stop__FP14AnimTranslator(&vars->translator);
        ReleaseSlot(nav->controller, vars->slot);
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
}
