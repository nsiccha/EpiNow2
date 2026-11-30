/* Allocation observer only. The accepted model binary is loaded unchanged.
   glibc-specific forwarding; no allocation, lookup, or logging inside hooks.
   Single-threaded scoped measurement, filtered by allocator return address. */
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
extern void *__libc_malloc(size_t);
extern void *__libc_calloc(size_t,size_t);
extern void *__libc_realloc(void*,size_t);
extern void __libc_free(void*);
enum { CAP=65536, SITES=4096 };
typedef struct { uintptr_t address; size_t bytes; } live_slot;
typedef struct { uint64_t caller,kind,calls,requested,minimum,maximum; } site;
typedef struct {
 uint64_t malloc_calls,calloc_calls,realloc_calls,free_calls,free_null_calls;
 uint64_t requested,live,peak,live_count,peak_count,unmatched_free,failed,overflow;
 uint64_t malloc_bytes,calloc_bytes,realloc_bytes,sites;
} summary;
static live_slot live[CAP];
static site rows[SITES];
static summary total;
static uintptr_t low,high,base;
static int enabled;
static int selected(void *caller) { uintptr_t a=(uintptr_t)caller;return enabled&&a>=low&&a<high; }
static size_t index_for(uintptr_t x) { return ((x>>4)*11400714819323198485ull)&(CAP-1); }
static live_slot *find(uintptr_t address,int create) {
 size_t i=index_for(address),first_tomb=CAP;
 for(size_t n=0;n<CAP;++n,i=(i+1)&(CAP-1)) {
  if(live[i].address==address)return &live[i];
  if(live[i].address==1&&first_tomb==CAP)first_tomb=i;
  if(live[i].address==0) return create?&live[first_tomb==CAP?i:first_tomb]:NULL;
 }
 if(create&&first_tomb!=CAP)return &live[first_tomb];
 total.overflow++;return NULL;
}
static void add(void *p,size_t n) {
 if(!p) { total.failed++;return; }
 live_slot *x=find((uintptr_t)p,1);if(!x)return;
 x->address=(uintptr_t)p;x->bytes=n;total.live+=n;total.live_count++;
 if(total.live>total.peak)total.peak=total.live;
 if(total.live_count>total.peak_count)total.peak_count=total.live_count;
}
static void remove_pointer(void *p) {
 if(!p)return;
 live_slot *x=find((uintptr_t)p,0);
 if(!x) {total.unmatched_free++;return;}
 total.live-=x->bytes;total.live_count--;x->address=1;x->bytes=0;
}
static void event(void *caller,unsigned kind,size_t bytes) {
 uintptr_t offset=(uintptr_t)caller-base;size_t i;
 for(i=0;i<total.sites;++i)if(rows[i].caller==offset&&rows[i].kind==kind)break;
 if(i==SITES) {total.overflow++;return;}
 if(i==total.sites){rows[i]=(site){offset,kind,0,0,UINT64_MAX,0};total.sites++;}
 rows[i].calls++;rows[i].requested+=bytes;
 if(bytes<rows[i].minimum)rows[i].minimum=bytes;
 if(bytes>rows[i].maximum)rows[i].maximum=bytes;
}
void *malloc(size_t n) {
 void *caller=__builtin_return_address(0);void *p=__libc_malloc(n);
 if(selected(caller)){total.malloc_calls++;total.requested+=n;total.malloc_bytes+=n;event(caller,0,n);add(p,n);}return p;
}
void *calloc(size_t n,size_t size) {
 void *caller=__builtin_return_address(0);void *p=__libc_calloc(n,size);
 if(selected(caller)){size_t b=n*size;total.calloc_calls++;total.requested+=b;total.calloc_bytes+=b;event(caller,1,b);add(p,b);}return p;
}
void *realloc(void *old,size_t n) {
 void *caller=__builtin_return_address(0);uintptr_t old_address=(uintptr_t)old;
 void *p=__libc_realloc(old,n);
 if(selected(caller)){
  total.realloc_calls++;total.requested+=n;total.realloc_bytes+=n;event(caller,2,n);
  if(p||n==0){remove_pointer((void*)old_address);if(p)add(p,n);}else total.failed++;
 }return p;
}
void free(void *p) {
 void *caller=__builtin_return_address(0);
 /* A final free may be tail-called, leaving an external return address.
    Tracked ownership still identifies it without counting unrelated frees. */
 if(enabled&&(selected(caller)||(p&&find((uintptr_t)p,0)))){
  if(p){total.free_calls++;remove_pointer(p);}else total.free_null_calls++;
  event(caller,3,0);
 }
 __libc_free(p);
}
void profile_begin(uintptr_t from,uintptr_t to,uintptr_t image_base) {
 enabled=0;memset(live,0,sizeof(live));memset(rows,0,sizeof(rows));memset(&total,0,sizeof(total));
 low=from;high=to;base=image_base;enabled=1;
}
void profile_end(void) {enabled=0;}
const summary *profile_summary(void) {return &total;}
const site *profile_sites(void) {return rows;}
/* A host-only forwarding/accounting self-test, outside the model measurement. */
__attribute__((noinline)) void profile_selftest(void) {
 void *volatile a=malloc(32);void *volatile b=calloc(2,8);
 a=realloc((void*)a,64);free((void*)a);free((void*)b);
}
