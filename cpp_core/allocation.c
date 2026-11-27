/* Test executable instrumentation only, never linked into the library. */
#include "allocation.h"
#include <malloc.h>
static struct allocation_stats stats;
static int fail_after=-1;
void *__real_lv_malloc_core(size_t n);
void *__real_lv_realloc_core(void *p,size_t n);
void __real_lv_free_core(void *p);
struct allocation_stats allocation_stats(void) { return stats; }
void allocation_fail_after(int calls) { fail_after=calls; }
static int fail(void) { if(fail_after<0) return 0;if(fail_after--==0) { fail_after=-1;return 1; } return 0; }
static void add(void *p) { if(p) { stats.live+=malloc_usable_size(p);if(stats.live>stats.peak)stats.peak=stats.live; } }
void *__wrap_lv_malloc_core(size_t n) { if(fail()) return NULL;++stats.allocations;void *p=__real_lv_malloc_core(n);add(p);return p; }
void *__wrap_lv_realloc_core(void *p,size_t n) {
    if(fail()) return NULL;
    ++stats.reallocations;size_t old=p?malloc_usable_size(p):0;
    void *q=__real_lv_realloc_core(p,n);if(q || !n) { stats.live-=old;add(q); }return q;
}
void __wrap_lv_free_core(void *p) { if(p) {++stats.frees;stats.live-=malloc_usable_size(p);}__real_lv_free_core(p); }
