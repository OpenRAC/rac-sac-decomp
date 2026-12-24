/* func_00158D40 -- 596 bytes.
 *
 * A function of the boot executable at 0x00158D40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up an entry of the system's table by its handle in the three lists, one
 * after the other while the answer is 67. For the entry found it copies the
 * name (at most nameSize characters), a value of the entry and the kind of the
 * list (0, 1 or 2) to the places that are given. It
 * first creates the table at 0x70C when that has not been
 * done yet: the table gets the system and the text at 0x710, and three built-in
 * entries with the numbers 300, 500 and 2600.
 * Returns 43 when there is no memory for the table, otherwise the last result.
 */

typedef struct Pool Pool;
typedef struct Table Table;
typedef struct Entry Entry;

typedef struct {
    int field_00;
    Pool *pool;             /* 0x04 */
} Global;

typedef struct {
    const char *name;       /* 0x00 */
    int field_04;           /* 0x04 */
} Description;

typedef struct {
    char name[0x20];        /* 0x00 */
    int field_20;           /* 0x20 */
} NamedDescription;

typedef struct {
    char pad_000[0x14];
    int tableReady;         /* 0x014 */
    char pad_018[0x6F4];
    Table *table;           /* 0x70C */
    char field_710[0x100];  /* 0x710 */
    int field_810;          /* 0x810 */
} System;

extern Global *D_001B7E50;
extern const char D_002015C0[];

extern void *func_00138058(Pool *pool, int size, const char *file, int line, unsigned int type, int clear);
extern char *func_00153328(char *to, const char *from, int count);
extern const Entry *func_00164028(void);
extern const Entry *func_00167038(void);
extern const Entry *func_00167338(void);
extern int func_0016C500(Table *table);
extern int func_0016C858(Table *table, const Entry *entry, int *handle, unsigned int priority);
extern Table *func_0016D478(void *memory);
extern int func_0016D530(Table *table, System *system);
extern int func_0016D550(Table *table, const char *text);
extern int func_0016D8E8(Table *table, unsigned int handle, Description **found);
extern int func_0016D938(Table *table, unsigned int handle, NamedDescription **found);
extern int func_0016D988(Table *table, unsigned int handle, Description **found);

static __inline__ Table *NewTable(void)
{
    void *memory = func_00138058(D_001B7E50->pool, 0x2AC, D_002015C0, 3697, 0, 0);
    if (memory) memory = func_0016D478(memory);
    return memory;
}

static __inline__ int CreateTable(System *self)
{
    int result;

    self->table = NewTable();
    if (!self->table) return 43;
    result = func_0016D530(self->table, self);
    if (result) return result;
    func_0016D550(self->table, self->field_710);
    func_0016C500(self->table);
    func_0016C858(self->table, func_00164028(), &self->field_810, 300);
    func_0016C858(self->table, func_00167338(), 0, 500);
    func_0016C858(self->table, func_00167038(), 0, 2600);
    self->tableReady = 1;
    return 0;
}

int func_00158D40(System *self, unsigned int handle, int *kind, char *name, int nameSize, int *value)
{
    Description *first;
    Description *second;
    NamedDescription *third;
    int result;

    if (!self->tableReady) {
        result = CreateTable(self);
        if (result) return result;
    }
    result = func_0016D988(self->table, handle, &first);
    if (!result) {
        if (name) func_00153328(name, first->name, nameSize);
        if (value) *value = first->field_04;
        if (kind) *kind = 0;
    } else if (result == 67) {
        result = func_0016D8E8(self->table, handle, &second);
        if (!result) {
            if (name) func_00153328(name, second->name, nameSize);
            if (value) *value = second->field_04;
            if (kind) *kind = 1;
        } else if (result == 67) {
            result = func_0016D938(self->table, handle, &third);
            if (!result) {
                if (name) func_00153328(name, third->name, nameSize);
                if (value) *value = third->field_20;
                if (kind) *kind = 2;
            }
        }
    }
    return result;
}
