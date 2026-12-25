/* DanceRose_CountessPostAnimOverride__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Post-animation callback of the countess: calls the callback that her rose
 * replaced, then attaches the roses that are active.
 */

struct Moby;

typedef struct RoseState {
    int type;                                   /* 0x00 */
    void (*prev_callback)(struct Moby *moby);   /* 0x04 */
} RoseState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    RoseState *state;               /* 0x58 */
} Moby;

extern Moby *D_L07_0025B150[];
extern void DanceRose_CountessRoseOnCountess__FP4MobyT0(Moby *countess, Moby *rose);
extern void DanceRose_ClankRoseOnCountess__FP4MobyT0(Moby *countess, Moby *rose);

void DanceRose_CountessPostAnimOverride__FP4Moby(Moby *self)
{
    Moby *rose = D_L07_0025B150[1];

    rose->state->prev_callback(self);
    if (rose->mode == 1) {
        DanceRose_CountessRoseOnCountess__FP4MobyT0(self, rose);
    }
    if (D_L07_0025B150[0]->mode == 1) {
        DanceRose_ClankRoseOnCountess__FP4MobyT0(self, D_L07_0025B150[0]);
    }
}
