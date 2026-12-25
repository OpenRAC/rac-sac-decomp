/* BOLTACTOR_SpewBolts__FPC7MATRIX4Ui -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spews bolts worth the given amount at a matrix: the amount is split over the
 * five bolt forms, from the last to the first, and that many bolts of each are
 * emitted. A bolt is worth four times as much in replay mode. The counts are
 * cleared first, although the loop then sets every one of them.
 */

typedef struct MATRIX4 MATRIX4;

typedef struct BoltForm {
    int model;                              /* 0x00 */
    unsigned int value;                     /* 0x04 */
    char pad_08[0x24];
} BoltForm;

extern unsigned char D_L01_0026B284;
extern int G_nBoltsSpawned;
extern const BoltForm D_L01_002AAAA8[5];
extern void *memset(void *dst, int value, unsigned int size);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void BOLTACTOR_EmitRandom__F16BOLTACTOR_FormIDPC7MATRIX4(int form, const MATRIX4 *matrix);

static __inline__ unsigned int BoltValue(const BoltForm *form)
{
    return GLOBALVARS_IsInReplayMode__Fv() ? form->value << 2 : form->value;
}

void BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int amount)
{
    if (D_L01_0026B284) {
        int counts[5];
        int i;
        unsigned int form;

        G_nBoltsSpawned += amount;
        memset(counts, 0, sizeof(counts));
        amount = (amount + 3) / 4 * 4;
        for (i = 4; i != -1; i--) {
            unsigned int value = BoltValue(&D_L01_002AAAA8[i]);

            counts[i] = amount / value;
            amount -= value * counts[i];
        }
        for (form = 0; form < 5; form++) {
            int count = counts[form];
            int n;

            for (n = 0; n < count; n++) {
                BOLTACTOR_EmitRandom__F16BOLTACTOR_FormIDPC7MATRIX4(form, matrix);
            }
        }
    }
}
