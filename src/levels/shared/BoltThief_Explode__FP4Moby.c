/* BoltThief_Explode__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the explosion effect at the bolt thief and plays the explosion sound
 * of the bank its form uses.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    float matrix[3][4];         /* 0x00 */
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x40 - 0x3C];
    struct MobyType *type;      /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x54 - 0x45];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    unsigned int field_5C;      /* 0x5C */
    char pad_60[0x64 - 0x60];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x80 - 0x68];
} Moby;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int soundBank;     /* 0x20 */
    char pad_24[0x34 - 0x24];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
} MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L16_003B90E8[];
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

void BoltThief_Explode__FP4Moby(Moby *self)
{
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x15, &self->pos);
    if (self->type->forms[self->form].soundBank == 0x0CAD4AF1) {
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003B90E8[0], 1.0f, 1.0f, 1, 1.0f, 0, 0);
    } else {
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003B90E8[1], 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
}
