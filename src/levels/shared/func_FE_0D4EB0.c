/* func_FE_0D4EB0 -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances a small date record: day at offset 5, month at offset 6 (1-12),
 * year at offset 7. February gets 29 days when the year is a multiple of 4.
 */

typedef struct {
    signed char d[12];
} MonthDaysTable;

extern MonthDaysTable D_FE_0013F118;

void func_FE_0D4EB0(unsigned char *self)
{
    MonthDaysTable days = D_FE_0013F118;

    self[5] = self[5] + 1;
    if ((self[7] & 3) == 0) {
        days.d[1] = 29;
    }
    if (days.d[self[6] - 1] < self[5]) {
        self[5] = 1;
        self[6] = self[6] + 1;
        if (self[6] == 13) {
            if (self[7] == 99) {
                self[7] = 0;
            } else {
                self[7] = self[7] + 1;
            }
            self[6] = 1;
        }
    }
}
