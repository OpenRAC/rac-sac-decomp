/* GooSplasher_Init__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Links the tie record held by the moby, then returns -1 when that tie's
 * breakable has been destroyed and 1 otherwise.
 */

struct Obj;

struct TieLink {
    struct Obj *obj;                /* 0x00 */
};

struct Moby {
    char pad0[0x54];
    struct TieLink *link;           /* 0x54 */
};

extern void MOBY_InitTieLink__FP7TieLink(struct TieLink *link);
extern int TIE_IsBreakableDestroyed__FPC3Tie(const struct Obj *o);

int GooSplasher_Init__FP4Moby(struct Moby *moby)
{
    struct TieLink *link = moby->link;
    int destroyed;

    MOBY_InitTieLink__FP7TieLink(link);
    destroyed = TIE_IsBreakableDestroyed__FPC3Tie(link->obj);
    if (destroyed)
        return -1;
    return 1;
}
