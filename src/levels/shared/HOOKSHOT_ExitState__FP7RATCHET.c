/* HOOKSHOT_ExitState__FP7RATCHET -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the hookshot's up vector to the global up vector and, when the
 * attached gun is of the expected type, stops its refire and clears
 * its stored counter.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_066128.c.
 */

typedef struct {
    float v0;
    float v1;
    float v2;
    float v3;
} Vec4;

typedef struct {
    char pad_00[0xB0];
    unsigned int w_B0;
} Sub48;

typedef struct {
    char pad_00[0x30];
    unsigned int w_30;
} Inner;

typedef struct {
    char pad_00[0x40];
    Inner *p_40;
    char pad_44[0x48 - 0x44];
    Sub48 *p_48;
} Gun;

typedef struct {
    char pad_00[0x1FC];
    Vec4 up_1FC;
    char pad_20C[0x3B4 - 0x20C];
    Gun *p_3B4;
} Ratchet;

extern Vec4 G_UpVector;
extern void Hypershot_SetRefire__FP4Moby(void *gun);

void HOOKSHOT_ExitState__FP7RATCHET(Ratchet *self)
{
    Gun *gun;
    Vec4 *up;

    up = &self->up_1FC;
    up->v0 = G_UpVector.v0;
    up->v1 = G_UpVector.v1;
    up->v2 = G_UpVector.v2;
    up->v3 = G_UpVector.v3;
    gun = self->p_3B4;
    if (gun != 0 && gun->p_40->w_30 == 0x4B6F098C) {
        Hypershot_SetRefire__FP4Moby(gun);
        self->p_3B4->p_48->w_B0 = 0;
    }
}
