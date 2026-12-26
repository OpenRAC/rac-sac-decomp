/* _sceCdSC -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a caller access to the private data of the disc library: the semaphores, the buffers and the
 * client data of the two kinds of commands. An unknown request gives 0.
 * The semaphore numbers are volatile: the library sets them when it starts or ends, and also when a
 * command finds one of them missing (func_FE_0D35B8). A command can come from another thread than the
 * caller's.
 */

extern volatile int _sceCd_ncmd_semid;
extern volatile int _sceCd_scmd_semid;
extern char _sceCd_ncmdrdata[];
extern char _sceCd_ncmdsdata[];
extern char _sceCd_cd_ncmd[];
extern char _sceCd_scmdrdata[];
extern char _sceCd_scmdsdata[];
extern char _sceCd_cd_scmd[];

int _sceCdSC(int request, int *out)
{
    *out = request == 0x8001 ? _sceCd_ncmd_semid
        : request == 0x8003 ? (int)_sceCd_ncmdrdata
        : request == 0x8002 ? (int)_sceCd_ncmdsdata
        : request == 0x8004 ? (int)_sceCd_cd_ncmd
        : request == 0x8011 ? _sceCd_scmd_semid
        : request == 0x8013 ? (int)_sceCd_scmdrdata
        : request == 0x8012 ? (int)_sceCd_scmdsdata
        : request == 0x8014 ? (int)_sceCd_cd_scmd
        : 0;
    return 1;
}
