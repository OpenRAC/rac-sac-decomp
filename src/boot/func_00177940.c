/* func_00177940 -- 56 bytes.
 *
 * A function of the boot executable at 0x00177940; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies the stored settings of the DMA controller, as func_00177768 keeps them,
 * to the given record and returns it.
 */

typedef struct {
    unsigned char sts;
    unsigned char std;
    unsigned char mfd;
    unsigned char rcyc;
    unsigned short express;
    unsigned short notify;
    unsigned short sqwc;
    unsigned short tqwc;
    void *rbadr;
    unsigned int rbmsk;
} sceDmaEnv;

extern sceDmaEnv D_0028AC78;

sceDmaEnv *func_00177940(sceDmaEnv *env)
{
    *env = D_0028AC78;
    return env;
}
