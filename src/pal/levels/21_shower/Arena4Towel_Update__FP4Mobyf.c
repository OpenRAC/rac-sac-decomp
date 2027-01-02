/* Arena4Towel_Update__FP4Mobyf -- 560 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * In mode 0 the towel fades out until it is destroyed. In mode 1 it follows the player's
 * moby; once its animation time is no longer above zero it is destroyed, the effects of
 * the player's moby are removed and mesh group 1 of that moby is shown. The first method
 * called on each effect returns a value that is not used, and the head of the effect list
 * is set to zero although the loop before it only ends when the head is zero.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby Moby;
typedef struct Effect Effect;

typedef struct EffectVtable {
    char pad_00[0x10];
    short deleteDelta;              /* 0x10 */
    short deleteIndex;              /* 0x12 */
    void (*destroy)(void *self, Moby *moby); /* 0x14 */
    char pad_18[8];
    short removeDelta;              /* 0x20 */
    short removeIndex;              /* 0x22 */
    int (*remove)(void *self, Moby *moby); /* 0x24 */
} EffectVtable;

struct Effect {
    char pad_00[8];
    const EffectVtable *vtable;     /* 0x08 */
};

typedef struct EffectManager {
    Effect *first;                  /* 0x00 */
} EffectManager;

typedef struct MobyFunctions {
    char pad_00[0x60];
    EffectManager *(*getEffectManager)(Moby *moby); /* 0x60 */
} MobyFunctions;

typedef struct MobyType {
    char pad_00[0x10];
    MobyFunctions *functions;       /* 0x10 */
} MobyType;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44;
    unsigned char mode;             /* 0x45 */
    char pad_46[0x22];
    unsigned int color;             /* 0x68 */
    char pad_6C[4];
    float timer;                    /* 0x70 */
};

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern unsigned int fptoui(float x);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned int group, int enabled);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

/* Removes and destroys every effect of a moby. */
static __inline__ void ClearEffects(Moby *moby)
{
    if (moby->type->functions->getEffectManager != 0) {
        EffectManager *manager = moby->type->functions->getEffectManager(moby);

        while (manager->first != 0) {
            Effect *effect = manager->first;

            effect->vtable->remove((char *)effect + effect->vtable->removeDelta, moby);
            effect->vtable->destroy((char *)effect + effect->vtable->deleteDelta, moby);
        }
        moby->type->functions->getEffectManager(moby)->first = 0;
    }
}

void Arena4Towel_Update__FP4Mobyf(Moby *self, float dt)
{
    if (self->mode == 0) {
        self->timer -= 1.0f;
        if (self->timer < 0.0f)
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        if (self->timer < 75.0f)
            self->color = (fptoui(self->timer / 75.0f * 255.0f) << 24) | 0xFFFFFF;
    } else if (self->mode == 1) {
        if (MOBY_GetMobyAnimTime__FPC4Moby(self) <= 0.0f) {
            Moby *moby;

            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            moby = g_pActivePlayer->moby;
            ClearEffects(moby);
            MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 1, 1);
        } else {
            CopyMatrix(&self->matrix, &g_pActivePlayer->moby->matrix);
        }
    }
}
