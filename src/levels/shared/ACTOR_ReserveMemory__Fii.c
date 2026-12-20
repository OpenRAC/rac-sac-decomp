/* ACTOR_ReserveMemory__Fii -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Before the actor system is set up, raises its two reserve sizes to at least
 * the current level's entries in the per-level table.
 */

typedef struct ACTOR_Reserve {
    unsigned short first;       /* 0x00 */
    unsigned short second;      /* 0x02 */
} ACTOR_Reserve;

typedef struct ACTOR_Globals {
    unsigned char inited;       /* 0x00 */
    char pad_01[0xB];
    int reserveFirst;           /* 0x0C */
    int reserveSecond;          /* 0x10 */
} ACTOR_Globals;

extern int G_levelId;
extern ACTOR_Reserve D_L01_00254E40[];
extern ACTOR_Globals D_L01_0031F560;

void ACTOR_ReserveMemory__Fii(int a, int b)
{
    int first = D_L01_00254E40[G_levelId].first;
    int second = D_L01_00254E40[G_levelId].second;

    if (!D_L01_0031F560.inited) {
        if (D_L01_0031F560.reserveFirst < first)
            D_L01_0031F560.reserveFirst = first;
        if (D_L01_0031F560.reserveSecond < second)
            D_L01_0031F560.reserveSecond = second;
    }
}
