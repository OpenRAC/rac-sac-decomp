/* PLAYER_Update__FP6PLAYERf -- 852 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the player: health display, state logic (run twice
 * when he controls two bodies), weapon, level-up, movement prediction and
 * the link that keeps him registered in the dynamic world grid.
 *
 * Adapted from rac-sac-decomp src/levels/09_cafeteria/Arena2Cart_Moved__FP4Moby.c.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    char pad_00[0xC];
    int unk_0C;
    int unk_10;
    int unk_14;
    char pad_18[0x1C];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;       /* 0x4B */
} MobyType;

typedef struct {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x1F];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xB];
    unsigned char grid;                         /* 0x0F */
    Moby *moby;                                 /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct PLAYER PLAYER;

typedef struct {
    char pad_00[0x8];
    void (*preUpdate)(PLAYER *self);        /* 0x08 */
    char pad_0C[0x18];
    void (*postUpdate)(PLAYER *self);       /* 0x24 */
    char pad_28[0x14];
    void (*overrideUpdate)(PLAYER *self);   /* 0x3C */
} PlayerHandlers;

struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                   /* 0x030 */
    char pad_03C[0x5C];
    int unk_98;                 /* 0x098 */
    char pad_09C[0x1C8];
    unsigned int flags;         /* 0x264 */
    char pad_268[0x4];
    int vehicle;                /* 0x26C */
    char pad_270[0x4];
    float health;               /* 0x274 */
    float maxHealth;            /* 0x278 */
    char pad_27C[0x4C];
    VEC3 unk_2C8;               /* 0x2C8 */
    char pad_2D4[0x28];
    char predictor[0x8C];       /* 0x2FC */
    float unk_388;              /* 0x388 */
    char pad_38C[0x1E8];
    PlayerHandlers *handlers;   /* 0x574 */
    char pad_578[0x1E8];
    VEC3 unk_760;               /* 0x760 */
    char pad_76C[0x328];
    WorldGridTransientLink gridLink;    /* 0xA94 */
    char pad_AAC[0x4];
    void *constraints;          /* 0xAB0 */
};

extern int D_L01_0027DDBC;
extern VEC3 D_L01_002B85E0;
typedef struct { PLAYER *player; } ActivePlayer;
extern ActivePlayer g_pActivePlayer;
extern unsigned char g_player_inPrimaryUpdate;
extern VEC3 g_player_secondaryBoltMagnetPos;
extern WorldGrid G_dynaGrid[];

extern void HUD_SetMaxHealth__Ff(float health);
extern void HUD_SetCurrentHealth__Ff(float health);
extern void func_L01_17D7A8(PLAYER *self);
extern void func_L01_17BBA0(PLAYER *self);
extern void func_L01_17BFB8(PLAYER *self, float dt);
extern void WEAPON_Update__FP6PLAYERf(PLAYER *self, float dt);
extern int PLAYER_PlayerNeedsLevelUp__FP6PLAYER(PLAYER *self);
extern void PLAYER_LevelUpPlayer__FP6PLAYER(PLAYER *self);
extern void HEALTHUP_Start__FP6PLAYER(PLAYER *self);
extern void Predictor_Update__FP9PredictorPC4VEC3PC20PredictorConstraints(
    void *predictor, const void *position, const void *constraints);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC4 *min, VEC4 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC4 *min, const VEC4 *max,
    unsigned int attributes);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, const VEC4 *min, const VEC4 *max,
                                 unsigned int attributes, int grid)
{
    Unlink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int IsLarge(const VEC4 *min, const VEC4 *max)
{
    float width = max->x - min->x;
    float depth = max->z - min->z;

    if (width > 8.0f || depth > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ unsigned int GetGridAttributes(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int common = moby->flags & 0x1420;
    unsigned int plain = common | 1;
    unsigned int attributes = common | 0x81;

    if (form->unk_0C == 0) {
        attributes = plain;
    }
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->unk_4B == 1) {
        attributes |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ void UpdateGridLink(WorldGridTransientLink *link, unsigned int kind)
{
    VEC4 min;
    VEC4 max;
    unsigned int attributes = GetGridAttributes(link->moby) | kind;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->moby)) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    } else {
        Unlink(link);
    }
}

void PLAYER_Update__FP6PLAYERf(PLAYER *self, float dt)
{
    VEC3 magnetPos;
    int i;

    if (D_L01_0027DDBC != 0) {
        D_L01_0027DDBC--;
    }
    HUD_SetMaxHealth__Ff(self->maxHealth);
    HUD_SetCurrentHealth__Ff(self->health);
    magnetPos = D_L01_002B85E0;
    g_pActivePlayer.player = self;
    g_player_secondaryBoltMagnetPos = magnetPos;

    if (self->handlers->overrideUpdate != 0) {
        self->handlers->overrideUpdate(self);
        return;
    }

    Copy(&self->unk_760, &self->unk_2C8);
    if (self->flags & 0x8000) {
        for (i = 0; i < 2; i++) {
            g_player_inPrimaryUpdate = i == 0;
            func_L01_17D7A8(self);
            func_L01_17BBA0(self);
            if (self->handlers->preUpdate != 0) {
                self->handlers->preUpdate(self);
            }
            func_L01_17BFB8(self, dt);
            WEAPON_Update__FP6PLAYERf(self, dt);
        }
        g_player_inPrimaryUpdate = 1;
        if (PLAYER_PlayerNeedsLevelUp__FP6PLAYER(self)) {
            PLAYER_LevelUpPlayer__FP6PLAYER(self);
            HEALTHUP_Start__FP6PLAYER(self);
        }
    } else {
        func_L01_17D7A8(self);
    }

    if (self->handlers->postUpdate != 0) {
        self->handlers->postUpdate(self);
    }
    Predictor_Update__FP9PredictorPC4VEC3PC20PredictorConstraints(self->predictor, &self->pos, self->constraints);
    self->flags &= ~0x800000;
    self->unk_388 = 1.0f;
    self->unk_98 = 0;
    if (self->vehicle == 0) {
        UpdateGridLink(&self->gridLink, 0x40);
    }
    self->vehicle = 0;
}
