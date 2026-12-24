/* CFG_WriteField__FPcR8CfgField -- 1308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends one config field to the output text: its name, its values and, for a
 * table, the values of every column. Marks the field as written.
 *
 * The retail code empties the value text before the first loop although every pass
 * empties it again, and its string list case formats every entry of the field over
 * the column's own text; both are kept.
 */

enum CfgType {
    CFG_INT,
    CFG_ENUM,
    CFG_FLOAT,
    CFG_BOOL,
    CFG_STRING,
    CFG_ANGLE,
    CFG_INT2,
    CFG_HEX,
    CFG_FLOAT2,
    CFG_STRING_LIST
};

typedef struct CfgColumn {
    const char *name;           /* 0x00 */
    void *data;                 /* 0x04 */
    int count;                  /* 0x08 */
    unsigned int type;          /* 0x0C */
    char pad_10[0xC];
} CfgColumn;                    /* 0x1C */

typedef struct CfgField {
    const char *name;           /* 0x00 */
    void *data;                 /* 0x04 */
    int count;                  /* 0x08 */
    unsigned int type;          /* 0x0C */
    unsigned char written;      /* 0x10 */
    CfgColumn *columns;         /* 0x14 */
    int columnCount;            /* 0x18 */
} CfgField;

extern const char D_FE_00124A48[];
extern const char D_FE_00124A50[];
extern const char D_FE_00124B08[];
extern const char D_FE_00124B18[];
extern const char D_FE_00124B20[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);
extern int sprintf(char *out, const char *format, ...);
extern char *strcat(char *out, const char *text);
extern char *strcpy(char *out, const char *text);

static __inline__ void *Allocate(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 0x10) : 0;
}

void CFG_WriteField__FPcR8CfgField(char *out, CfgField *field)
{
    char value[0x200];
    char *line;
    int i;
    int j;
    int lineCount;

    if (field->name != 0 && field->count > 0) {
        lineCount = field->count + field->columnCount * 2;
        line = Allocate(lineCount * 0x200 + 0x80);
        value[0] = 0;
        line[0] = 0;
        sprintf(line, "%s\t\t", field->name);
        j = 0;
        for (i = 0; i < field->count; i++) {
            value[0] = 0;
            switch (field->type) {
            case CFG_INT:
                sprintf(value, D_FE_00124B08, ((int *)field->data)[i]);
                break;
            case CFG_ENUM:
                sprintf(value, D_FE_00124A48, ((int *)field->data)[j]);
                break;
            case CFG_BOOL:
                if (((unsigned char *)field->data)[i]) {
                    strcpy(value, "true");
                } else {
                    strcpy(value, "false");
                }
                break;
            case CFG_STRING:
                sprintf(value, "\"%s\"", ((char **)field->data)[i]);
                break;
            case CFG_INT2:
                sprintf(value, D_FE_00124B08, ((int *)field->data)[i]);
                break;
            case CFG_HEX:
                sprintf(value, D_FE_00124A48, ((int *)field->data)[i]);
                break;
            case CFG_FLOAT:
            case CFG_ANGLE:
            case CFG_FLOAT2:
                sprintf(value, D_FE_00124A50, ((float *)field->data)[i]);
                break;
            case CFG_STRING_LIST:
                sprintf(value, "\"%s\"", (*(char ***)field->data)[i]);
                break;
            }
            strcat(line, value);
            strcat(line, D_FE_00124B18);
        }
        for (i = 0; i < field->columnCount; i++) {
            value[0] = 0;
            strcat(line, D_FE_00124B18);
            for (j = 0; j < field->columns[i].count; j++) {
                strcat(line, field->columns[i].name);
                strcat(line, D_FE_00124B20);
                switch (field->columns[i].type) {
                case CFG_INT:
                    sprintf(value, D_FE_00124B08, ((int *)field->columns[i].data)[j]);
                    break;
                case CFG_BOOL:
                    if (((unsigned char *)field->columns[i].data)[j]) {
                        strcpy(value, "true");
                    } else {
                        strcpy(value, "false");
                    }
                    break;
                case CFG_STRING:
                    sprintf(value, "\"%s\"", ((char **)field->columns[i].data)[j]);
                    break;
                case CFG_INT2:
                    sprintf(value, D_FE_00124B08, ((int *)field->columns[i].data)[j]);
                    break;
                case CFG_ENUM:
                case CFG_HEX:
                    sprintf(value, D_FE_00124A48, ((int *)field->columns[i].data)[j]);
                    break;
                case CFG_FLOAT:
                case CFG_ANGLE:
                case CFG_FLOAT2:
                    sprintf(value, D_FE_00124A50, ((float *)field->columns[i].data)[j]);
                    break;
                case CFG_STRING_LIST:
                    strcpy(value, (*(char ***)field->columns[i].data)[j]);
                    for (j = 0; j < field->count; j++) {
                        sprintf(value, "\"%s\"", (*(char ***)field->data)[j]);
                    }
                    break;
                }
                strcat(line, value);
                strcat(line, D_FE_00124B18);
            }
        }
        strcat(line, "\t#automated write\n");
        strcat(out, line);
        _Free__6ApeMemPv10ApeMemPool(line, 0);
        field->written = 1;
    }
}
