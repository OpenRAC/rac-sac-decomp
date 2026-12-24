/* func_00167338 -- 160 bytes.
 *
 * A function of the boot executable at 0x00167338; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills in the description D_001B7FD8 of a sound file format: clears it, then
 * stores its name, the version 0x10100, the four callbacks, the format type 23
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

extern Description D_001B7FD8;
extern const char D_00201DF0[];
extern void *func_001848AC(void *to, int value, unsigned int size);
extern int func_00167480();
extern int func_001674A8();
extern int func_001674B0();
extern int func_001674E0();

Description *func_00167338(void)
{
    func_001848AC(&D_001B7FD8, 0, sizeof(Description));
    D_001B7FD8.name = D_00201DF0;
    D_001B7FD8.version = 0x10100;
    D_001B7FD8.unk_0C = 10;
    D_001B7FD8.open = func_00167480;
    D_001B7FD8.close = func_001674A8;
    D_001B7FD8.read = func_001674B0;
    D_001B7FD8.setPosition = func_001674E0;
    D_001B7FD8.type = 23;
    D_001B7FD8.size = 556;
    return &D_001B7FD8;
}
