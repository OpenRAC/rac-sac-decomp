/* GetDrawParams__14AglPrimCmndBufRUiR11AgxPrimTypeT1 -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the next command record and returns its vertex count, primitive
 * type and start index through the reference arguments.
 */

typedef struct AglPrimCmndBuf AglPrimCmndBuf;

typedef struct AglPrimCmnd {
    char pad_00[2];
    unsigned short primType;    /* 0x02 */
    unsigned short count;       /* 0x04 */
    unsigned short start;       /* 0x06 */
} AglPrimCmnd;

extern AglPrimCmnd *GetCommand__14AglPrimCmndBuf(AglPrimCmndBuf *self);

void GetDrawParams__14AglPrimCmndBufRUiR11AgxPrimTypeT1(AglPrimCmndBuf *self,
    unsigned int *count, int *primType, unsigned int *start)
{
    AglPrimCmnd *cmd = GetCommand__14AglPrimCmndBuf(self);

    *count = cmd->count;
    *primType = cmd->primType;
    *start = cmd->start;
}
