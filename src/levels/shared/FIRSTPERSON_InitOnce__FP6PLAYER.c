/* FIRSTPERSON_InitOnce__FP6PLAYER -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the first person view of the player once: its overlay texture, its input
 * source and the default field of view.
 */

typedef struct FirstPersonFlags {
    unsigned int active : 1;
    unsigned int bit_1 : 1;
    unsigned int bit_2 : 1;
} FirstPersonFlags;

typedef struct PLAYER {
    char pad_000[0x578];
    char unk_578[0xA4];             /* 0x578 */
    int viewMode;                   /* 0x61C */
    char pad_620[0x7C];
    void *unk_69C;                  /* 0x69C */
    int unk_6A0;                    /* 0x6A0 */
    float fov;                      /* 0x6A4 */
    char pad_6A8[4];
    FirstPersonFlags flags;         /* 0x6AC */
    char pad_6B0[0x3C];
    int overlayTexture;             /* 0x6EC */
    int unk_6F0;                    /* 0x6F0 */
    char pad_6F4[8];
    unsigned char unk_6FC;          /* 0x6FC */
} PLAYER;

extern int LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(unsigned int asset, int kind);
extern float CAMERA_GetDefaultFov__Fv(void);

void FIRSTPERSON_InitOnce__FP6PLAYER(PLAYER *self)
{
    self->viewMode = 5;
    self->flags.active = 0;
    self->overlayTexture = LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(0x39, 8);
    self->unk_6F0 = 0;
    self->unk_6FC = 0;
    self->flags.bit_2 = 1;
    self->unk_69C = self->unk_578;
    self->unk_6A0 = 0;
    self->fov = CAMERA_GetDefaultFov__Fv();
}
