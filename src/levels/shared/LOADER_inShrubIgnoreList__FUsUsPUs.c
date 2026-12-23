/* LOADER_inShrubIgnoreList__FUsUsPUs -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for a pair of values in the list of shrubs to ignore, starting at *index.
 * When it is there, *index receives its position and the result is true.
 */

typedef struct {
    unsigned short unk_00;
    unsigned short unk_02;
} IgnoreShrubEntry;

typedef struct ApeArrayBase {
    IgnoreShrubEntry *data;         /* 0x00 */
    unsigned short count;           /* 0x04 */
} ApeArrayBase;

extern ApeArrayBase *s_pIgnoreShrubData;

static __inline__ unsigned int IgnoreList_Count(const ApeArrayBase *self)
{
    return self->count;
}

static __inline__ IgnoreShrubEntry *IgnoreList_At(ApeArrayBase *self, unsigned int i)
{
    return &self->data[i];
}

int LOADER_inShrubIgnoreList__FUsUsPUs(unsigned short a, unsigned short b, unsigned short *index)
{
    int found = 0;
    short start;
    unsigned int i;

    if (s_pIgnoreShrubData == 0) {
        return 0;
    }

    if (*index >= s_pIgnoreShrubData->count) {
        start = 0;
    } else {
        start = *index;
    }
    for (i = start; i < IgnoreList_Count(s_pIgnoreShrubData); i++) {
        if (IgnoreList_At(s_pIgnoreShrubData, i)->unk_00 == a && IgnoreList_At(s_pIgnoreShrubData, i)->unk_02 == b) {
            *index = i;
            found = 1;
            break;
        }
    }
    return found;
}
