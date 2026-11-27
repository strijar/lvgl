#ifndef LACON_TEST_ALLOCATION_H
#define LACON_TEST_ALLOCATION_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
struct allocation_stats { size_t live, peak, allocations, reallocations, frees; };
struct allocation_stats allocation_stats(void);
void allocation_fail_after(int calls);
#ifdef __cplusplus
}
#endif
#endif
