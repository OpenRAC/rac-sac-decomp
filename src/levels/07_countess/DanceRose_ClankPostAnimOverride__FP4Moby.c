/* DanceRose_ClankPostAnimOverride__FP4Moby -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the callback of the rose in Clank's hand and the extra callback, then
 * puts the roses of Clank and the Countess in place on the animated Clank.
 */

struct Moby;

typedef void (*MobyCallback)(struct Moby *moby);

typedef struct RoseState {
    int unk_00;                     /* 0x00 */
    MobyCallback postAnim;          /* 0x04 */
} RoseState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    RoseState *state;               /* 0x58 */
} Moby;

extern Moby *D_L07_0025B150[];
extern MobyCallback D_L07_0025B140;

extern void DanceRose_ClankRoseOnClank__FP4MobyT0(Moby *clank, Moby *rose);
extern void DanceRose_CountessRoseOnClank__FP4MobyT0(Moby *clank, Moby *rose);
extern void DanceRose_CountessRoseOnClankSuccess__FP4MobyT0(Moby *clank, Moby *rose);

void DanceRose_ClankPostAnimOverride__FP4Moby(Moby *self)
{
    Moby *rose = D_L07_0025B150[0];
    Moby *countessRose;

    rose->state->postAnim(self);
    if (D_L07_0025B140) {
        D_L07_0025B140(self);
    }
    if (rose->mode == 0) {
        DanceRose_ClankRoseOnClank__FP4MobyT0(self, rose);
    }
    countessRose = D_L07_0025B150[1];
    if (countessRose->mode == 0) {
        DanceRose_CountessRoseOnClank__FP4MobyT0(self, countessRose);
    } else if (countessRose->mode == 2) {
        DanceRose_CountessRoseOnClankSuccess__FP4MobyT0(self, countessRose);
    }
}
