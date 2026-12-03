/* Adapted from OpenRAC/rac2-decomp b56f1b617125, src/core/00123930.c.
 * The source is distributed under GPL-3.0, retaining upstream notices. */

/* Count the records of the chain at `record` that are usable: each record
   carries its own size in word 0 and the chain ends at a zero size, exactly
   as the catalogue walker func_00123978 next door. */
/* Counts how many records in a chain are usable. */
int func_00117AD8(int *record) {
    int count = 0;
    if (record[0] != 0) {
        do {
            if (record[1] != 0 && record[2] != 0) {
                count++;
            }
            record = (int *)((char *)record + record[0] + 4);
        } while (record[0] != 0);
    }
    return count;
}
