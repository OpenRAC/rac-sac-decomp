/* LASERBOLTBASE_AddTroupe__FP20LASERBOLTBASE_Troupe -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a group of bolts to the list of live groups unless it is already there.
 */

typedef struct LASERBOLTBASE_Troupe LASERBOLTBASE_Troupe;

typedef struct TroupeCount {
    int value;                              /* 0x00 */
} TroupeCount;

extern TroupeCount D_L01_0026CD60;              /* number of live troupes */
extern LASERBOLTBASE_Troupe *D_L01_003B2C88[];  /* the live troupes */

void LASERBOLTBASE_AddTroupe__FP20LASERBOLTBASE_Troupe(LASERBOLTBASE_Troupe *troupe)
{
    int i;

    for (i = 0; i < D_L01_0026CD60.value; i++) {
        if (D_L01_003B2C88[i] == troupe) {
            return;
        }
    }
    D_L01_0026CD60.value++;
    D_L01_003B2C88[D_L01_0026CD60.value - 1] = troupe;
}
