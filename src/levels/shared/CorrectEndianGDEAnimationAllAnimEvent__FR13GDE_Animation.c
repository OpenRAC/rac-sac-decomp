/* CorrectEndianGDEAnimationAllAnimEvent__FR13GDE_Animation -- 1060 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of every event of an animation.
 */

typedef struct AnimEvent {
    char pad_00[0x20];
    unsigned int field_20;      /* 0x20 */
    unsigned int field_24;      /* 0x24 */
    unsigned int field_28;      /* 0x28 */
    unsigned int field_2C;      /* 0x2C */
    unsigned int field_30;      /* 0x30 */
    unsigned int field_34;      /* 0x34 */
    unsigned int field_38;      /* 0x38 */
    char pad_3C[0x20];
    unsigned int field_5C;      /* 0x5C */
    unsigned int field_60;      /* 0x60 */
    unsigned int field_64;      /* 0x64 */
    unsigned int field_68;      /* 0x68 */
    unsigned int field_6C;      /* 0x6C */
} AnimEvent;

typedef struct GDE_Animation {
    char pad_00[8];
    AnimEvent *events;          /* 0x08 */
    char pad_0C[0x29];
    unsigned char eventCount;   /* 0x35 */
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

static __inline__ AnimEvent *EventAt(GDE_Animation *self, unsigned int i)
{
    return &self->events[i];
}

static __inline__ void ReverseEvent(AnimEvent *event)
{
    Reverse32(&event->field_20);
    Reverse32(&event->field_24);
    Reverse32(&event->field_28);
    Reverse32(&event->field_2C);
    Reverse32(&event->field_30);
    Reverse32(&event->field_34);
    Reverse32(&event->field_38);
    Reverse32(&event->field_5C);
    Reverse32(&event->field_60);
    Reverse32(&event->field_64);
    Reverse32(&event->field_68);
    Reverse32(&event->field_6C);
}

void CorrectEndianGDEAnimationAllAnimEvent__FR13GDE_Animation(GDE_Animation *self)
{
    unsigned int i;

    for (i = 0; i < self->eventCount; i++) {
        ReverseEvent(EventAt(self, i));
    }
}
