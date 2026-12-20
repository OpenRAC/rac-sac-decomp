/* CFG_ReleaseGroup__FiP8CfgGroup -- 172 bytes. FE.REL 0x0444E0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xC; 5 of 43 words differ.
 * The loop body matches, but the prologue is scheduled differently: retail
 * saves the callee-saved registers and the return address before the count
 * test and copies the arguments after it, whereas the compiled code copies
 * the arguments earlier and interleaves them with the saves. Mismatch
 * class: prologue scheduling.
 *
 * Walks a given number of 0x24-byte config group entries, releasing each
 * entry's field block through the config release helpers and freeing the
 * block unless the entry's flag is -1.
 *
 * Reopen by replacing the early return with a wrapping if (n > 0) around
 * the do-while, or by using a for loop with the counter test at the top, so
 * the count test is placed ahead of the argument copies.
 */
typedef struct CfgField CfgField;

typedef struct CfgGroupEntry {  /* 0x24 bytes */
    char pad_00[0x4];
    CfgField *fields;           /* 0x04 */
    int index;                  /* 0x08 */
    int flag;                   /* 0x0C: -1 means release only */
    char pad_10[0x4];
    int count;                  /* 0x14 */
    char pad_18[0xC];
} CfgGroupEntry;

extern void CFG_ReleaseConfig__FiP8CfgField(int index, CfgField *fields);
extern void CFG_ReleaseConfigAll__FiP8CfgField(int index, CfgField *fields);
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void CFG_ReleaseGroup__FiP8CfgGroup(int n, CfgGroupEntry *e)
{
    if (n <= 0) {
        return;
    }
    do {
        if (e->fields != 0) {
            if (e->flag == -1) {
                CFG_ReleaseConfig__FiP8CfgField(e->index, e->fields);
            } else if (e->count > 0) {
                CFG_ReleaseConfigAll__FiP8CfgField(e->index, e->fields);
                _Free__6ApeMemPv10ApeMemPool(e->fields, 0);
            } else {
                CFG_ReleaseConfig__FiP8CfgField(e->index, e->fields);
                _Free__6ApeMemPv10ApeMemPool(e->fields, 0);
            }
        }
        e++;
        n--;
    } while (n != 0);
}
