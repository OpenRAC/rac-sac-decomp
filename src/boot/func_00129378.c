/* func_00129378 -- 256 bytes.
 *
 * A function of the boot executable at 0x00129378; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Clears the file reader of a Bink movie and opens its file through the I/O
 * processor, waiting until the request has finished. With flag 0x800000 the
 * second argument is an already open file and is stored as it is. It then
 * installs the reader callbacks and returns 1, or returns 0 when the request
 * could not be queued or failed.
 *
 * The state and the result of the request are volatile because the reply
 * handler of the link changes them at interrupt time.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/BinkFileOpen.c.
 */

struct iop_open_request {
    volatile int state;
    volatile int result;
    volatile int field_08;
    const char *name;
    int unknown10;
    void (*complete)(struct iop_open_request *request);
    struct iop_open_request *volatile prev;
    struct iop_open_request *volatile next;
};

typedef struct BinkIo BinkIo;

struct BinkIo {
    int (*read_header)(BinkIo *io, int offset, void *destination, unsigned int size);
    int (*read_frame)(BinkIo *io, unsigned int frame, int offset, void *destination, unsigned int size);
    unsigned int (*buffer_size)(BinkIo *io, unsigned int size);
    void (*set_info)(BinkIo *io, void *buffer, unsigned int size, unsigned int file_size, unsigned int simulate);
    int (*idle)(BinkIo *io);
    void (*close)(BinkIo *io);
    int (*background)(BinkIo *io, unsigned int control);
    unsigned char state[0x80];
    BinkIo *request_owner;
    int file;
    unsigned char unknowna4[0xa0];
};

extern void func_001278F8(void *target, int value, unsigned int bytes);
extern int func_001269E0(struct iop_open_request *request);
extern int func_00129478(BinkIo *io, int offset, void *destination, unsigned int size);
extern int func_00128DA8(BinkIo *io, unsigned int frame, int offset, void *destination, unsigned int size);
extern unsigned int func_00129688(BinkIo *io, unsigned int size);
extern void func_00129698(BinkIo *io, void *buffer, unsigned int size, unsigned int file_size, unsigned int simulate);
extern int func_00129570(BinkIo *io);
extern void func_00129730(BinkIo *io);
extern int func_00128C28(BinkIo *io, unsigned int control);

int func_00129378(BinkIo *io, const char *name, unsigned int flags)
{
    struct iop_open_request request;

    func_001278F8(io, 0, sizeof(*io));
    if (flags & 0x800000) {
        io->file = (int)name;
    } else {
        request.name = name;
        request.complete = 0;
        if (func_001269E0(&request) == 0)
            return 0;
        while (request.state < 3)
            ;
        if (request.state != 5)
            return 0;
        io->file = request.result;
    }
    io->read_header = func_00129478;
    io->read_frame = func_00128DA8;
    io->buffer_size = func_00129688;
    io->set_info = func_00129698;
    io->idle = func_00129570;
    io->close = func_00129730;
    io->request_owner = io;
    io->background = func_00128C28;
    return 1;
}
