
#include "cmsis_os.h"

#include <string.h>

#include "PlatformFunctions.h"

// This macro is used to change the function names so unit tests
// can test each function without making them function pointers
#if (NO_RTOS_CMSIS_UNIT_TEST_FUNCTION_SIGNATURES == 1)
#define FUNCTION_SIGNATURE(return_type, func_name_and_args) return_type no_RTOS_##func_name_and_args
#define FUNCTION_CALL(func_name) no_RTOS_##func_name
#else
#define FUNCTION_SIGNATURE(return_type, func_name_and_args) return_type func_name_and_args
#define FUNCTION_CALL(func_name) func_name
#endif


FUNCTION_SIGNATURE(bool, osIsInterruptContext(void));
FUNCTION_SIGNATURE(void *, osAllocMemory(size_t size));
FUNCTION_SIGNATURE(void, osFreeMemory(void * ptr));

#include <assert.h>
static void CheckArgs(uint32_t millisec)
{
    if (millisec != 0)
    {
        assert(false);
    }
}

//  ==== Kernel Control Functions ====

/// Initialize the RTOS Kernel for creating objects.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osKernelInitialize shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osKernelInitialize(void))
{
    return osErrorOS;
}

/// Start the RTOS Kernel.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osKernelStart shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osKernelStart(void))
{
    return osErrorOS;
}

/// Check if the RTOS kernel is already started.
/// \note MUST REMAIN UNCHANGED: \b osKernelRunning shall be consistent in every CMSIS-RTOS.
/// \return 0 RTOS is not started, 1 RTOS is started.
FUNCTION_SIGNATURE(int32_t , osKernelRunning(void))
{
    return 0;
}

#if (defined (osFeature_SysTick)  &&  (osFeature_SysTick != 0))     // System Timer available

/// Get the RTOS kernel system timer counter 
/// \note MUST REMAIN UNCHANGED: \b osKernelSysTick shall be consistent in every CMSIS-RTOS.
/// \return RTOS kernel system timer as 32-bit value 
FUNCTION_SIGNATURE(uint32_t , osKernelSysTick(void))
{
    return 0;
}

#endif    // System Timer available

//  ==== Thread Management ====

/// Create a thread and add it to Active Threads and set it to state READY.
/// \param[in]     thread_def    thread definition referenced with \ref osThread.
/// \param[in]     argument      pointer that is passed to the thread function as start argument.
/// \return thread ID for reference by other functions or NULL in case of error.
/// \note MUST REMAIN UNCHANGED: \b osThreadCreate shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osThreadId , osThreadCreate(const osThreadDef_t *thread_def, void *argument))
{
    (void)thread_def;
    (void)argument;
    return NULL;
}

/// Return the thread ID of the current running thread.
/// \return thread ID for reference by other functions or NULL in case of error.
/// \note MUST REMAIN UNCHANGED: \b osThreadGetId shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osThreadId , osThreadGetId(void))
{
    return NULL;
}

/// Terminate execution of a thread and remove it from Active Threads.
/// \param[in]     thread_id   thread ID obtained by \ref osThreadCreate or \ref osThreadGetId.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osThreadTerminate shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osThreadTerminate(osThreadId thread_id))
{
    (void)thread_id;
    return osErrorOS;
}

/// Pass control to next thread that is in state \b READY.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osThreadYield shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osThreadYield(void))
{
    return osErrorOS;
}

/// Change priority of an active thread.
/// \param[in]     thread_id     thread ID obtained by \ref osThreadCreate or \ref osThreadGetId.
/// \param[in]     priority      new priority value for the thread function.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osThreadSetPriority shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osThreadSetPriority(osThreadId thread_id, osPriority priority))
{
    (void)thread_id;
    (void)priority;
    return osErrorOS;
}

/// Get current priority of an active thread.
/// \param[in]     thread_id     thread ID obtained by \ref osThreadCreate or \ref osThreadGetId.
/// \return current priority value of the thread function.
/// \note MUST REMAIN UNCHANGED: \b osThreadGetPriority shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osPriority , osThreadGetPriority(osThreadId thread_id))
{
    (void)thread_id;
    return osPriorityIdle;
}


//  ==== Generic Wait Functions ====

/// Wait for Timeout (Time Delay).
/// \param[in]     millisec      time delay value
/// \return status code that indicates the execution status of the function.
FUNCTION_SIGNATURE(osStatus , osDelay(uint32_t millisec))
{
    if (Platform_SpinWait(millisec))
    {
        return osOK;
    }
    else
    {
        return osErrorOS;
    }
}

#if (defined (osFeature_Wait)  &&  (osFeature_Wait != 0))     // Generic Wait available

/// Wait for Signal, Message, Mail, or Timeout.
/// \param[in] millisec          timeout value or 0 in case of no time-out
/// \return event that contains signal, message, or mail information or error code.
/// \note MUST REMAIN UNCHANGED: \b osWait shall be consistent in every CMSIS-RTOS.
osEvent osWait(uint32_t millisec);

#endif  // Generic Wait available


//  ==== Timer Management Functions ====

/// Create a timer.
/// \param[in]     timer_def     timer object referenced with \ref osTimer.
/// \param[in]     type          osTimerOnce for one-shot or osTimerPeriodic for periodic behavior.
/// \param[in]     argument      argument to the timer call back function.
/// \return timer ID for reference by other functions or NULL in case of error.
/// \note MUST REMAIN UNCHANGED: \b osTimerCreate shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osTimerId , osTimerCreate(const osTimerDef_t *timer_def, os_timer_type type, void *argument))
{
    (void)timer_def;
    (void)type;
    (void)argument;
    assert(0);
    return NULL;
}

/// Start or restart a timer.
/// \param[in]     timer_id      timer ID obtained by \ref osTimerCreate.
/// \param[in]     millisec      time delay value of the timer.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osTimerStart shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osTimerStart(osTimerId timer_id, uint32_t millisec))
{
    (void)timer_id;
    (void)millisec;
    assert(0);
    return osErrorOS;
}

/// Stop the timer.
/// \param[in]     timer_id      timer ID obtained by \ref osTimerCreate.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osTimerStop shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osTimerStop(osTimerId timer_id))
{
    (void)timer_id;
    assert(0);
    return osErrorOS;
}

/// Delete a timer that was created by \ref osTimerCreate.
/// \param[in]     timer_id      timer ID obtained by \ref osTimerCreate.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osTimerDelete shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osTimerDelete(osTimerId timer_id))
{
    (void)timer_id;
    assert(0);
    return osErrorOS;
}


//  ==== Signal Management ====

/// Set the specified Signal Flags of an active thread.
/// \param[in]     thread_id     thread ID obtained by \ref osThreadCreate or \ref osThreadGetId.
/// \param[in]     signals       specifies the signal flags of the thread that should be set.
/// \return previous signal flags of the specified thread or 0x80000000 in case of incorrect parameters.
/// \note MUST REMAIN UNCHANGED: \b osSignalSet shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(int32_t , osSignalSet(osThreadId thread_id, int32_t signals))
{
    (void)thread_id;
    (void)signals;
    assert(0);
    return 0;
}

/// Clear the specified Signal Flags of an active thread.
/// \param[in]     thread_id     thread ID obtained by \ref osThreadCreate or \ref osThreadGetId.
/// \param[in]     signals       specifies the signal flags of the thread that shall be cleared.
/// \return previous signal flags of the specified thread or 0x80000000 in case of incorrect parameters or call from ISR.
/// \note MUST REMAIN UNCHANGED: \b osSignalClear shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(int32_t , osSignalClear(osThreadId thread_id, int32_t signals))
{
    (void)thread_id;
    (void)signals;
    assert(0);
    return 0;
}

/// Wait for one or more Signal Flags to become signaled for the current \b RUNNING thread.
/// \param[in]     signals       wait until all specified signal flags set or 0 for any single signal flag.
/// \param[in]     millisec      timeout value or 0 in case of no time-out.
/// \return event flag information or error code.
/// \note MUST REMAIN UNCHANGED: \b osSignalWait shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osEvent , osSignalWait(int32_t signals, uint32_t millisec))
{
    (void)signals;
    (void)millisec;
    osEvent Event = { .status = osErrorOS };
    assert(0);
    return Event;
}


//  ==== mutex Management ====

/// Create and Initialize a mutex object.
/// \param[in]     mutex_def     mutex definition referenced with \ref osMutex.
/// \return mutex ID for reference by other functions or NULL in case of error.
/// \note MUST REMAIN UNCHANGED: \b osMutexCreate shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osMutexId , osMutexCreate(const osMutexDef_t *mutex_def))
{
    (void)mutex_def;
    assert(0);
    return NULL;
}

/// Wait until a mutex becomes available.
/// \param[in]     mutex_id      mutex ID obtained by \ref osMutexCreate.
/// \param[in]     millisec      timeout value or 0 in case of no time-out.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osMutexWait shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osMutexWait(osMutexId mutex_id, uint32_t millisec))
{
    (void)mutex_id;
    (void)millisec;
    assert(0);
    return osErrorOS;
}

/// Release a mutex that was obtained by \ref osMutexWait.
/// \param[in]     mutex_id      mutex ID obtained by \ref osMutexCreate.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osMutexRelease shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osMutexRelease(osMutexId mutex_id))
{
    (void)mutex_id;
    assert(0);
    return osErrorOS;
}

/// Delete a mutex that was created by \ref osMutexCreate.
/// \param[in]     mutex_id      mutex ID obtained by \ref osMutexCreate.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osMutexDelete shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osMutexDelete(osMutexId mutex_id))
{
    (void)mutex_id;
    assert(0);
    return osErrorOS;
}


//  ==== Semaphore Management Functions ====

#if (defined (osFeature_Semaphore)  &&  (osFeature_Semaphore != 0))     // Semaphore available

/// Create and Initialize a Semaphore object used for managing resources.
/// \param[in]     semaphore_def semaphore definition referenced with \ref osSemaphore.
/// \param[in]     count         number of available resources.
/// \return semaphore ID for reference by other functions or NULL in case of error.
/// \note MUST REMAIN UNCHANGED: \b osSemaphoreCreate shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osSemaphoreId , osSemaphoreCreate(const osSemaphoreDef_t *semaphore_def, int32_t count))
{
    (void)semaphore_def;
    (void)count;
    assert(0);
    return NULL;
}

/// Wait until a Semaphore token becomes available.
/// \param[in]     semaphore_id  semaphore object referenced with \ref osSemaphoreCreate.
/// \param[in]     millisec      timeout value or 0 in case of no time-out.
/// \return number of available tokens, or -1 in case of incorrect parameters.
/// \note MUST REMAIN UNCHANGED: \b osSemaphoreWait shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(int32_t , osSemaphoreWait(osSemaphoreId semaphore_id, uint32_t millisec))
{
    (void)semaphore_id;
    (void)millisec;
    assert(0);
    return 0;
}

/// Release a Semaphore token.
/// \param[in]     semaphore_id  semaphore object referenced with \ref osSemaphoreCreate.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osSemaphoreRelease shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osSemaphoreRelease(osSemaphoreId semaphore_id))
{
    (void)semaphore_id;
    assert(0);
    return osErrorOS;
}

/// Delete a Semaphore that was created by \ref osSemaphoreCreate.
/// \param[in]     semaphore_id  semaphore object referenced with \ref osSemaphoreCreate.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osSemaphoreDelete shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osSemaphoreDelete(osSemaphoreId semaphore_id))
{
    (void)semaphore_id;
    assert(0);
    return osErrorOS;
}

#endif     // Semaphore available


//  ==== Memory Pool Management Functions ====

#if (defined (osFeature_Pool)  &&  (osFeature_Pool != 0))  // Memory Pool Management available

typedef struct
{
    uint32_t        numOfItems;
    uint32_t        sizeOfItem;
    uint32_t        availableMask;  // A 1 bit represents an available pool
    void            *memoryStart;
} os_pool_cb;


FUNCTION_SIGNATURE( osPoolId, osPoolInit( const osPoolDef_t *pool_def, void *preallocatedStructure, size_t structLength ) )
{
    size_t startAlignmentBytes, poolAlignmentBytes;
    os_pool_cb *poolInfo = preallocatedStructure;

    // Check parameters
    // Current implementation is limited to 32 items per pool
    if ( ( pool_def == 0 ) ||
        ( pool_def->pool_sz > 32 ) )
        return NULL;

    // Allocate a little more room, if needed, to make sure the buffer
    // pool starts on a 4-byte alignment. This can help with memory accesses
#define BYTE_POOL_ALIGNMENT (4)
    startAlignmentBytes = ( BYTE_POOL_ALIGNMENT - ( sizeof( os_pool_cb ) % BYTE_POOL_ALIGNMENT ) ) % BYTE_POOL_ALIGNMENT;
    poolAlignmentBytes = ( BYTE_POOL_ALIGNMENT - ( pool_def->item_sz % BYTE_POOL_ALIGNMENT ) ) % BYTE_POOL_ALIGNMENT;

    if ( structLength < ( sizeof( os_pool_cb ) + startAlignmentBytes + ( ( pool_def->item_sz + poolAlignmentBytes ) * pool_def->pool_sz ) ) )
        return NULL;

    // Init members
    poolInfo->numOfItems = pool_def->pool_sz;
    poolInfo->sizeOfItem = pool_def->item_sz + poolAlignmentBytes;
    poolInfo->availableMask = ~( ( ~0U ) << poolInfo->numOfItems ); // Default all pools to be available
    poolInfo->memoryStart = ( ( uint8_t* ) poolInfo ) + sizeof( *poolInfo ) + startAlignmentBytes;

    return ( osPoolId ) poolInfo;
}

/// Create and Initialize a memory pool.
/// \param[in]     pool_def      memory pool definition referenced with \ref osPool.
/// \return memory pool ID for reference by other functions or NULL in case of error.
/// \note MUST REMAIN UNCHANGED: \b osPoolCreate shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osPoolId , osPoolCreate(const osPoolDef_t *pool_def))
{
    os_pool_cb          *poolInfo = NULL;
    size_t              startAlignmentBytes, poolAlignmentBytes = 0;
    size_t              memAllocSize;

    // Check parameters
    // Current implementation is limited to 32 items per pool
    if ((pool_def == 0) ||
        (pool_def->pool_sz > 32) )
        return NULL;

    // Allocate a little more room, if needed, to make sure the buffer
    // pool starts on a 4-byte alignment. This can help with memory accesses
#define BYTE_POOL_ALIGNMENT (4)
    startAlignmentBytes = (BYTE_POOL_ALIGNMENT - (sizeof(os_pool_cb) % BYTE_POOL_ALIGNMENT)) % BYTE_POOL_ALIGNMENT;
    poolAlignmentBytes = (BYTE_POOL_ALIGNMENT - (pool_def->item_sz % BYTE_POOL_ALIGNMENT)) % BYTE_POOL_ALIGNMENT;

    // Allocate memory
    memAllocSize = sizeof( os_pool_cb ) + startAlignmentBytes + ( ( pool_def->item_sz + poolAlignmentBytes ) * pool_def->pool_sz );
    poolInfo = osAllocMemory( memAllocSize );
    if (poolInfo == NULL)
        return NULL;

    FUNCTION_CALL( osPoolInit )( pool_def, poolInfo, memAllocSize );

    return (osPoolId)poolInfo;
}
 
/// Get size of a memory pool item.
/// \param[in]     pool_id       memory pool ID obtain referenced with \ref osPoolCreate.
/// \return Size of a memory pool item.
FUNCTION_SIGNATURE(size_t ,osPoolGetItemSize (osPoolId pool_id))
{
	os_pool_cb  *poolInfo = (os_pool_cb*)pool_id;

	if (poolInfo == NULL) return 0;
	
	return (size_t)poolInfo->sizeOfItem;
}

// Common osPoolAlloc* helper
static FUNCTION_SIGNATURE(void * ,osPoolAllocHelper(os_pool_cb *poolInfo))
{
    uint32_t    i;
    void        *pool = NULL;

    // Before calling this, a semaphore, or equivalent, must have been taken

    // Find an available pool. One must exist, according to the Semaphore we got
    for (i = 0; i < poolInfo->numOfItems; ++i)
    {
        if (poolInfo->availableMask & (1 << i))
        {
            // Clear out this item in the mask
            poolInfo->availableMask &= (uint32_t)~(1u << i);

            // Get the start of the pool
            pool = ((uint8_t*)poolInfo->memoryStart) + (i * poolInfo->sizeOfItem);

            break;
        }
    }

    return pool;
}

/// Allocate a memory block from a memory pool, but wait if none available.
/// \param[in]     pool_id       memory pool ID obtain referenced with \ref osPoolCreate.
/// \param[in]     millisec      time to wait on pool becoming available
/// \return address of the allocated memory block or NULL in case of no memory available.
FUNCTION_SIGNATURE(void * ,osPoolAllocWait(osPoolId pool_id, uint32_t millisec))
{
    os_pool_cb  *poolInfo = (os_pool_cb*)pool_id;
    void        *pool = NULL;
    uint32_t    interruptsSetting;

    CheckArgs(millisec);

    if ((poolInfo == NULL) ||
        (millisec != 0))
        return NULL;

    // Disable interrupts and save what the previous interrupt status was.
    interruptsSetting = Platform_DisableInterrupts();

    if (poolInfo->availableMask != 0)
    {
        pool = FUNCTION_CALL(osPoolAllocHelper)(poolInfo);
    }

    // Re-enable interrupts according to saved value.
    Platform_EnableInterrupts(interruptsSetting);

    return pool;
}

/// Allocate a memory block from a memory pool and set memory block to zero, but wait if none available.
/// \param[in]     pool_id       memory pool ID obtain referenced with \ref osPoolCreate.
/// \param[in]     millisec      time to wait on pool becoming available
/// \return address of the allocated memory block or NULL in case of no memory available.
FUNCTION_SIGNATURE(void * ,osPoolCAllocWait(osPoolId pool_id, uint32_t millisec))
{
    void    *ptr = NULL;
    
    CheckArgs(millisec);
    
    ptr = FUNCTION_CALL(osPoolAllocWait)(pool_id, millisec);
    if (ptr != NULL)
    {
        memset(ptr, 0, ((os_pool_cb*)pool_id)->sizeOfItem);
    }

    return ptr;
}

/// Allocate a memory block from a memory pool.
/// \param[in]     pool_id       memory pool ID obtain referenced with \ref osPoolCreate.
/// \return address of the allocated memory block or NULL in case of no memory available.
/// \note MUST REMAIN UNCHANGED: \b osPoolAlloc shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(void * ,osPoolAlloc(osPoolId pool_id))
{
    return FUNCTION_CALL(osPoolAllocWait)(pool_id, 0);
}

/// Allocate a memory block from a memory pool and set memory block to zero.
/// \param[in]     pool_id       memory pool ID obtain referenced with \ref osPoolCreate.
/// \return address of the allocated memory block or NULL in case of no memory available.
/// \note MUST REMAIN UNCHANGED: \b osPoolCAlloc shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(void * ,osPoolCAlloc(osPoolId pool_id))
{
    return FUNCTION_CALL(osPoolCAllocWait)(pool_id, 0);
}

/// Return an allocated memory block back to a specific memory pool.
/// \param[in]     pool_id       memory pool ID obtain referenced with \ref osPoolCreate.
/// \param[in]     block         address of the allocated memory block that is returned to the memory pool.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osPoolFree shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osPoolFree(osPoolId pool_id, void *block))
{
    os_pool_cb  *poolInfo = (os_pool_cb*)pool_id;
    uint32_t    i;
    uint32_t    interruptsSetting;

    // Check parameters
    if ((poolInfo == NULL) ||
        (block == NULL) ||
        ((uint32_t)block > ((uint32_t)poolInfo->memoryStart + poolInfo->numOfItems * poolInfo->sizeOfItem)) )
    {
        return osErrorParameter;
    }

    // Find which item this is
    for (i = 0; i < poolInfo->numOfItems; ++i)
    {
        if ((uint32_t)block == ((uint32_t)poolInfo->memoryStart + i * poolInfo->sizeOfItem))
        {
            break;
        }
    }
    if (i >= poolInfo->numOfItems)
    {
        return osErrorParameter;
    }


    // Disable interrupts and save what the previous interrupt status was.
    interruptsSetting = Platform_DisableInterrupts();

    poolInfo->availableMask |= 1 << i;

    // Re-enable interrupts according to saved value.
    Platform_EnableInterrupts(interruptsSetting);
    
    return osOK;
}

/// Delete a memory pool
/// \param[in]     pool_id       memory pool ID obtain referenced with \ref osPoolCreate.
/// \return status code that indicates the execution status of the function.
FUNCTION_SIGNATURE(osStatus , osPoolDelete(osPoolId pool_id))
{
    os_pool_cb  *poolInfo = (os_pool_cb*)pool_id;

    if (FUNCTION_CALL(osIsInterruptContext)())
        return osErrorISR;

    // Check Parameters
    if (poolInfo == NULL)
    {
        return osErrorParameter;
    }

    if (poolInfo->availableMask != ~((~0U) << poolInfo->numOfItems))
    {
        return osErrorOS;
    }

    osFreeMemory(poolInfo);

    return osOK;
}

#endif   // Memory Pool Management available


//  ==== Message Queue Management Functions ====

#if (defined (osFeature_MessageQ)  &&  (osFeature_MessageQ != 0))     // Message Queues available

struct os_messageQ_cb{
    uint8_t     totalCount;
    uint8_t     queueCount;
    uint8_t     writeIndex;
    uint8_t     readIndex;
    void *      items[];
};


FUNCTION_SIGNATURE( osMessageQId, osMessageInit( const osMessageQDef_t *queue_def, osThreadId thread_id, void *preallocatedStructure, size_t structLength ))
{
    struct os_messageQ_cb  *queue = (struct os_messageQ_cb *)preallocatedStructure;
    (void)thread_id;
    (void)structLength;

    if ( ( queue_def->item_sz > sizeof( queue->items[0] ) ) ||
        ( queue_def->queue_sz > sizeof( queue->totalCount ) * 255 ) )
        return NULL;

    queue->totalCount = ( uint8_t ) queue_def->queue_sz;
    queue->queueCount = 0;
    queue->writeIndex = 0;
    queue->readIndex = 0;

    return ( osMessageQId ) queue;
}

/// Create and Initialize a Message Queue.
/// \param[in]     queue_def     queue definition referenced with \ref osMessageQ.
/// \param[in]     thread_id     thread ID (obtained by \ref osThreadCreate or \ref osThreadGetId) or NULL.
/// \return message queue ID for reference by other functions or NULL in case of error.
/// \note MUST REMAIN UNCHANGED: \b osMessageCreate shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osMessageQId , osMessageCreate(const osMessageQDef_t *queue_def, osThreadId thread_id))
{
    osMessageQId  queue = NULL;
    size_t memAllocLength;

    if ((queue_def->item_sz > sizeof(queue->items[0])) ||
        (queue_def->queue_sz > sizeof(queue->totalCount) * 255) )
        return NULL;

    memAllocLength = sizeof( *queue ) + ( sizeof( queue->items[0] ) * queue_def->queue_sz );
    queue = ( osMessageQId ) osAllocMemory( memAllocLength );
    if (queue == NULL) return NULL;

    if ( NULL == FUNCTION_CALL( osMessageInit )( queue_def, thread_id, queue, memAllocLength ) )
    {
        osFreeMemory( queue );
        queue = NULL;
    }

    return queue;
}

/// Put a Message to a Queue.
/// \param[in]     queue_id      message queue ID obtained with \ref osMessageCreate.
/// \param[in]     ctx          message information.
/// \param[in]     millisec      timeout value or 0 in case of no time-out.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osMessagePut shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osMessagePut(osMessageQId queue_id, uint32_t ctx, uint32_t millisec))
{
    osStatus    status = osOK;
    uint32_t    interruptsSetting;

    CheckArgs(millisec);

    if (millisec != 0)
        return osErrorParameter;

    // Disable interrupts and save what the previous interrupt status was.
    interruptsSetting = Platform_DisableInterrupts();

    // Place item in queue if space is available
    if (queue_id->queueCount < queue_id->totalCount)
    {
        queue_id->items[queue_id->writeIndex++] = (void *)ctx;
        queue_id->queueCount++;

        // Bounds checking
        if (queue_id->writeIndex >= queue_id->totalCount)
            queue_id->writeIndex = 0;
    }
    else
    {
        status = osErrorNoMemory;
    }

    // Re-enable interrupts according to saved value.
    Platform_EnableInterrupts(interruptsSetting);

    return status;
}

/// Put a Message to the front of a Queue.
/// \param[in]     queue_id      message queue ID obtained with \ref osMessageCreate.
/// \param[in]     ctx          message information.
/// \param[in]     millisec      timeout value or 0 in case of no time-out.
/// \return status code that indicates the execution status of the function.
/// \note Not an original CMSIS-RTOS function.
FUNCTION_SIGNATURE(osStatus , osMessagePutFront(osMessageQId queue_id, uint32_t ctx, uint32_t millisec))
{
    osStatus    status = osOK;
    uint32_t    interruptsSetting;

    CheckArgs(millisec);

    if (millisec != 0)
        return osErrorParameter;

    // Disable interrupts and save what the previous interrupt status was.
    interruptsSetting = Platform_DisableInterrupts();

    // Place item in queue if space is available
    if (queue_id->queueCount < queue_id->totalCount)
    {
        // Move the readIndex value instead of writeIndex
        // to add this message to the front of the queue.
        if (queue_id->readIndex == 0)
            queue_id->readIndex = queue_id->totalCount - 1;
        else
            queue_id->readIndex--;

        queue_id->items[queue_id->readIndex] = (void *)ctx;
        queue_id->queueCount++;
    }
    else
    {
        status = osErrorNoMemory;
    }

    // Re-enable interrupts according to saved value.
    Platform_EnableInterrupts(interruptsSetting);

    return status;
}

/// Get a Message or Wait for a Message from a Queue.
/// \param[in]     queue_id      message queue ID obtained with \ref osMessageCreate.
/// \param[in]     millisec      timeout value or 0 in case of no time-out.
/// \return event information that includes status code.
/// \note MUST REMAIN UNCHANGED: \b osMessageGet shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osEvent , osMessageGet(osMessageQId queue_id, uint32_t millisec))
{
    osEvent message = {
        .status = osErrorOS,
        .value.v = 0,
        .def.message_id = queue_id,
    };
    uint32_t    interruptsSetting;

    CheckArgs(millisec);

    if (millisec != 0)
    {
        message.status = osErrorParameter;
        return message;
    }

    // Disable interrupts and save what the previous interrupt status was.
    interruptsSetting = Platform_DisableInterrupts();

    // Get item from queue if space is available
    if (queue_id->queueCount != 0)
    {
        message.value.p = queue_id->items[queue_id->readIndex++];
        queue_id->queueCount--;

        // Bounds checking
        if (queue_id->readIndex >= queue_id->totalCount)
            queue_id->readIndex = 0;

        message.status = osOK;
    }
    else
    {
        message.status = osErrorTimeoutResource;
    }

    // Re-enable interrupts according to saved value.
    Platform_EnableInterrupts(interruptsSetting);

    return message;
}

/// Deletes the message queue and frees any associated memory
/// \param[in]     queue_id     message queue ID obtained with \ref osMessageCreate
/// \return status code that indicates the execution status of the function.
FUNCTION_SIGNATURE(osStatus , osMessageDelete(osMessageQId queue_id))
{
    if (queue_id == NULL) return osErrorParameter;

    osFreeMemory(queue_id);

    return osOK;
}

#endif     // Message Queues available


//  ==== Mail Queue Management Functions ====

#if (defined (osFeature_MailQ)  &&  (osFeature_MailQ != 0))     // Mail Queues available
// MailQ
typedef struct
{
    osPoolId        pool;
    osMessageQId    queue;
} MailQueueData_t;

FUNCTION_SIGNATURE( osMailQId, osMailInit( const osMailQDef_t *queue_def, osThreadId thread_id, \
                      void *mailQStructure, size_t mailQLength, \
                      void *poolStructure, size_t poolLength, \
                      void *messageQStructure, size_t messageQLength ))
{
    osPoolDef_t poolDef = {
        .pool_sz = queue_def->queue_sz,
        .item_sz = queue_def->item_sz,
    };
    osMessageQDef_t queueDef = {
        .queue_sz = queue_def->queue_sz,
        .item_sz = sizeof( void* ),
    };
    MailQueueData_t *ctx = ( MailQueueData_t * ) mailQStructure;
    (void)mailQLength;

    if ( ( ctx == NULL ) || ( poolStructure == NULL ) || ( messageQStructure == NULL ) )
    {
        return NULL;
    }

    ctx->pool = FUNCTION_CALL( osPoolInit )( &poolDef, poolStructure, poolLength );
    ctx->queue = FUNCTION_CALL( osMessageInit )( &queueDef, thread_id, messageQStructure, messageQLength );

    if ( ( ctx->pool == NULL ) || ( ctx->queue == NULL ) )
    {
        return NULL;
    }
    else
    {
        return ( osMailQId ) ctx;
    }
}

/// Create and Initialize mail queue.
/// \param[in]     queue_def     reference to the mail queue definition obtain with \ref osMailQ
/// \param[in]     thread_id     thread ID (obtained by \ref osThreadCreate or \ref osThreadGetId) or NULL.
/// \return mail queue ID for reference by other functions or NULL in case of error.
/// \note MUST REMAIN UNCHANGED: \b osMailCreate shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osMailQId , osMailCreate(const osMailQDef_t *queue_def, osThreadId thread_id))
{
    (void)thread_id;

    osPoolDef_t poolDef = {
        .pool_sz = queue_def->queue_sz,
        .item_sz = queue_def->item_sz,
    };
    osMessageQDef_t queueDef = {
        .queue_sz = queue_def->queue_sz,
        .item_sz = sizeof(void*),
    };
    MailQueueData_t *ctx = NULL;


    // Allocate memory for combined ctx struct
    ctx = osAllocMemory(sizeof(*ctx));
    if (ctx == NULL) goto ErrorExit;

    // Create memory pool
    ctx->pool = FUNCTION_CALL(osPoolCreate)(&poolDef);
    if (ctx->pool == NULL) goto ErrorExit;

    // Create message queue
    ctx->queue = FUNCTION_CALL(osMessageCreate)(&queueDef, NULL);
    if (ctx->queue == NULL) goto ErrorExit;

    return (osMailQId)ctx;

ErrorExit:
    if (ctx != NULL)
    {
        if (ctx->pool != NULL) FUNCTION_CALL(osPoolDelete)(ctx->pool);
        
        osFreeMemory(ctx);
    }

    return (osMailQId)NULL;
}

/// Allocate a memory block from a mail.
/// \param[in]     queue_id      mail queue ID obtained with \ref osMailCreate.
/// \param[in]     millisec      timeout value or 0 in case of no time-out
/// \return pointer to memory block that can be filled with mail or NULL in case of error.
/// \note MUST REMAIN UNCHANGED: \b osMailAlloc shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(void * ,osMailAlloc(osMailQId queue_id, uint32_t millisec))
{
    MailQueueData_t *ctx = (MailQueueData_t *)queue_id;
    return FUNCTION_CALL(osPoolAllocWait)(ctx->pool, millisec);
}

/// Allocate a memory block from a mail and set memory block to zero.
/// \param[in]     queue_id      mail queue ID obtained with \ref osMailCreate.
/// \param[in]     millisec      timeout value or 0 in case of no time-out
/// \return pointer to memory block that can be filled with mail or NULL in case of error.
/// \note MUST REMAIN UNCHANGED: \b osMailCAlloc shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(void * ,osMailCAlloc(osMailQId queue_id, uint32_t millisec))
{
    MailQueueData_t *ctx = (MailQueueData_t *)queue_id;
    return FUNCTION_CALL(osPoolCAllocWait)(ctx->pool, millisec);
}

/// Put a mail to a queue.
/// \param[in]     queue_id      mail queue ID obtained with \ref osMailCreate.
/// \param[in]     mail          memory block previously allocated with \ref osMailAlloc or \ref osMailCAlloc.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osMailPut shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osMailPut(osMailQId queue_id, void *mail))
{
    MailQueueData_t *ctx = (MailQueueData_t *)queue_id;
    return FUNCTION_CALL(osMessagePut)(ctx->queue, (uint32_t)mail, 0);
}

/// Put a mail to the front of a queue.
/// \param[in]     queue_id      mail queue ID obtained with \ref osMailCreate.
/// \param[in]     mail          memory block previously allocated with \ref osMailAlloc or \ref osMailCAlloc.
/// \return status code that indicates the execution status of the function.
/// \note Not an original CMSIS-RTOS function
FUNCTION_SIGNATURE(osStatus , osMailPutFront(osMailQId queue_id, void *mail))
{
    MailQueueData_t *ctx = (MailQueueData_t *)queue_id;
    return FUNCTION_CALL(osMessagePutFront)(ctx->queue, (uint32_t)mail, 0);
}

/// Get a mail from a queue.
/// \param[in]     queue_id      mail queue ID obtained with \ref osMailCreate.
/// \param[in]     millisec      timeout value or 0 in case of no time-out
/// \return event that contains mail information or error code.
/// \note MUST REMAIN UNCHANGED: \b osMailGet shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osEvent , osMailGet(osMailQId queue_id, uint32_t millisec))
{
    MailQueueData_t *ctx = (MailQueueData_t *)queue_id;
    return FUNCTION_CALL(osMessageGet)(ctx->queue, millisec);
}

/// Free a memory block from a mail.
/// \param[in]     queue_id      mail queue ID obtained with \ref osMailCreate.
/// \param[in]     mail          pointer to the memory block that was obtained with \ref osMailGet.
/// \return status code that indicates the execution status of the function.
/// \note MUST REMAIN UNCHANGED: \b osMailFree shall be consistent in every CMSIS-RTOS.
FUNCTION_SIGNATURE(osStatus , osMailFree(osMailQId queue_id, void *mail))
{
    MailQueueData_t *ctx = (MailQueueData_t *)queue_id;
    return FUNCTION_CALL(osPoolFree)(ctx->pool, mail);
}

/// Delete a Mail Queue object
/// \param[in]     queue_id     mail queue ID to delete
/// \return status code to indicate success or failure
FUNCTION_SIGNATURE(osStatus , osMailDelete(osMailQId queue_id))
{
    osStatus status;
    osEvent Event;
    MailQueueData_t *ctx = (MailQueueData_t*)queue_id;

    if (ctx == NULL) return osErrorParameter;

    // Empty queue before trying to delete it
    for (;;)
    {
        Event = FUNCTION_CALL(osMailGet)(queue_id, 0);
        if (Event.status == osOK)
        {
            FUNCTION_CALL(osMailFree)(queue_id, Event.value.p);
        }
        else
        {
            break;
        }
    }

    // Delete message queue
    status = FUNCTION_CALL(osMessageDelete)(ctx->queue);
    if (status != osOK) return status;

    // Delete memory pool
    status = FUNCTION_CALL(osPoolDelete)(ctx->pool);
    if (status != osOK) return status;

    // Allocate memory for combined ctx struct
    osFreeMemory(ctx);

    return osOK;
}

#endif  // Mail Queues available

/// Determine if currently in an interrupt ctx.
/// \return TRUE if in an interrupt routine. FALSE if executing user code.
/// \note Not an original CMSIS-RTOS function
FUNCTION_SIGNATURE(bool , osIsInterruptContext(void))
{
    return (bool)Platform_InIsrContext();
}

/// Allocate memory from the system.
/// This can be a passthrough or can be used to profile memory usage.
/// \param[in]     size     Amount of memory to allocate
/// \return pointer to allocated memory, or NULL if failed
#if ALLOC_ONLY_STYLE_HEAP == 1
extern uint32_t __HEAP_START;   // Typically created by linker
extern uint32_t __HEAP_END;     // Typically created by linker
uint32_t heap_next = 0;
#else
#include <stdlib.h>
#endif
FUNCTION_SIGNATURE(void * , osAllocMemory(size_t size))
{
#if ALLOC_ONLY_STYLE_HEAP == 1

    void * ptr;
    if (heap_next == 0)
    {
        // Initialize heap pointer
        heap_next = (uint32_t)&__HEAP_START;
    }

    // Pad size, if necessary, to make sure allocated memory is
	// a multiple of 4-bytes
	size += ((size % 4) == 0) ? 0 : 4 - (size % 4);
	
    if (((uint32_t)(&__HEAP_END) - heap_next) < size)
    {
        return NULL;
    }

    ptr = (void*)heap_next;
    heap_next += size;

    return ptr;
#else
    //return pvPortMalloc(size);
    return malloc(size);
#endif
}

/// Free allocated memory from system.
/// This can be a passthrough or can be used to profile memory usage.
/// \param[in]     ptr      Pointer to previously allocated memory
FUNCTION_SIGNATURE(void , osFreeMemory(void * ptr))
{
#if ALLOC_ONLY_STYLE_HEAP == 1
#else
    //vPortFree(ptr);
    free(ptr);
#endif
}

/// Gets the number of bytes allocated to this point
/// This is purely for debug use
/// \return Amount of allocated memory
FUNCTION_SIGNATURE(size_t , osGetAllocatedMemorySize(void))
{
    return 0; //Not implemented
}
