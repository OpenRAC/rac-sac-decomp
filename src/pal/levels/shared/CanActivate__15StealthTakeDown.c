/* CanActivate__15StealthTakeDown -- 660 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Looks for an enemy that can be taken down from behind: a visible one shows
 * the prompt and is kept for a few frames, and the take-down can start when
 * the player presses the button meanwhile. The height of the ray's origin is
 * stored once as copied and again after it is raised, as the retail code does.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct FactionVtbl {
    char pad_00[0x68];
    short getOffset;            /* 0x68 */
    int (*get)(void *self);     /* 0x6C */
} FactionVtbl;

typedef struct Faction {
    char pad_00[8];
    const FactionVtbl *vtbl;    /* 0x08 */
} Faction;

typedef struct Behavior {
    char pad_00[4];
    Faction *faction;           /* 0x04 */
} Behavior;

typedef struct EnemyVtbl {
    char pad_00[8];
    short getBehaviorOffset;    /* 0x08 */
    Behavior *(*getBehavior)(void *self); /* 0x0C */
} EnemyVtbl;

typedef struct Enemy {
    float health;               /* 0x00 */
    const EnemyVtbl *vtbl;      /* 0x04 */
} Enemy;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;         /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *mobyClass;       /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x40 - 0x3C];
    MobyType *type;             /* 0x40 */
    char pad_44[0x58 - 0x44];
    Enemy *state;               /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x98 - 0x3C];
    unsigned int buttons;       /* 0x98 */
} PLAYER;

struct StealthTakeDown;

typedef struct StateMachine {
    char pad_00[4];
    struct StealthTakeDown *current; /* 0x04 */
    char pad_08[0x10 - 0x08];
    PLAYER *player;             /* 0x10 */
} StateMachine;

typedef struct StealthTakeDownConfig {
    char pad_00[0x38];
    int faction;                /* 0x38 */
} StealthTakeDownConfig;

typedef struct StealthTakeDown {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
    char pad_08[0x0C - 0x08];
    StealthTakeDownConfig *config; /* 0x0C */
    Moby *target;               /* 0x10 */
    float targetHealth;         /* 0x14 */
    int frames;                 /* 0x18 */
} StealthTakeDown;

typedef struct CollSurfaceInfo {
    VEC3 normal;                /* 0x00 */
    int unk_0C;
    Moby *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
} CollSurfaceInfo;

extern float sqrtf(float x);
extern Moby *FindTarget__15StealthTakeDown(StealthTakeDown *self);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir,
    float length, int flags, int arg7, int arg8, unsigned int arg9);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int kind, char *text, char *arg3, char *arg4, int arg5);

static __inline__ Enemy *GetEnemy(const Moby *moby)
{
    Enemy *enemy = 0;

    if (moby->type->mobyClass->flags & 0x4000) {
        enemy = moby->state;
    }
    return enemy;
}

static __inline__ Behavior *GetBehavior(Enemy *enemy)
{
    return enemy->vtbl->getBehavior((char *)enemy + enemy->vtbl->getBehaviorOffset);
}

static __inline__ int GetFaction(const Behavior *behavior)
{
    Faction *faction = behavior->faction;

    if (faction != 0) {
        return faction->vtbl->get((char *)faction + faction->vtbl->getOffset);
    }
    return -2;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.5367431640625e-07f) {
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

int CanActivate__15StealthTakeDown(StealthTakeDown *self)
{
    PLAYER *player = self->machine->player;
    Moby *target;

    if (self->machine->current == self) {
        return 0;
    }
    target = FindTarget__15StealthTakeDown(self);
    if (target != 0) {
        VEC3 from;
        VEC3 dir;
        CollSurfaceInfo info;
        float distance;
        float length;

        Copy(&from, &player->pos);
        from.y += 0.3f;
        dir.y = 0.0f;
        dir.x = target->pos.x - from.x;
        dir.z = target->pos.z - from.z;
        length = Normalize(&dir);
        if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
                &distance, &info, &from, &dir, length, 0x68, 0, 0, 0)
            && info.moby != target) {
            self->target = 0;
            return 0;
        }
        HUD_PromptShow__FiPcN21i(1, GetStr__Fi(0x7A7), 0, 0, 0);
        self->target = target;
        self->frames = 10;
        if (player->buttons & 0x20) {
            self->targetHealth = GetEnemy(target)->health;
            return 1;
        }
    } else if (self->target != 0) {
        if (self->target->flags & 6) {
            self->target = 0;
            return 0;
        }
        if (GetFaction(GetBehavior(GetEnemy(self->target))) != self->config->faction) {
            self->target = 0;
            return 0;
        }
        if (player->buttons & 0x20) {
            self->targetHealth = GetEnemy(self->target)->health;
            return 1;
        }
        self->frames--;
        if (self->frames <= 0) {
            self->target = 0;
        }
    }
    return 0;
}
