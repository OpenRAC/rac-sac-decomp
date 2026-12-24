/* FloatUpText_Spawn__FP4MobyPC17FloatUpTextConfig -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a floating text from the troupe, constructs it and starts it above a
 * moby.
 */

typedef struct Moby Moby;
typedef struct ACTOR_Troupe ACTOR_Troupe;
typedef struct FloatUpTextConfig FloatUpTextConfig;

typedef struct FloatUpText {
    int unk_00;                         /* 0x00 */
    int unk_04;                         /* 0x04 */
    const void *vtbl;                   /* 0x08 */
    const FloatUpTextConfig *config;    /* 0x0C */
    int textId;                         /* 0x10 */
    unsigned int timer;                 /* 0x14 */
} FloatUpText;

extern ACTOR_Troupe D_L01_003B2C48;
extern const char _vt$11FloatUpText[];

extern FloatUpText *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, ACTOR_Troupe *troupe, int count);
extern void Spawn__11FloatUpTextP4MobyPC17FloatUpTextConfig(FloatUpText *self, Moby *moby, const FloatUpTextConfig *config);

static __inline__ FloatUpText *Construct(FloatUpText *self)
{
    if (self != 0) {
        self->unk_00 = 0;
        self->unk_04 = 0;
        self->vtbl = _vt$11FloatUpText;
        self->timer = 0;
    }
    return self;
}

void FloatUpText_Spawn__FP4MobyPC17FloatUpTextConfig(Moby *moby, const FloatUpTextConfig *config)
{
    int ok = 0;
    FloatUpText *text = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, &D_L01_003B2C48, 1);

    if (ok)
        Spawn__11FloatUpTextP4MobyPC17FloatUpTextConfig(Construct(text), moby, config);
}
