/* func_00129280 -- 244 bytes.
 *
 * A function of the boot executable at 0x00129280; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the next background read of a Bink movie. When the I/O link reports
 * an error it marks the reader as failed. When no read is active, at least
 * 4096 bytes of the ring are free and the file has data left, it queues a read
 * of up to 4096 bytes with its completion handler. Otherwise it sets the
 * capacity to the bytes that are available.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB15C0.c.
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

void func_00129280(BinkIo *io)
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
