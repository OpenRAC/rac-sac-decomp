/* func_00183228 -- 764 bytes.
 *
 * Looks up a file of the disc by its name, on one layer of the disc: takes the
 * command semaphore, connects to the search server of the I/O processor when that
 * has not been done yet, sends the name and waits for the answer. Copies the entry
 * of the file to the caller and returns the answer of the server, or 0 when the
 * library is busy or the call failed. The retail code also waits between two
 * attempts to connect with a loop that only counts down.
 */

#define SEARCH_SERVER 0x80000597
#define RETRY_DELAY 0x100000
#define NAME_SIZE 256
#define UNCACHED(address) ((void *)((unsigned int)(address) | 0x20000000))

typedef struct DiscFile {
    int sector;                 /* 0x00 */
    int size;                   /* 0x04 */
    char name[16];              /* 0x08 */
    unsigned char date[8];      /* 0x18 */
    unsigned int flags;         /* 0x20 */
} DiscFile;                     /* 0x24 */

typedef struct SearchRequest {
    DiscFile file;              /* 0x000 */
    char name[NAME_SIZE];       /* 0x024 */
    void *result;               /* 0x124 */
    int layer;                  /* 0x128 */
} SearchRequest;                /* 0x12C */

typedef struct RpcClient {
    char pad_00[0x24];
    int server;                 /* 0x24 */
} RpcClient;

extern int D_001CDA50;          /* debug level */
extern int D_001CDA5C;          /* current command */
extern volatile int D_001CDA68; /* command semaphore */
extern int D_001CDA8C;          /* negative while the server is not connected */
extern SearchRequest D_0028EC80;
extern int D_0028EDC0;          /* answer of the server */
extern RpcClient D_0028EE00;
extern const char D_002045A0[]; /* "Libcdvd bind err CdSearchFile\n" */
extern const char D_002045C0[]; /* "ee call cmd search %s\n" */
extern const char D_002045D8[]; /* "search name %s\n" */
extern const char D_002045E8[]; /* "search size %d\n" */
extern const char D_002045F8[]; /* "search loc lbn %d\n" */

extern void *memcpy(void *to, const void *from, unsigned int size);
extern void func_00182F50(void);
extern int func_00183738(int mode);
extern int func_00190D80(int semaphore);
extern int func_00190DB0(int semaphore);
extern void func_00193810(const char *format, ...);
extern void func_001941C0(void *address, int size);
extern void func_00194270(int mode);
extern int func_00194A18(RpcClient *client, unsigned int server, int mode);
extern int func_00194BF8(RpcClient *client, int function, int mode, void *send, int sendSize, void *receive,
    int receiveSize, void *callback, void *argument);

int func_00183228(DiscFile *file, const char *name, int layer)
{
    int delay;
    int i;
    int result;

    func_00182F50();
    if (D_001CDA68 != func_00190DB0(D_001CDA68)) return 0;
    D_001CDA5C = 1;
    if (func_00183738(1) != 0) {
        func_00190D80(D_001CDA68);
        return 0;
    }
    func_00194270(0);
    if (D_001CDA8C < 0) {
        for (;;) {
            if (func_00194A18(&D_0028EE00, SEARCH_SERVER, 0) < 0) {
                if (D_001CDA50 > 0) func_00193810(D_002045A0);
                for (delay = RETRY_DELAY; delay != -1; delay--) {
                }
                continue;
            }
            if (D_0028EE00.server != 0) {
                D_001CDA8C = 0;
                break;
            }
            for (delay = RETRY_DELAY; delay != -1; delay--) {
            }
        }
    }
    for (i = 0; i < NAME_SIZE; i++) {
        if ((D_0028EC80.name[i] = name[i]) == 0) break;
    }
    if (i == NAME_SIZE) D_0028EC80.name[NAME_SIZE - 1] = 0;
    if (D_001CDA50 > 0) func_00193810(D_002045C0, D_0028EC80.name);
    D_0028EC80.layer = layer;
    D_0028EC80.result = &D_0028EC80;
    func_001941C0(&D_0028EC80, sizeof(D_0028EC80));
    if (func_00194BF8(&D_0028EE00, 0, 0, &D_0028EC80, sizeof(D_0028EC80), &D_0028EDC0, sizeof(D_0028EDC0), 0, 0) < 0) {
        func_00190D80(D_001CDA68);
        return 0;
    }
    memcpy(file, UNCACHED(&D_0028EC80.file), sizeof(DiscFile));
    if (D_001CDA50 > 0) func_00193810(D_002045D8, file->name);
    if (D_001CDA50 > 0) func_00193810(D_002045E8, file->size);
    if (D_001CDA50 > 0) func_00193810(D_002045F8, file->sector);
    result = *(int *)UNCACHED(&D_0028EDC0);
    func_00190D80(D_001CDA68);
    return result;
}
