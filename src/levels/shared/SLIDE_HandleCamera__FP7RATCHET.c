/* SLIDE_HandleCamera__FP7RATCHET -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the camera driver into the slide camera state from the camera settings
 * block: zeroes the joystick targets, sets the look-up blend, picks the larger
 * of 1.0 and the settings distance, optionally latches a non-zero value from
 * the state table into the global height, then sets the height.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0518F0.c.
 */
typedef struct SlideCamSettings {
    char pad_00[0x14];
    struct SlideCamTable *t_14;   /* 0x14 */
    char pad_18[4];
    float f1C;                    /* 0x1C */
    char pad_20[4];
    float f24;                    /* 0x24 */
} SlideCamSettings;

typedef struct SlideCamTable {
    char pad_00[4];
    char *items_04;              /* 0x04 */
    char pad_08[0xE];
    unsigned char b16;           /* 0x16 */
} SlideCamTable;

typedef struct SlideCamPlayer {
    char pad_00[0x54];
    SlideCamSettings *s_54;      /* 0x54 */
} SlideCamPlayer;

typedef struct SlideGlobals {
    char pad_00[0x10];
    int w10;                     /* 0x10 */
    char pad_14[0x18];
    SlideCamPlayer *p_2C;        /* 0x2C */
    char pad_30[4];
    float f34;                   /* 0x34 */
} SlideGlobals;

extern SlideGlobals D_L03_003DDE38;

extern void CAMDRIVER_SetTargetJoyInputs__Fff(float x, float y);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float value, int slot, float blend, int mode);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float value, int slot, float blend, int mode);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float value, int slot, float blend, int mode);

static inline float *maxp(float *a, float *b)
{
    return (*a < *b) ? b : a;
}

void SLIDE_HandleCamera__FP7RATCHET(void *self)
{
    SlideCamSettings *s;
    float one;
    float *m;
    float *e;

    s = D_L03_003DDE38.p_2C->s_54;
    CAMDRIVER_SetTargetJoyInputs__Fff(0.0f, 0.0f);
    CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(s->f24, 10, 1.0f, 2);
    one = 1.0f;
    m = maxp(&one, &s->f1C);
    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(*m, 10, 1.0f, 2);
    if (s->t_14->b16 != 0) {
        e = *(float **)(s->t_14->items_04 + D_L03_003DDE38.w10 * 16 + 0xC);
        if (e != 0) {
            if (*e != 0.0f)
                D_L03_003DDE38.f34 = *e;
        }
    }
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(D_L03_003DDE38.f34, 10, 1.0f, 2);
}
