/* func_00182F50 -- 228 bytes.
 *
 * Creates the four semaphores of the disc library when one of the first three
 * is missing: three that are free at the start, for the commands, and one that
 * is taken, for the callback. Then clears the callback state.
 */

typedef struct SemaphoreParameters {
    int count;
    int maximum;
    int initial;
    int waiting;
    unsigned int attributes;
    const char *name;
} SemaphoreParameters;

extern volatile int D_001CDA60;                  /* callback semaphore */
extern int D_001CDA68;                  /* N command semaphore */
extern int D_001CDA6C;                  /* S command semaphore */
extern volatile int D_001CDA70;                  /* read command semaphore */
extern volatile int D_001CDA74;
extern const char D_00204558[];         /* "SceCdNcmdSema" */
extern const char D_00204568[];         /* "SceCdScmdSema" */
extern const char D_00204578[];         /* "SceCdRcmdSema" */
extern const char D_00204588[];         /* "SceCdCallbackSema" */
extern int func_00190D60(SemaphoreParameters *parameters);

void func_00182F50(void)
{
    SemaphoreParameters parameters;

    if (D_001CDA68 == -1 || D_001CDA6C == -1 || D_001CDA70 == -1) {
         parameters.initial = 1;parameters.maximum = 1; parameters.name = D_00204558;
        D_001CDA68 = func_00190D60(&parameters);
        parameters.name = D_00204568;
        D_001CDA6C = func_00190D60(&parameters);
        parameters.name = D_00204578;
        D_001CDA70 = func_00190D60(&parameters);
        parameters.name = D_00204588; parameters.initial = 0;
        D_001CDA60 = func_00190D60(&parameters);
        D_001CDA74 = 0;
    }
}
