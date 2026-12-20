/* CrateAmmo_Break__FP4MobybN21 -- 508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks an ammo crate: unless suppressed it emits chunks and plays the
 * break sound, then spawns the most needed ammo pickup (and, one time in ten,
 * a second one) at the crate position and deletes the crate.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_15F268.c.
 */

typedef struct PLAYER PLAYER;
typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;

typedef struct Info {
    char pad_00[0x12];
    unsigned char kind_12;
} Info;

typedef struct PickInfo {
    char pad_00[0x18];
    unsigned char id_18;
} PickInfo;

typedef struct Moby {
    char pad_00[0x30];
    float pos_30[4];
    char pad_40[0x14];
    void *info_54;
} Moby;

typedef struct Pickup {
    char pad_00[0x30];
    float pos_30[4];
    char pad_40[0x14];
    PickInfo *info_54;
} Pickup;

typedef struct GadgetDef {
    char pad_00[0x48];
    unsigned int f_48;
} GadgetDef;

extern PLAYER *g_pActivePlayer;
extern SOUND_ASSET_HANDLE D_L01_003ACAD0;

extern int rand(void);
extern void CrateChunkController_EmitChunks__FPC7MATRIX49CrateType(Moby *m, int type);
extern void CrateShared_Break__FP4Moby(Moby *m);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(SOUND_ASSET_HANDLE *handle, const void *pos, float a, float b, int c, float d, float e, float f);
extern Pickup *CrateAmmo_CreateMostNeededAmmo__FP4MobyPUcP6PLAYER(Moby *m, unsigned char *out, PLAYER *p);
extern GadgetDef *GADGET_GetDataDef__FUi(unsigned int id);
extern Pickup *PowerupShared_Spawn__FUiUiPC7MATRIX4(unsigned int a, unsigned int b, const void *m);
extern void CrateAmmo_Delete__FP4MobybT0T1(Moby *m, int a, Pickup *p, int b);

static __inline__ void Place(Pickup *p, Moby *m, unsigned char *id)
{
    float *d;
    float *s;

    p->info_54->id_18 = *id;
    d = p->pos_30;
    s = m->pos_30;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    p->pos_30[1] = p->pos_30[1] + 0.2f;
}

int CrateAmmo_Break__FP4MobybN21(Moby *self, int a, int b, int c)
{
    Info *info;
    Pickup *p;
    GadgetDef *d;
    unsigned char id;
    int mode;

    mode = 1;
    info = (Info *)self->info_54;
    id = 0;
    if ((float)rand() * 4.656612873077393e-10f < 0.1f) {
        mode = 2;
    }
    if (b == 0) {
        if (info->kind_12 == 0x11) {
            CrateChunkController_EmitChunks__FPC7MATRIX49CrateType(self, 4);
        } else {
            CrateChunkController_EmitChunks__FPC7MATRIX49CrateType(self, 3);
        }
        CrateShared_Break__FP4Moby(self);
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L01_003ACAD0, self->pos_30, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
    p = CrateAmmo_CreateMostNeededAmmo__FP4MobyPUcP6PLAYER(self, &id, g_pActivePlayer);
    d = GADGET_GetDataDef__FUi(id);
    if (p != 0) {
        Place(p, self, &id);
    }
    if (mode == 2) {
        p = PowerupShared_Spawn__FUiUiPC7MATRIX4(0x23823240, d->f_48, self);
        if (p != 0) {
            Place(p, self, &id);
        }
    }
    CrateAmmo_Delete__FP4MobybT0T1(self, a, p, c);
    return 1;
}
