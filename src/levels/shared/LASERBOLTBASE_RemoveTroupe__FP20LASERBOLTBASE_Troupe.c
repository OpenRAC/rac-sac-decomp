/* LASERBOLTBASE_RemoveTroupe__FP20LASERBOLTBASE_Troupe -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a group of bolts out of the list of live groups. Its place is filled
 * with the slot just past the last entry, as in the original game.
 */

typedef struct LASERBOLTBASE_Troupe LASERBOLTBASE_Troupe;

typedef struct TroupeCount {
    int value;                              /* 0x00 */
} TroupeCount;

extern TroupeCount D_L01_0026CD60;                      /* number of live troupes */
extern LASERBOLTBASE_Troupe *D_L01_003B2C88[];  /* the live troupes */

void LASERBOLTBASE_RemoveTroupe__FP20LASERBOLTBASE_Troupe(LASERBOLTBASE_Troupe *troupe)
{
    int i;

    for (i = 0; i < D_L01_0026CD60.value; i++) {
        if (D_L01_003B2C88[i] == troupe) {
            D_L01_003B2C88[i] = D_L01_003B2C88[D_L01_0026CD60.value--];
        }
    }
}
