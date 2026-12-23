/* CorrectEndianGDEAnimation__FR13GDE_Animation -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of an animation: its controller and event pointers and its number fields.
 */

struct GDE_AnimationController;
struct GDE_AnimEvent;

typedef struct GDE_Animation {
    char pad_00[8];
    struct GDE_AnimEvent *events;                       /* 0x08 */
    struct GDE_AnimationController *controllers[6];     /* 0x0C */
    unsigned int field_24;                              /* 0x24 */
    unsigned int field_28;                              /* 0x28 */
    unsigned short field_2C;                            /* 0x2C */
} GDE_Animation;

union Word32 {
    unsigned int value;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } bytes;
};

union Half16 {
    unsigned short value;
    struct {
        unsigned char b0;
        unsigned char b1;
    } bytes;
};

extern void ApeEndianSwap__H1Z23GDE_AnimationController_RPX01_v(struct GDE_AnimationController **p);
extern void ApeEndianSwap__H1Z13GDE_AnimEvent_RPX01_v(struct GDE_AnimEvent **p);

static __inline__ void Reverse32(unsigned int *field)
{
    union Word32 w;
    unsigned char *p = (unsigned char *)field;

    w.bytes.b3 = p[0];
    w.bytes.b2 = p[1];
    w.bytes.b1 = p[2];
    w.bytes.b0 = p[3];
    *field = w.value;
}

static __inline__ void Reverse16(unsigned short *field)
{
    union Half16 h;
    unsigned char *p = (unsigned char *)field;

    h.bytes.b1 = p[0];
    h.bytes.b0 = p[1];
    *field = h.value;
}

void CorrectEndianGDEAnimation__FR13GDE_Animation(GDE_Animation *anim)
{
    unsigned int i;

    for (i = 0; i < 6; i++) {
        ApeEndianSwap__H1Z23GDE_AnimationController_RPX01_v(&anim->controllers[i]);
    }
    ApeEndianSwap__H1Z13GDE_AnimEvent_RPX01_v(&anim->events);
    Reverse32(&anim->field_24);
    Reverse32(&anim->field_28);
    Reverse16(&anim->field_2C);
}
