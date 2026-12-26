/* func_00129570 -- 280 bytes.
 *
 * A function of the boot executable at 0x00129570; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Keeps the background reading of a Bink movie going. Returns 0 when the
 * reader has failed. Otherwise it checks the I/O link, starts the next read
 * when none is active and returns whether a read is active. The retail code
 * asks for the state of the link twice.
 *
 * The state and the counters of the reader are volatile because the
 * completion handler of the reads changes them at interrupt time.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB18B0.c.
 */

typedef struct BinkIo BinkIo;
typedef struct ReadRequest ReadRequest;

struct ReadRequest {
    volatile int state;
    volatile int result;
    int offset;
    unsigned int size;
    void *destination;
    BinkIo *reader;
    int file;
    void (*complete)(ReadRequest *request);
    ReadRequest *volatile previous;
    ReadRequest *volatile next;
};

struct BinkIo {
    unsigned char callbacks[0x20];
    volatile unsigned int failed;
    volatile unsigned int reading;
    volatile unsigned int bytes_read;
    volatile unsigned int working;
    volatile unsigned int total_time;
    volatile unsigned int foreground_time;
    volatile unsigned int idle_time;
    volatile unsigned int working_time;
    volatile unsigned int buffer_size;
    volatile unsigned int peak;
    volatile unsigned int capacity;
    volatile unsigned int available;
    volatile unsigned int suspended;
    volatile unsigned int file_position;
    unsigned int position;
    unsigned char *read_at;
    volatile unsigned int space;
    unsigned char *start;
    unsigned char *end;
    unsigned char *fill_at;
    unsigned int file_start;
    unsigned int file_size;
    unsigned int simulated_rate;
    int delay;
    unsigned int read_while_working;
    unsigned int read_started;
    ReadRequest request;
    unsigned char fieldsB0[0x94];
};

extern int sceDisplayGetVcount__Fv(void);
extern int func_00126A70(ReadRequest *request);
extern unsigned int func_00126F68(void);
extern void func_00128A70(ReadRequest *request);

static __inline__ void StartRead(BinkIo *io)
{
    int size;

    if (sceDisplayGetVcount__Fv()) {
        io->failed = 1;
        return;
    }
    if (io->reading)
        return;
    size = io->file_size - (io->file_position + io->file_start);
    if (io->space >= 4096 && size > 0) {
        io->read_while_working = io->working;
        io->read_started = func_00126F68();
        io->reading = 1;
        if (size > 4096)
            size = 4096;
        io->request.offset = io->file_position + io->file_start;
        io->request.size = size;
        io->request.destination = io->fill_at;
        io->request.reader = io;
        io->request.complete = func_00128A70;
        if (!func_00126A70(&io->request)) {
            io->failed = 1;
            io->reading = 0;
        }
    } else {
        io->capacity = io->available;
    }
}

int func_00129570(BinkIo *io)
{
    if (io->failed)
        return 0;
    if (sceDisplayGetVcount__Fv())
        io->failed = 1;
    else
        StartRead(io);
    return io->reading;
}
