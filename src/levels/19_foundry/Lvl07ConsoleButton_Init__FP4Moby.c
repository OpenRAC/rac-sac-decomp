/* Lvl07ConsoleButton_Init__FP4Moby -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Normalizes the button's mode, colours it green when on and red when off, and
 * sets its draw distances.
 */

typedef struct Color {
    unsigned char c[4];
} Color;

typedef struct ApeObj {
    char pad_00[0x130];
    Color color; /* 0x130 */
} ApeObj;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
    char pad_46[6];
    ApeObj *object; /* 0x4C */
    char pad_50[0x14];
    unsigned int flags; /* 0x64 */
    char pad_68[4];
    unsigned int color; /* 0x6C */
    char pad_70[6];
    unsigned char drawDistance;   /* 0x76 */
    unsigned char updateDistance; /* 0x77 */
} Moby;

static __inline__ void Unpack(Color *out, unsigned int packed)
{
    out->c[0] = packed;
    out->c[1] = packed >> 8;
    out->c[2] = packed >> 16;
    out->c[3] = packed >> 24;
}

static __inline__ void SetObjectColor(ApeObj *object, const Color *in)
{
    Color color = *in;

    object->color = color;
}

int Lvl07ConsoleButton_Init__FP4Moby(Moby *moby)
{
    if (moby->mode == 1) {
        moby->mode = 1;
        moby->color = 0xFF00FF00;
    } else {
        moby->mode = 0;
        moby->color = 0xFF0000FF;
    }
    if (moby->object != 0) {
        Color color;

        Unpack(&color, moby->color);
        SetObjectColor(moby->object, &color);
    }
    moby->flags |= 0x10;
    moby->updateDistance = 40;
    moby->drawDistance = 40;
    return 1;
}
