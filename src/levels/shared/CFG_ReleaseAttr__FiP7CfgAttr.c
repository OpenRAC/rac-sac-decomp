/* CFG_ReleaseAttr__FiP7CfgAttr -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the memory that the values of the given attributes own: text values, lists
 * of numbers, and lists of texts with each of their texts. The branches for the
 * texts and the three number lists have the same body; the retail code itself tests
 * the four types one by one and leads them all to that body.
 */

typedef enum CfgType {
    CFG_STRING = 4,
    CFG_INT_LIST = 6,
    CFG_UINT_LIST = 7,
    CFG_FLOAT_LIST = 8,
    CFG_STRING_LIST = 9
} CfgType;

typedef struct CfgAttr {
    const char *name;           /* 0x00 */
    void *data;                 /* 0x04 */
    int count;                  /* 0x08 */
    CfgType type;                 /* 0x0C */
    char pad_10[0x0C];
} CfgAttr;

/* 0x1C */

extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);

void CFG_ReleaseAttr__FiP7CfgAttr(int count, CfgAttr *attrs)
{
    int i;

    for (i = 0; i < count; i++) {
        CfgAttr *attr = &attrs[i];

        if (attr->count > 0) {
            if (attr->type == CFG_STRING) {
                char **string = (char **)attr->data;

                if (*string != 0) {
                    _Free__6ApeMemPv10ApeMemPool(*string, 0);
                    *string = 0;
                }
            } else if (attr->type == CFG_INT_LIST) {
                int **ints = (int **)attr->data;

                if (*ints != 0) {
                    _Free__6ApeMemPv10ApeMemPool(*ints, 0);
                    *ints = 0;
                }
            } else if (attr->type == CFG_UINT_LIST) {
                unsigned int **uints = (unsigned int **)attr->data;

                if (*uints != 0) {
                    _Free__6ApeMemPv10ApeMemPool(*uints, 0);
                    *uints = 0;
                }
            } else if (attr->type == CFG_FLOAT_LIST) {
                float **floats = (float **)attr->data;

                if (*floats != 0) {
                    _Free__6ApeMemPv10ApeMemPool(*floats, 0);
                    *floats = 0;
                }
            } else if (attr->type == CFG_STRING_LIST) {
                char ***list = (char ***)attr->data;

                if (*list != 0) {
                    int j;

                    for (j = 0; j < attrs[i].count; j++) {
                        if ((*list)[j] != 0) {
                            _Free__6ApeMemPv10ApeMemPool((*list)[j], 0);
                            (*list)[j] = 0;
                        }
                    }
                    _Free__6ApeMemPv10ApeMemPool(*list, 0);
                    *list = 0;
                }
            }
        }
    }
}
