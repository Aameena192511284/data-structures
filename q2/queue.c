/* Task 4: one compile flag selects the implementation */
#ifdef USE_LIST
#include "queue_list.c"
#else
#include "queue_array.c"
#endif
