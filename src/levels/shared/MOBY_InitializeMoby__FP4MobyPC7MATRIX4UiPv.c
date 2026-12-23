/* MOBY_InitializeMoby__FP4MobyPC7MATRIX4UiPv -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a moby from its type: places it, copies its parameters, activates it
 * and runs the init methods. Returns 0 if the type refuses the moby.
 */

typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Moby Moby;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct Collision {
    char pad_00[0x24];
    int (*init)(Moby *moby);                /* 0x24 */
} Collision;

typedef struct MobyType {
    char pad_00[8];
    void *defaultParams;                    /* 0x08 */
    char pad_0C[4];
    Collision *collision;                   /* 0x10 */
    int (*init)(Moby *moby);                /* 0x14 */
    char pad_18[0x20];
    u32 paramsSize;                         /* 0x38 */
    char pad_3C[0xE];
    u8 defaultMode;                         /* 0x4A */
} MobyType;

typedef struct Sub {
    char pad_00[0xD4];
    int field_D4;                           /* 0xD4 */
} Sub;

struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    u8 form;                                /* 0x44 */
    u8 mode;                                /* 0x45 */
    char pad_46[2];
    Sub *sub;                               /* 0x48 */
    char pad_4C[8];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    int field_5C;                           /* 0x5C */
    int field_60;                           /* 0x60 */
    u32 flags;                              /* 0x64 */
};

typedef struct MobyCount {
    int value;
} MobyCount;

extern MobyCount G_nActiveMobys;
extern void *memcpy(void *dst, const void *src, u32 size);
extern void MOBY_SetActive__FP4Mobyb(Moby *moby, int active);
extern void func_L01_05DBC8(Moby *moby);

int MOBY_InitializeMoby__FP4MobyPC7MATRIX4UiPv(Moby *self, const MATRIX4 *matrix, u32 mode, void *params)
{
    MobyType *type;

    G_nActiveMobys.value++;
    if (self->sub != 0) {
        self->sub->field_D4 = 0;
    }
    func_L01_05DBC8(self);
    type = self->type;
    if (matrix != 0) {
        self->matrix = *matrix;
    }
    if (self->params != 0) {
        memcpy(self->params, params != 0 ? params : type->defaultParams, type->paramsSize);
    }
    self->field_5C = 0;
    self->field_60 = 0;
    self->flags = 0;
    MOBY_SetActive__FP4Mobyb(self, 1);
    if (mode == 0xFF) {
        self->mode = type->defaultMode;
    } else {
        self->mode = mode;
    }
    if (self->type->collision->init != 0) {
        self->type->collision->init(self);
    }
    if (!type->init(self)) {
        MOBY_SetActive__FP4Mobyb(self, 0);
        G_nActiveMobys.value--;
        return 0;
    }
    return 1;
}
