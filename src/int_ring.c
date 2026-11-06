#include "int_ring.h"
#include <assert.h>

void int_ring_init(IntRing* ring){
    assert(ring != NULL);

    ring->head = 0;
    ring->tail = 0;
    ring->size = 0;

    for (size_t i = 0 ; i < INT_RING_CAPACITY; i++){
        ring->data[i] = 0;
    }
}

bool int_ring_push(IntRing* ring, int value){
    assert(ring != NULL);

    if (int_ring_is_full(ring)) {
        return false;
    }

    ring->data[ring->tail] = value;
    ring->tail = (ring->tail + 1) % INT_RING_CAPACITY;
    ring->size++;
    return true;
}

bool int_ring_pop(IntRing* ring, int* value){
    assert(ring != NULL);
    assert(value != NULL);

    if (int_ring_is_empty(ring)) {
        return false;
    }

    *value = ring->data[ring->head];
    ring->head = (ring->head + 1) % INT_RING_CAPACITY;
    ring->size--;
    return true;
}

bool int_ring_peek(const IntRing* ring, int* value){
    assert(ring != NULL);
    assert(value != NULL);

    if (int_ring_is_empty(ring)) {
        return false;
    }

    *value = ring->data[ring->head];
    return true;
}

bool int_ring_is_empty(const IntRing* ring){
    assert(ring != NULL);

    return int_ring_size(ring) == 0;
}

bool int_ring_is_full(const IntRing* ring){
    assert(ring != NULL);

    return int_ring_size(ring) == INT_RING_CAPACITY;
}

size_t int_ring_size(const IntRing* ring){
    assert(ring != NULL);

    return ring->size;
}