/* ----------------------------------------------------------------------
** Audio Weaver Target Heap Used Header File
** Created on 04-Aug-2026 17:27:59
** ------------------------------------------------------------------- */

#if defined(SINGLE_HEAP)
#define MASTER_HEAP_SIZE (51)
#define FASTB_HEAP_SIZE (0)
#define SLOW_HEAP_SIZE (0)
#define SHARED_HEAP_SIZE (84)
#else
#define MASTER_HEAP_SIZE (17)
#define FASTB_HEAP_SIZE (17)
#define SLOW_HEAP_SIZE (17)
#define SHARED_HEAP_SIZE (84)
#endif

