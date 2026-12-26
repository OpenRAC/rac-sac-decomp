/* func_FE_0417E8 -- 1544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the command line option at the given argument: finds its name among the options, reads the values
 * that follow it, up to the next argument that ends with a colon, and then calls itself for that next
 * option. An option is read once, and only when enough values follow it. As in the retail code, the type
 * of an option that has too many values is tested without using the result.
 *
 * The counter of the first loop is set to zero where it is declared and again in the loop. The compiler
 * removes the first one; the retail code shows it only in the choice of two registers.
 */

typedef enum OptionType {
    OPTION_INT,
    OPTION_UINT,
    OPTION_FLOAT,
    OPTION_BOOL,
    OPTION_STRING,
    OPTION_VECTOR,
    OPTION_INT_LIST,
    OPTION_UINT_LIST,
    OPTION_FLOAT_LIST,
    OPTION_STRING_LIST
} OptionType;

typedef struct Option {
    const char *name;           /* 0x00 */
    void *value;                /* 0x04 */
    int count;                  /* 0x08 */
    OptionType type;            /* 0x0C */
    unsigned char set;          /* 0x10 */
    float minimum;              /* 0x14 */
    float maximum;              /* 0x18 */
} Option;

/* 0x1C */

extern char D_FE_001C1488[][0x200];

extern void func_FE_041170(const char *text, char *out);
extern void func_FE_041210(const char *text, char *out);
extern int func_FE_041338(const char *text, int *value, int minimum, int maximum, int flags);
extern unsigned int func_FE_0413B0(const char *text, unsigned int *value, unsigned int minimum, unsigned int maximum, int flags);
extern int func_FE_041430(const char *text, float *value, int flags, float minimum, float maximum);
extern int func_FE_0414B0(const char *text, unsigned char *value, int flags);
extern int func_FE_0415B8(const char *text, char **value, int flags);
extern int func_FE_041640(const char *x, const char *y, const char *z, const char *w, float *value, int flags, float minimum, float maximum);
extern int strcasecmp(const char *a, const char *b);
extern unsigned int strlen(const char *text);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

static __inline__ void *Alloc(unsigned int size)
{
    if (size != 0) {
        return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    }
    return 0;
}

static __inline__ int IsType(const Option *option, OptionType type)
{
    return option->type == type;
}

void func_FE_0417E8(Option *options, int optionCount, int index, int count, int flags)
{
    char optionName[0x200];
    char text[0x200];
    char name[0x200];
    int read = 0;
    int required;
    int next;
    int values;
    int last;
    int i = 0;
    int found;

    last = count - 1;
    values = last - index;

    func_FE_041210(D_FE_001C1488[index], text);
    next = -1;
    func_FE_041170(text, name);
    for (i = 0; i < optionCount; i++) {
        func_FE_041170(options[i].name, optionName);
        if (strcasecmp(optionName, name) == 0) {
            break;
        }
    }
    index++;
    found = i;
    for (i = index; i < count; i++) {
        if (D_FE_001C1488[i][strlen(D_FE_001C1488[i]) - 1] == ':') {
            next = i;
            values = i - index;
            break;
        }
    }
    if (found < optionCount) {
        Option *option = &options[found];

        if (option->set == 0) {
            required = option->type == OPTION_VECTOR ? 4 : 1;

            if (values >= required) {
                switch (option->type) {
                case OPTION_INT:
                    read = func_FE_041338(D_FE_001C1488[index], (int *)option->value, (int)option->minimum, (int)option->maximum, flags);
                    break;
                case OPTION_UINT: {
                    unsigned int *value = (unsigned int *)option->value;

                    read = func_FE_0413B0(D_FE_001C1488[index], value, (unsigned int)option->minimum, (unsigned int)option->maximum, flags);
                    break;
                }
                case OPTION_FLOAT:
                    read = func_FE_041430(D_FE_001C1488[index], (float *)option->value, flags, option->minimum, option->maximum);
                    break;
                case OPTION_BOOL:
                    read = func_FE_0414B0(D_FE_001C1488[index], (unsigned char *)option->value, flags);
                    break;
                case OPTION_STRING:
                    read = func_FE_0415B8(D_FE_001C1488[index], (char **)option->value, flags);
                    break;
                case OPTION_VECTOR:
                    read = func_FE_041640(D_FE_001C1488[index], D_FE_001C1488[index + 1], D_FE_001C1488[index + 2], D_FE_001C1488[index + 3], (float *)option->value, flags, option->minimum, option->maximum);
                    break;
                case OPTION_INT_LIST: {
                    int k;
                    int *list = (int *)Alloc(values * sizeof(int));

                    *(int **)option->value = list;
                    option->count = values;
                    for (k = index; k < index + values; k++) {
                        if (D_FE_001C1488[k][strlen(D_FE_001C1488[k]) - 1] == ':') {
                            break;
                        }
                        read = func_FE_041338(D_FE_001C1488[k], &list[k - index], (int)option->minimum, (int)option->maximum, flags);
                    }
                    break;
                }
                case OPTION_UINT_LIST: {
                    int k;
                    unsigned int *list = (unsigned int *)Alloc(values * sizeof(unsigned int));

                    *(unsigned int **)option->value = list;
                    option->count = values;
                    for (k = index; k < index + values; k++) {
                        if (D_FE_001C1488[k][strlen(D_FE_001C1488[k]) - 1] == ':') {
                            break;
                        }
                        read = func_FE_0413B0(D_FE_001C1488[k], &list[k - index], (unsigned int)option->minimum, (unsigned int)option->maximum, flags);
                    }
                    break;
                }
                case OPTION_FLOAT_LIST: {
                    int k;
                    float *list = (float *)Alloc(values * sizeof(float));

                    *(float **)option->value = list;
                    option->count = values;
                    for (k = index; k < index + values; k++) {
                        if (D_FE_001C1488[k][strlen(D_FE_001C1488[k]) - 1] == ':') {
                            break;
                        }
                        read = func_FE_041430(D_FE_001C1488[k], &list[k - index], flags, option->minimum, option->maximum);
                    }
                    break;
                }
                case OPTION_STRING_LIST: {
                    int k;
                    char **list = (char **)Alloc(values * sizeof(char *));

                    *(char ***)option->value = list;
                    option->count = values;
                    for (k = index; k < index + values; k++) {
                        if (D_FE_001C1488[k][strlen(D_FE_001C1488[k]) - 1] == ':') {
                            break;
                        }
                        read = func_FE_0415B8(D_FE_001C1488[k], &list[k - index], flags);
                    }
                    break;
                }
                default:
                    read = 0;
                    break;
                }
                if (read) {
                    if (values > required) {
                        if (IsType(option, OPTION_INT_LIST) || IsType(option, OPTION_UINT_LIST)) {
                            read = 0;
                        }
                    }
                    option->set = 1;
                }
            }
        }
    }
    if (next != -1) {
        func_FE_0417E8(options, optionCount, next, count, flags);
    }
}
