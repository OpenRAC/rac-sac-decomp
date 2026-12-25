/* func_0011DBB8 -- 68 bytes.
 *
 * A function of the boot executable at 0x0011DBB8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes a sound track that was opened on its own: closes its audio decoder
 * when there is one and frees the record. Does nothing for a null track. The
 * decoder field is cleared although the record is freed right after, as in the
 * retail code.
 */

typedef struct BinkAudio BinkAudio;

typedef struct {
    unsigned char fields00[0x14];
    BinkAudio *decoder;
} BinkTrack;

extern void func_0012B980(int decoder);
extern void func_00121F68(void *block);

void func_0011DBB8(BinkTrack *track)
{
    if (track) {
        if (track->decoder) {
            func_0012B980((int)track->decoder);
            track->decoder = 0;
        }
        func_00121F68(track);
    }
}
