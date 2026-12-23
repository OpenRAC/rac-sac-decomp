/* Begin__9QwarkIdle -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the idle state: clears its field in Qwark's data and blends to the
 * first animation.
 */

typedef struct Moby Moby;

typedef struct QwarkData {
    unsigned char pad_00[0x260];
    Moby *moby;                 /* 0x260 */
    unsigned char pad_264[0x158];
    int field_3BC;              /* 0x3BC */
} QwarkData;

typedef struct QwarkMachine {
    unsigned char pad_00[0x10];
    QwarkData *qwark;           /* 0x10 */
} QwarkMachine;

typedef struct QwarkIdle {
    void *vtable;               /* 0x00 */
    QwarkMachine *owner;        /* 0x04 */
} QwarkIdle;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);

void Begin__9QwarkIdle(QwarkIdle *self)
{
    QwarkData *qwark = self->owner->qwark;

    qwark->field_3BC = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(qwark->moby, 0, 0.15f, 0, 1, 0.0f);
}
