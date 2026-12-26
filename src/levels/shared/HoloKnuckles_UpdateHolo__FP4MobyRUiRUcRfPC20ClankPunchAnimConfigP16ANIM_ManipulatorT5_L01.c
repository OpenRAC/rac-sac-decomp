/* HoloKnuckles_UpdateHolo__FP4MobyRUiRUcRfPC20ClankPunchAnimConfigP16ANIM_ManipulatorT5 -- 1448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the holograms of the knuckles while the player plays one of the two punch animations: shows a random one when
 * the first animation reaches its window, or one of the second set when the second animation starts, lets it flicker,
 * and hides them again afterwards. During the second animation the projectiles and laser bolts around the hand are sent
 * back, which costs one unit of ammunition each.
 *
 * The retail code also reads the entry before the list of holograms when the random value lies above all their chances.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

struct Moby;

typedef struct ProjectileVTable {
    char pad_00[8];
    short deflectDelta;                     /* 0x08 */
    short deflectIndex;                     /* 0x0A */
    void (*deflect)(void *self, struct Moby *moby, const VEC3 *direction, int a, int b); /* 0x0C */
} ProjectileVTable;

typedef struct Projectile {
    int field_00;                           /* 0x00 */
    const ProjectileVTable *vtable;         /* 0x04 */
} Projectile;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;                     /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    const MobyClass *info;                  /* 0x10 */
} MobyType;

typedef struct Moby {
    VEC4 row[3];                            /* 0x00 */
    VEC4 pos;                               /* 0x30 */
    const MobyType *type;                   /* 0x40 */
    char pad_44[0x14];
    void *state;                            /* 0x58 */
    char pad_5C[0x1C];
    unsigned char scroll[2];                /* 0x78 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                              /* 0x5C */
    unsigned int ammo;                      /* 0x60 */
} GadgetData;

/* The two punch animations and the time window of the first one. */
typedef struct ClankPunchAnimConfig {
    int firstAnim;                          /* 0x00 */
    float start;                            /* 0x04 */
    float end;                              /* 0x08 */
    int secondAnim;                         /* 0x0C */
    unsigned char alternate;                /* 0x10 */
} ClankPunchAnimConfig;

typedef struct ANIM_Manipulator {
    char pad_00[0x24];
    VEC3 scale;                             /* 0x24 */
    int field_30;                           /* 0x30 */
} ANIM_Manipulator;

typedef struct HoloChance {
    unsigned char group;                    /* 0x00 */
    float chance;                           /* 0x04 */
} HoloChance;

typedef struct HoloChances {
    const HoloChance *entries;              /* 0x00 */
    unsigned int count;                     /* 0x04 */
} HoloChances;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;                   /* 0x00 */
    unsigned int word_04;                   /* 0x04 */
} SOUND_ASSET_HANDLE;

extern PLAYER *g_pActivePlayer;
extern const VEC3 D_L01_002AC320[];         /* the size of the hand for each hologram */
extern const HoloChances D_L01_002AC380[];  /* the holograms of each gadget level */
extern const SOUND_ASSET_HANDLE D_L01_003ACE90;
extern const SOUND_ASSET_HANDLE D_L01_003ACEA0;

extern int rand(void);
extern float sqrtf(float x);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GADGET_IsTransformed__FUi(unsigned int gadget);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned char group, int visible);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume,
    float pitch, int loop, float distance, unsigned char priority, int flag);
extern unsigned int PROJECTILE_FindProjectilesInSphere__FPP4MobyUiPC4VEC3fP4Moby(Moby **found, unsigned int limit,
    const VEC3 *pos, float radius, Moby *ignored);
extern int LASERBOLTBASE_ReflectInSphere__FPC4VEC3f(const VEC3 *pos, float radius);
extern void HoloKnuckles_TurnOffAllHolo__FP4Moby(Moby *moby);

static __inline__ float RandomFloat(void)
{
    return rand() * 4.656612873e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomFloat();
}

static __inline__ int RandomIndex(int count)
{
    return rand() % count;
}

/* Picks an entry of the list at random, each with its own chance. */
static __inline__ unsigned char PickHologram(const GadgetData *gadget)
{
    float value = RandomFloat();
    int chosen = -1;
    unsigned int i;

    for (i = 0; i < D_L01_002AC380[gadget->level].count; i++) {
        if (value < D_L01_002AC380[gadget->level].entries[i].chance) {
            chosen = i;
            break;
        }
        value -= D_L01_002AC380[gadget->level].entries[i].chance;
    }
    return D_L01_002AC380[gadget->level].entries[chosen].group;
}

static __inline__ Projectile *GetProjectile(Moby *moby)
{
    Projectile *projectile = 0;

    if (moby->type->info->flags & 0x8000) {
        projectile = (Projectile *)moby->state;
    }
    return projectile;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Gives the vector unit length, or takes the other one when it is nearly zero. */
static __inline__ void NormalizeOr(VEC3 *v, const VEC4 *other)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length, scale;

    if (square < 9.53674316e-07f) {
        v->x = other->x;
        v->y = other->y;
        v->z = other->z;
        return;
    }
    length = sqrtf(square);
    scale = 1.0f / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ const unsigned int *Smaller(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

void HoloKnuckles_UpdateHolo__FP4MobyRUiRUcRfPC20ClankPunchAnimConfigP16ANIM_ManipulatorT5(Moby *moby, unsigned int *state,
    unsigned char *step, float *size, const ClankPunchAnimConfig *config, ANIM_Manipulator *left, ANIM_Manipulator *right)
{
    GadgetData *gadget = GADGET_GetData__FUi(14);
    PLAYER *player = g_pActivePlayer;
    int anim = MOBY_GetMobyAnim__FPC4Moby(player->moby);

    if (anim == config->firstAnim || anim == config->secondAnim) {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(player->moby);

        if (*state == 0) {
            if (anim == config->firstAnim && time >= config->start && time <= config->end) {
                *step = PickHologram(gadget);
                MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, *step, 1);
                MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 10, 1);
                if (GADGET_IsTransformed__FUi(14)) {
                    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003ACEA0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                } else {
                    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003ACE90, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                }
                *state = 1;
            } else if (anim == config->secondAnim) {
                if (config->alternate) {
                    *step = RandomIndex(2) + 8;
                    MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, *step, 1);
                } else {
                    *step = 2;
                }
                MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 10, 1);
                *state = 2;
            }
        } else if (anim == config->firstAnim && time >= config->end) {
            HoloKnuckles_TurnOffAllHolo__FP4Moby(moby);
            *state = 0;
        } else {
            float change;

            moby->scroll[0] += 6;
            moby->scroll[1] += 6;
            if (left != 0) {
                Copy(&left->scale, &D_L01_002AC320[*step]);
                left->scale.y *= *size;
            }
            if (right != 0) {
                Set(&right->scale, 1.5f, 1.5f, 1.5f);
                right->scale.x *= *size;
            }
            change = 0.5f;
            if (anim == config->secondAnim) {
                change = 0.2f;
            }
            *size += change;
            if (*size > 1.0f) {
                *size = RandomRange(1.0f, 1.0f + change);
            }
            if (anim == config->secondAnim) {
                Moby *found[16];
                unsigned int count;
                unsigned int i;

                count = PROJECTILE_FindProjectilesInSphere__FPP4MobyUiPC4VEC3fP4Moby(found, 16, (const VEC3 *)&moby->pos, 1.5f, 0);
                for (i = 0; i < count; i++) {
                    VEC3 direction;
                    Projectile *projectile;

                    Subtract(&direction, &moby->pos, &found[i]->pos);
                    NormalizeOr(&direction, &moby->row[2]);
                    projectile = GetProjectile(found[i]);
                    projectile->vtable->deflect((char *)projectile + projectile->vtable->deflectDelta, found[i], &direction, 0, 0);
                }
                count += LASERBOLTBASE_ReflectInSphere__FPC4VEC3f((const VEC3 *)&moby->pos, 1.5f);
                gadget->ammo -= *Smaller(&count, &gadget->ammo);
            }
        }
    } else {
        HoloKnuckles_TurnOffAllHolo__FP4Moby(moby);
        *size = 0.0f;
        *state = 0;
    }
}
