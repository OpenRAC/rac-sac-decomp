/* func_00167038 -- 160 bytes.
 *
 * A function of the boot executable at 0x00167038; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills in the description D_001B7F68 of a sound file format: clears it, then
 * stores its name, the version 0x10100, the four callbacks, the format type 19
 * and the size of the object. Returns the description.
 */

typedef struct Node {
    struct Node *next;      /* 0x0 */
    struct Node *previous;  /* 0x4 */
    void *data;             /* 0x8 */
} Node;

typedef struct PriorityNode {
    Node node;              /* 0x0 */
    unsigned int priority;  /* 0xC */
} PriorityNode;

typedef struct Description {
    const char *name;       /* 0x00 */
    unsigned int version;   /* 0x04 */
    int unk_08;
    int unk_0C;             /* 0x0C */
    int (*open)();          /* 0x10 */
    int (*close)();         /* 0x14 */
    int (*read)();          /* 0x18 */
    int unk_1C;
    int (*setPosition)();   /* 0x20 */
    int unk_24[3];
    PriorityNode node;      /* 0x30 */
    int type;               /* 0x40 */
    int size;               /* 0x44 */
    int unk_48[10];
} Description;              /* 0x70 */

extern Description D_001B7F68;
extern const char D_00201D40[];
extern void *func_001848AC(void *to, int value, unsigned int size);
extern int func_001670F8();
extern int func_00167120();
extern int func_00167128();
extern int func_00167138();

Description *func_00167038(void)
{
    func_001848AC(&D_001B7F68, 0, sizeof(Description));
    D_001B7F68.name = D_00201D40;
    D_001B7F68.version = 0x10100;
    D_001B7F68.unk_0C = 2;
    D_001B7F68.open = func_001670F8;
    D_001B7F68.close = func_00167120;
    D_001B7F68.read = func_00167128;
    D_001B7F68.setPosition = func_00167138;
    D_001B7F68.type = 19;
    D_001B7F68.size = 556;
    return &D_001B7F68;
}
