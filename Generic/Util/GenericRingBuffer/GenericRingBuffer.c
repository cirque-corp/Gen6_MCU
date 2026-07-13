
/*--------------------------------------------------------------------------*\
 
    Filename       : GenericRingBuffer.c
    Description    : modified from https://gist.github.com/jsimmons/609674
    
    Revision Log:

       WHO        WHEN                          WHAT                                            
    ---------   --------   ------------------------------------------------
 
\*--------------------------------------------------------------------------*/

#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "GenericRingBuffer.h"

bool rb_is_empty(RingBuffer *buf)
{
    return (bool)(buf->fill == 0);
}

bool rb_is_full(RingBuffer *buf)
{
    return (bool)(buf->fill == buf->size);
}

size_t rb_size(RingBuffer *buf)
{
    return buf->size;
}

size_t rb_used(RingBuffer *buf)
{
    return buf->fill;
}

size_t rb_remain(RingBuffer *buf)
{
    return buf->size - buf->fill;
}

void rb_empty(RingBuffer *buf)
{
    buf->head = buf->fill = 0;
}

void rb_init( RingBuffer *buf, uint8_t *byteBuf, size_t bytes)
{
    buf->data = byteBuf;

    buf->size = bytes;
    buf->head = buf->fill = 0;
}

static void advance_tail(RingBuffer *buf, size_t bytes)
{
    buf->fill += bytes;
}

void rb_write(RingBuffer *buf, const uint8_t *from, size_t bytes)
{
    uint8_t *tail = buf->data + ((buf->head + buf->fill) % buf->size);
    uint8_t *write_end = buf->data + ((buf->head + buf->fill + bytes) % buf->size);

    if(tail <= write_end)
    {
        memcpy(tail, from, bytes);
    }
    else
    {
        uint8_t *end = buf->data + buf->size;
        
        size_t first_write = (size_t)(end - tail);
				size_t second_write = bytes - first_write;
			
				memcpy(tail, from, first_write);
			  memcpy(buf->data, from + first_write, second_write);
    }

    advance_tail(buf, bytes);
}

uint8_t *rb_write_pointer(RingBuffer *buf, size_t *writable)
{
		uint8_t *head;
		uint8_t *tail;
	
    if(rb_is_full(buf))
    {
        *writable = 0;
        return NULL;
    }

    head = buf->data + buf->head;
    tail = buf->data + ((buf->head + buf->fill) % buf->size);

    if(tail < head)
    {
        *writable = (size_t)(head - tail);
    }
    else
    {
        uint8_t *end = buf->data + buf->size;
        *writable = (size_t)(end - tail);
    }

    return tail;
}

void rb_write_commit(RingBuffer *buf, size_t bytes)
{
    advance_tail(buf, bytes);
}

static void advance_head(RingBuffer *buf, size_t bytes)
{
    buf->head = (buf->head + bytes) % buf->size;
    buf->fill -= bytes;
}

void rb_read(RingBuffer *buf, uint8_t *to, size_t bytes, bool commit)
{
    uint8_t *head = buf->data + buf->head;
    uint8_t *end_read = buf->data + ((buf->head + bytes) % buf->size);

    if(end_read <= head)
    {
        uint8_t *end = buf->data + buf->size;

        size_t first_read = (size_t)(end - head);
        size_t second_read = bytes - first_read;
			
				memcpy(to, head, first_read);
        memcpy(to + first_read, buf->data, second_read);
    }
    else
    {
        memcpy(to, head, bytes);
    }

    if(commit)
    	advance_head(buf, bytes); 
}

const uint8_t *rb_read_pointer(RingBuffer *buf, size_t offset, size_t *readable)
{
		uint8_t *head;
		uint8_t *tail;
	
    if(rb_is_empty(buf))
    {
        *readable = 0;
        return NULL;
    }

    head = buf->data + ((buf->head + offset) % buf->size);
    tail = buf->data + ((buf->head + offset + buf->fill) % buf->size);

    if(tail <= head)
    {
        uint8_t *end = buf->data + buf->size;
        *readable = (size_t)(end - head);
    }
    else
    {
        *readable = (size_t)(tail - head);
    }

    return head;
}

void rb_read_commit(RingBuffer *buf, size_t bytes)
{
    advance_head(buf, bytes);
}

void rb_stream(RingBuffer *from, RingBuffer *to, size_t bytes)
{
    size_t copied = 0;
    while(copied < bytes)
    {
        size_t can_read;
        const uint8_t *from_ptr = rb_read_pointer(from, copied, &can_read);

        size_t copied_this_read = 0;
        
        while(copied_this_read < can_read)
        {
            size_t can_write;
            uint8_t *to_ptr = rb_write_pointer(to, &can_write);

            size_t write = (can_read > can_write) ? can_write : can_read;
            memcpy(to_ptr, from_ptr, write);

            copied_this_read += write;
        }

        copied += copied_this_read;
    }

    advance_tail(to, copied);
}


