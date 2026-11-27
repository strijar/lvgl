/* Isolated alternatives, never linked into the working Object model. */
#include <cstdio>
#include <cstdlib>
#include <malloc.h>
#include <new>
struct ArrayNode {
    virtual ~ArrayNode() = default;
    void *display=nullptr;
    ArrayNode *parent=nullptr, **children=nullptr;
    void *style=nullptr,*callback=nullptr,*context=nullptr;
    int bounds[4]={}; unsigned count=0; bool hidden=false,attached=false;
};
struct ListNode {
    virtual ~ListNode() = default;
    void *display=nullptr;
    ListNode *parent=nullptr,*first=nullptr,*last=nullptr,*prev=nullptr,*next=nullptr;
    void *style=nullptr,*callback=nullptr,*context=nullptr;
    int bounds[4]={}; bool hidden=false,attached=false;
};
static constexpr unsigned N=1024;
static unsigned parent_index(unsigned i,unsigned shape) { return shape==0 ? 0 : shape==1 ? (i-1)/2 : i-1; }
int main()
{
    std::puts("shape,nodes,array_size,list_size,array_usable_bytes,list_usable_bytes,array_realloc_calls,list_realloc_calls,array_index_steps,list_index_steps");
    for(unsigned shape=0;shape<3;++shape) {
        ArrayNode *a[N]; ListNode *b[N];size_t amem=0,bmem=0;
        for(unsigned i=0;i<N;++i) {
            void *ap=std::malloc(sizeof(ArrayNode)),*bp=std::malloc(sizeof(ListNode));if(!ap || !bp) std::abort();
            a[i]=new(ap) ArrayNode; b[i]=new(bp) ListNode;
            amem+=malloc_usable_size(ap);bmem+=malloc_usable_size(bp);
            if(i) {
                unsigned p=parent_index(i,shape);
                size_t before=a[p]->children ? malloc_usable_size(a[p]->children):0;
                auto **items=static_cast<ArrayNode **>(std::realloc(a[p]->children,(a[p]->count+1)*sizeof(ArrayNode *)));
                if(!items) std::abort();
                a[p]->children=items;
                amem=amem-before+malloc_usable_size(items);
                a[p]->children[a[p]->count++]=a[i];a[i]->parent=a[p];
                b[i]->parent=b[p];b[i]->prev=b[p]->last;
                if(b[p]->last) b[p]->last->next=b[i];else b[p]->first=b[i];b[p]->last=b[i];
            }
        }
        unsigned array_steps=0,list_steps=0;
        for(unsigned i=0;i<N;++i) {
            ListNode *cursor=b[i]->last;
            for(unsigned j=a[i]->count;j>0;--j) {
                if(!cursor || cursor->parent!=b[i]) std::abort();
                cursor=cursor->prev;
            }
            if(cursor) std::abort();
            for(unsigned j=0;j<a[i]->count;++j) {
                ++array_steps;cursor=b[i]->first;
                for(unsigned k=0;k<j;++k) { cursor=cursor->next;++list_steps; }
                ++list_steps;if(!cursor || !a[i]->children[j]) std::abort();
            }
        }
        std::printf("%s,%u,%zu,%zu,%zu,%zu,%u,0,%u,%u\n",shape==0?"star":shape==1?"binary":"chain",N,sizeof(ArrayNode),sizeof(ListNode),amem,bmem,N-1,array_steps,list_steps);
        for(unsigned i=0;i<N;++i) {std::free(a[i]->children);a[i]->~ArrayNode();std::free(a[i]);b[i]->~ListNode();std::free(b[i]);}
    }
}
