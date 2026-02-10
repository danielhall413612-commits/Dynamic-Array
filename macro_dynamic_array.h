#ifndef MDA_H
#ifndef MDA_H

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct{
	void (*get)(void*, size_t, void*);
	void (*set)(void*, size_t, void*);
	void (*pop)(void*, size_t, void*);
	void (*push)(void*, size_t, void*);
	void (*clear)(void*);
	void (*sort)(void*,int(*compare)(void* a, void* b), size_t, size_t);\
	void (*destroy)(void*);
}DA_VTable;

typedef struct{
	DA_VTable vTable;
	void* array;
	size_t size;
	size_t count;
	float growth;
}DA_Super;

#define DYNAMICARRAY(T__)\
typedef struct{\
	DA_Super super;\
}T__##DynamicArray;\
\
int da_##T__##_grow(void* a){\
	T__##DynamicArray* arr = (T__##DynamicArray*) a;\
	size_t nsize = (size_t)((float)arr->super.size * arr->super.growth);\
	T__* narray = (T__*)realloc(arr->super.array, nsize * sizeof(T__));\
	if(!narray){printf("out of memory\n"); return 0;}\
	arr->super.size = nsize;\
	arr->super.array = (void*)narray;\
	return 1;\
}\
int da_##T__##_shrink(void* a){\
	T__##DynamicArray* arr = (T__##DynamicArray*) a;\
	size_t nsize = (sizet)(arr->super.count * arr->super.growth);\
	T__* narray = (T__*)realloc(arr->super.array, nsize * sizeof(T__));\
	if(!narray){printf("out of memory\n"); return 0;}\
	arr->super.size = nsize;\
	arr->super.array = (void*)narray;\
	return 1;\
}\
\
void da_##T__##_get(void* a, size_t at, void* readTo){\
	T__##DynamicArray* arr = (T__##DynamicArray*) a;\
	if (at < arr->super.count)*((T__*)readTo) = ((T__*)(arr->super.array))[at];\
	else printf("get index out of scope\n");\
}\
\
void da_##T__##_set(void* a, size_t at, void* value){\
	T__##DynamicArray* arr = (T__##DynamicArray*) a;\
	if (at < arr->super.count) ((T__*)(arr->super.array))[at] = *((T__*)value);\
	else printf("set index out of scope\n");\
}\
\
void da_##T__##_pop(void* a, size_t at, void* popTo){\
	T__##DynamicArray* arr = (T__##DynamicArray*) a;\
	if (at < arr->super.count){\
		if(arr->super.count - 1 < (arr->super.size/arr->super.growth)/arr->super.growth) da_##T__##_shrink(arr);\
		T__ pop = ((T__*)(arr->super.array))[at]; /* get pop value */\
		\
		/* reshape array*/\
		size_t offsize = arr->super.count - (at + 1);\
		if (offsize > 0){\
			T__* offdata = (T__*)malloc(offsize * sizeof(T__));\
			if (!offdata) printf("out of memory\n");\
			memcpy(offdata, (T__*)(arr->super.array) + at + 1, offsize * sizeof(T__));\
			memcpy((T__*)(arr->super.array) + at, offdata, offsize * sizeof(T__));\
			free(offdata);\
		}\
		arr->super.count--;\
		if (popTo) *((T__*)popTo) = pop;\
	}else printf("pop index out of scope\n");\
}\
\
void da_##T__##_push(void* a, size_t at, void* value){\
	T__##DynamicArray* arr = (T__##DynamicArray*) a;\
	if(at <= arr->super.count){\
		if(arr->super.count + 1 >= arr->super.size) if (!da_##T__##_grow(arr)) return;\
		size_t offsize = arr->super.count - (at);\
		if(offsize > 0){\
			T__* offdata = (T__*)malloc(offsize * sizeof(T__));\
			if (!offdata){printf("out of memory\n"); return;}\
			memcpy(offdata, (T__*)(arr->super.array) + at, offsize * sizeof(T__));\
			memcpy((T__*)(arr->super.array) + at + 1, offdata, offsize * sizeof(T__));\
			free(offdata);\
		}\
		((T__*)(arr->super.array))[at] = *((T__*)value);\
		arr->super.count++;\
	}else printf("push index out of scope\n");\
}\
\
void da_##T__##_clear(void* a){\
	T__##DynamicArray* arr = (T__##DynamicArray*) a;\
	arr->super.count = 0;\
}\
/*compare function should return ONLY 0 and 1*/\
void da_##T__##_sort(void* a, int (*compare)(void* a, void* b), size_t low, size_t high){\
	if(high <= low) return;\
	T__##DynamicArray* arr = (T__##DynamicArray*) a;\
	T__* iarr = (T__*) arr->super.array;\
	size_t i = low, j = high;\
	T__ p = iarr[low]\
	while(low < high){\
		while(compare(&(iarr[low]), &p) && i < high) i++;\
		while(!compare(&(iarr[high]), &p) && j > low) j--;\
		if (i<j){\
			T__ t = iarr[i];\
			iarr[i] = iarr[j];\
			iarr[j] = t;\
		}\
	}\
	T__ t = iarr[low];\
	iarr[low] = iarr[j];\
	iarr[j] = t;\
	da_##T__##_sort(a, compare, low, j-1);\
	da_##T__##_sort(a, compare, j+1, high);\
}\
\
void da_##T__##_destroy(void* a){\
	T__##DynamicArray* arr = (T__##DynamicArray*) a;\
	free(arr->super.array);\
	free(arr);\
}\
\
T__##DynamicArray* da_##T__##_init(size_t isize, float growth){\
	T__##DynamicArray* arr = (T__##DynamicArray*)malloc(sizeof(T__##DynamicArray));\
	if (!arr){printf("out of memory\n"); return NULL;}\
	arr->super.size = isize;\
	arr->super.growth = growth;\
	arr->super.count = 0;\
\
	arr->super.array = malloc(arr->super.size * sizeof(T__));\
	if (!arr->super.array){\
		printf("out of memory\n");\
		free(arr);\
		return NULL;\
	}\
\
	arr->super.vTable.get = da_##T__##_get;\
	arr->super.vTable.set = da_##T__##_set;\
	arr->super.vTable.pop = da_##T__##_pop;\
	arr->super.vTable.push = da_##T__##_push;\
	arr->super.vTable.clear = da_##T__##_clear;\
	arr->super.vTable.sort = da_##T__##_sort;\
	arr->super.vTable.destroy = da_##T__##_destroy;\
\
	return arr;\
}

size_t da_size(void* a);
void da_get(void* a, size_t at, void* getTo);
void da_set(void* a, size_t at, void* value);
void da_pop(void* a, size_t at, void* popTo);
void da_pop_front(void* a, void* popTo);
void da_pop_back(void* a, void* popTo);
void da_push(void* a, size_t at, void* value);
void da_push_front(void* a, void* value);
void da_push_back(void* a, void* value);
void da_clear(void* a);
void da_sort(void* a, int(*compare)(void*, void*));
void da_erase(void* a, size_t at);
void da_destroy(void* a);

#endif
