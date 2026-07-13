/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif


/*--------------------------------------------------------------------------*\
 
    Filename       : GenericRingBuffer.h
    Description    : modified from https://gist.github.com/jsimmons/609674
    
    Revision Log:

       WHO        WHEN                          WHAT                                            
    ---------   --------   ------------------------------------------------
 
\*--------------------------------------------------------------------------*/

#ifndef RIRC_RING_BUFFER_H
/** @cond GUARD_MACRO */
#define RIRC_RING_BUFFER_H  /**< Guard macro */
/** @endcond */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**
 * @struct RingBuffer
 *
 * @brief Ring Buffer struct.
 */
typedef struct
{
    uint8_t *data;  /**< The data */
    size_t size;	/**< The size */

    size_t head;	/**< The head */
    size_t fill;	/**< The fill */
} RingBuffer;   

/**
 * @fn bool rb_is_empty(RingBuffer *buf);
 *
 * @brief Rb is empty.
 *
 * @param [in,out] buf If non-null, the buffer.
 *
 * @return True if it succeeds, false if it fails.
 */
bool rb_is_empty(RingBuffer *buf);

/**
 * @fn bool rb_is_full(RingBuffer *buf);
 *
 * @brief Rb is full.
 *
 * @param [in,out] buf If non-null, the buffer.
 *
 * @return True if it succeeds, false if it fails.
 */
bool rb_is_full(RingBuffer *buf);

/**
 * @fn size_t rb_size(RingBuffer *buf);
 *
 * @brief Rb size.
 *
 * @param [in,out] buf If non-null, the buffer.
 *
 * @return A size_t.
 */
size_t rb_size(RingBuffer *buf);

/**
 * @fn size_t rb_used(RingBuffer *buf);
 *
 * @brief Rb used.
 *
 * @param [in,out] buf If non-null, the buffer.
 *
 * @return A size_t.
 */
size_t rb_used(RingBuffer *buf);

/**
 * @fn size_t rb_remain(RingBuffer *buf);
 *
 * @brief Rb remain.
 *
 * @param [in,out] buf If non-null, the buffer.
 *
 * @return A size_t.
 */
size_t rb_remain(RingBuffer *buf);

/**
 * @fn void rb_empty(RingBuffer *buf);
 *
 * @brief Rb empty.
 *
 * @param [in,out] buf If non-null, the buffer.
 */
void rb_empty(RingBuffer *buf);

/**
 * @fn void rb_init( RingBuffer *buf, uint8_t *byteBuf, size_t bytes );
 *
 * @brief Rb init.
 *
 * @param [in,out] buf	   If non-null, the buffer.
 * @param [in,out] byteBuf If non-null, buffer for byte data.
 * @param 		   bytes   The bytes.
 */
void rb_init( RingBuffer *buf, uint8_t *byteBuf, size_t bytes );

/**
 * @fn void rb_write(RingBuffer *buf, const uint8_t *from, size_t bytes);
 *
 * @brief Rb write.
 *
 * @param [in,out] buf   If non-null, the buffer.
 * @param 		   from  Source for the.
 * @param 		   bytes The bytes.
 */
void rb_write(RingBuffer *buf, const uint8_t *from, size_t bytes);

/**
 * @fn uint8_t *rb_write_pointer(RingBuffer *buf, size_t *writable);
 *
 * @brief Rb write pointer.
 *
 * @param [in,out] buf	    If non-null, the buffer.
 * @param [in,out] writable If non-null, the writable.
 *
 * @return Null if it fails, else a pointer to a uint8_t.
 */
uint8_t *rb_write_pointer(RingBuffer *buf, size_t *writable);

/**
 * @fn void rb_write_commit(RingBuffer *buf, size_t bytes);
 *
 * @brief Rb write commit.
 *
 * @param [in,out] buf   If non-null, the buffer.
 * @param 		   bytes The bytes.
 */
void rb_write_commit(RingBuffer *buf, size_t bytes);

/**
 * @fn void rb_read(RingBuffer *buf, uint8_t *to, size_t bytes, bool commit);
 *
 * @brief Rb read.
 *
 * @param [in,out] buf   If non-null, the buffer.
 * @param [in,out] to    If non-null, to.
 * @param 		   bytes The bytes.
 * @param 		   commit true to commit read (removes bytes from ring buffer)
 */
void rb_read(RingBuffer *buf, uint8_t *to, size_t bytes, bool commit);

/**
 * @fn const char *rb_read_pointer(RingBuffer *buf, size_t offset, size_t *readable);
 *
 * @brief Rb read pointer.
 *
 * @param [in,out] buf	    If non-null, the buffer.
 * @param 		   offset   The offset.
 * @param [in,out] readable If non-null, the readable.
 *
 * @return Null if it fails, else a pointer to a const uint8_t.
 */
const uint8_t *rb_read_pointer(RingBuffer *buf, size_t offset, size_t *readable);

/**
 * @fn void rb_read_commit(RingBuffer *buf, size_t bytes);
 *
 * @brief Rb read commit.
 *
 * @param [in,out] buf   If non-null, the buffer.
 * @param 		   bytes The bytes.
 */
void rb_read_commit(RingBuffer *buf, size_t bytes);

/**
 * @fn void rb_stream(RingBuffer *from, RingBuffer *to, size_t bytes);
 *
 * @brief Rb stream.
 *
 * @param [in,out] from  If non-null, source for the.
 * @param [in,out] to    If non-null, to.
 * @param 		   bytes The bytes.
 */
void rb_stream(RingBuffer *from, RingBuffer *to, size_t bytes);

/**
 * @fn void rb_free(RingBuffer *buf);
 *
 * @brief Rb free.
 *
 * @param [in,out] buf If non-null, the buffer.
 */
void rb_free(RingBuffer *buf);

#endif



#ifdef __cplusplus
}
#endif
