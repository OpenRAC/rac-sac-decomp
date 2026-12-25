/* func_00129730 -- 60 bytes.
 *
 * A function of the boot executable at 0x00129730; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes the file of a Bink file reader. Removes the completion callback,
 * cancels the reads that are still queued for the file and closes it.
 *
 * The state and the counters of the reader are volatile because the
 * completion handler of the reads changes them at interrupt time.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB1A70.c.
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

extern int func_00126098(int file);
extern int func_00126218(int file);

void func_00129730(BinkIo *io)
{
    io->request.complete = 0;
    func_00126098(io->request.file);
    io->reading = 0;
    func_00126218(io->request.file);
}
