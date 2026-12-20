/* MOBY_GetBoltBaseFraction__FPC4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the index of the moby's 80-byte record in the scene table, maps it
 * through a byte table to an 8-byte entry and returns that entry's float.
 */

typedef struct Rec50 {
    char pad_00[0x50];
} Rec50;

typedef struct Moby {
    char pad_00[0x40];
    Rec50 *rec;          /* 0x40 */
} Moby;

typedef struct Scene {
    char pad_00[0x34];
    Rec50 *recs;         /* 0x34 */
} Scene;

typedef struct BoltBase {
    float fraction;      /* 0x00 */
    int pad_04;
} BoltBase;

extern Scene *G_UberBOG;
extern unsigned char *D_L01_00254FC4;
extern BoltBase *D_L01_00254FC0;

float MOBY_GetBoltBaseFraction__FPC4Moby(const Moby *moby)
{
    return D_L01_00254FC0[D_L01_00254FC4[moby->rec - G_UberBOG->recs]].fraction;
}
