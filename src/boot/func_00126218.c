/* func_00126218 -- 296 bytes.
 *
 * A function of the boot executable at 0x00126218; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes a file that the I/O processor holds. It cancels the queued reads of
 * the file, frees its entries in the open-file table, waits until the link
 * is ready, sends the close command and waits for the reply. A negative
 * handle only does the cancelling. It returns the number of canceled reads.
 * The ready word, the close answer and the handler flag are volatile because
 * the reply handler sets them at interrupt time.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/RAD_IOPCloseFile.c.
 */
struct FilePacket {
    unsigned int header[3];
    int command;
    union {
        int file;
        char name[64];
    } argument;
};

extern volatile int D_001B7908;
extern unsigned int D_001B7910[];
extern unsigned int D_00288D04;
extern int D_00288BA0;
extern volatile int D_00288BAC;
extern volatile int D_00288BB0;

extern int func_00126098(int file);
extern int func_00193FF8(int, void *, int, int, int, int);
extern int func_00194038(int, void *, int, int, int, int);

int func_00126218(int file)
{
    struct FilePacket packet;
    int (*send)(int, void *, int, int, int, int);
    unsigned int i;
    int canceled = func_00126098(file);

    for (i = 0; i < D_00288D04; i++) {
        if (D_001B7910[i] == (unsigned int)file)
            D_001B7910[i] = 0xFFFFFFFFU;
    }
    if (file >= 0) {
        for (;;) {
            if (D_00288BAC)
                break;
        }
        packet.command = 2;
        packet.argument.file = file;
        D_00288BB0 = 0;
        do {
            if (D_001B7908)
                send = func_00194038;
            else
                send = func_00193FF8;
        } while (send(D_00288BA0, &packet, 0x14, 0, 0, 0) == 0);
        while (D_00288BB0 == 0)
            ;
    }
    return canceled;
}
