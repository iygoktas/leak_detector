#ifndef SMALLOC_
#define SMALLOC_

void *override_malloc(int x, char *folder, int row);

#define malloc(x) override_malloc(x, __FILE__, __LINE__)
#endif


#ifndef SFREE_
#define SFREE_

void override_free(void *x);

#define free(x) override_free(x)
#endif
