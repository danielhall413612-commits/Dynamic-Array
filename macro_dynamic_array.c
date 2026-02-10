#include "macro_dynamic_array.h"

size_t da_size(void* a){
	return ((DA_Super*)a)->count;
}

void da_get(void* a, size_t at, void* getTo){
	((DA_Super*)a)->vTable.get(a, at, getTo);
}

void da_set(void* a, size_t at, void* value){
	((DA_Super*)a)->vTable.set(a, at, value);
}

void da_pop(void* a, size_t at, void* popTo){
	((DA_Super*)a)->vTable.pop(a, at, popTo);
}

void da_pop_front(void* a, void* popTo){
	((DA_Super*)a)->vTable.pop(a, 0, popTo);
}

void da_pop_back(void* a, void* popTo){
	((DA_Super*)a)->vTable.pop(a, da_size(a) - 1, popTo);
}

void da_push(void* a, size_t at, void* value){
	((DA_Super*)a)->vTable.push(a, at, value);
}

void da_push_front(void* a, void* value){
	((DA_Super*)a)->vTable.push(a, 0, value);
}

void da_push_back(void* a, void* value){
	((DA_Super*)a)->vTable.push(a, da_size(a), value);
}

void da_clear(void* a){
	((DA_Super*)a)->vTable.clear(a);
}

void da_sort(void* a, int(*compare)(void*, void*)){
	((DA_Super*)a)->vTable.sort(a, compare, 0, da_size(a));
}

void da_erase(void* a, size_t at){
	((DA_Super*)a)->vTable.pop(a, at, NULL);
}

void da_destroy(void* a){
	((DA_Super*)a)->vTable.destroy(a);
}
