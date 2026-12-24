/* CFG_ReleaseConfigAll__FiP8CfgField -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees everything the fields of a configuration own: names, attributes and
 * the strings and value lists they point to. The branches for the string and
 * the three number lists have the same body; the retail code itself tests the
 * four types one by one and leads them all to that body.
 */

enum CfgType {
    CFG_STRING = 4,
    CFG_INT_LIST = 6,
    CFG_UINT_LIST = 7,
    CFG_FLOAT_LIST = 8,
    CFG_STRING_LIST = 9
};

typedef struct CfgAttr CfgAttr;

typedef struct CfgField {
    const char *name;       /* 0x00 */
    void *data;             /* 0x04 */
    int count;              /* 0x08 */
    int type;               /* 0x0C */
    unsigned char written;  /* 0x10 */
    char pad_11[3];
    CfgAttr *attrs;         /* 0x14 */
    int attrCount;          /* 0x18 */
    char pad_1C[8];
} CfgField;                 /* 0x24 */

extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);
extern void CFG_ReleaseAttr__FiP7CfgAttr(int count, CfgAttr *attrs);

void CFG_ReleaseConfigAll__FiP8CfgField(int count, CfgField *fields)
{
    int i;

    for (i = 0; i < count; i++) {
        CfgField *field = &fields[i];

        if (field->name != 0) {
            _Free__6ApeMemPv10ApeMemPool((void *)field->name, 0);
        }
        if (field->attrs != 0) {
            CFG_ReleaseAttr__FiP7CfgAttr(field->attrCount, field->attrs);
            _Free__6ApeMemPv10ApeMemPool(field->attrs, 0);
            field->attrs = 0;
        }
        if (field->count > 0) {
            if (field->type == CFG_STRING) {
                char **string = (char **)field->data;

                if (*string != 0) {
                    _Free__6ApeMemPv10ApeMemPool(*string, 0);
                    *string = 0;
                }
            } else if (field->type == CFG_INT_LIST) {
                int **ints = (int **)field->data;

                if (*ints != 0) {
                    _Free__6ApeMemPv10ApeMemPool(*ints, 0);
                    *ints = 0;
                }
            } else if (field->type == CFG_UINT_LIST) {
                unsigned int **uints = (unsigned int **)field->data;

                if (*uints != 0) {
                    _Free__6ApeMemPv10ApeMemPool(*uints, 0);
                    *uints = 0;
                }
            } else if (field->type == CFG_FLOAT_LIST) {
                float **floats = (float **)field->data;

                if (*floats != 0) {
                    _Free__6ApeMemPv10ApeMemPool(*floats, 0);
                    *floats = 0;
                }
            } else if (field->type == CFG_STRING_LIST) {
                char **list = *(char ***)field->data;

                if (list[0] != 0) {
                    int j;

                    for (j = 0; j < fields[i].count; j++) {
                        if (list[j] != 0) {
                            _Free__6ApeMemPv10ApeMemPool(list[j], 0);
                            list[j] = 0;
                        }
                    }
                    _Free__6ApeMemPv10ApeMemPool(list[0], 0);
                    list[0] = 0;
                }
            }
        }
    }
}
