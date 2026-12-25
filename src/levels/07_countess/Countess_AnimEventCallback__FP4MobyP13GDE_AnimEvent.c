/* Countess_AnimEventCallback__FP4MobyP13GDE_AnimEvent -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the animation event is the one the Countess handles herself
 * while her animation sounds are switched off.
 */

typedef struct Moby Moby;

typedef struct GDE_AnimEvent {
    char pad_00[0x24];
    unsigned int id;                /* 0x24 */
} GDE_AnimEvent;

/* Set while the animation sounds are off: Countess_EnableAnimSounds stores the inverse. */
extern unsigned char D_L07_0025AF64;

int Countess_AnimEventCallback__FP4MobyP13GDE_AnimEvent(Moby *moby, GDE_AnimEvent *event)
{
    if (D_L07_0025AF64 && event->id == 0x0FDA0134)
        return 1;
    return 0;
}
