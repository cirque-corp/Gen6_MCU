/** @file */ 
 
/* A file for helping to statically allocate and init structures provided by CMSIS OS */
  
 #ifdef __cplusplus
extern "C" {
#endif

#ifndef __CMSIS_OS_STATIC_ALLOC_HELPER_H_INCL__
/** @cond GUARD_MACRO */
#define __CMSIS_OS_STATIC_ALLOC_HELPER_H_INCL__ /**< Guard macro */
/** @endcond */

/** A macro used to translate a number of bytes into the number of void* to contain them. */
#define ALIGNED_VOID_POINTER_COUNT(x) ((x) / sizeof(void*) + (((x) % sizeof(void*) == 0) ? 0 : 1))

//  ==== Kernel Control Functions ====
//  ==== Thread Management ====
//  ==== Generic Wait Functions ====
//  ==== Timer Management Functions ====
//  ==== Signal Management ====
//  ==== Mutex Management ====
//  ==== Semaphore Management Functions ====
//  ==== Memory Pool Management Functions ====
 
#if (defined (osFeature_Pool)  &&  (osFeature_Pool != 0))  // Memory Pool Management available

#if (FREE_RTOS == 1)

#define POOL_STRUCT_SIZE 24

#define osPoolStaticAlloc_NeedInit(name, number, size) \
void * name[ ALIGNED_VOID_POINTER_COUNT(POOL_STRUCT_SIZE) + number * ALIGNED_VOID_POINTER_COUNT(size) ];

#else // NO_RTOS
/// Definition of internal structure for memory pool.
/// \note This is duplicated here in order to support the \ref osPoolStaticAlloc macro
typedef struct os_pool_static_alloc
{
    uint32_t        numOfItems;     ///< Total number of memory pools tracked
    uint32_t        sizeOfItem;     ///< Size, in bytes, of each individual memory pool
    uint32_t        availableMask;  ///< A 1 bit represents an available pool. 32 pool max
    void            *memoryStart;   ///< Address to the first memory pool in the array
} os_pool_static_alloc;

/// \brief Static allocation of memory pool
/// \note This is a custom modification
#define osPoolStaticAlloc(name, number, size) \
uint8_t name##_staticallyAllocatedMemory[ (number) * (size) ];	\
os_pool_static_alloc osPoolStaticallyAllocated_##name = {	\
		.numOfItems = (number),	\
		.sizeOfItem = (size),		\
		.availableMask = (~(~0UL << (number))),	\
		.memoryStart = &name##_staticallyAllocatedMemory[0],	\
};	\
osPoolId name = (osPoolId) &osPoolStaticallyAllocated_##name;


#define osPoolStaticAlloc_NeedInit(name, number, size) \
void * name[ ALIGNED_VOID_POINTER_COUNT(sizeof(os_pool_static_alloc)) + (number) * ALIGNED_VOID_POINTER_COUNT((size)) ];

#endif // RTOS select

/// Initialize pre-allocated structure and return as osPoolId.
/// \param[in]     pool_def      memory pool definition referenced with \ref osPool.
/// \param[in]     preallocatedStructure      pre-allocated structure for use.
/// \param[in]     structLength      The length of the pre-allocated structure.
/// \return memory pool ID for reference by other functions or NULL in case of error.
/// \note This is a custom add-on to the CMSIS-OS API for statically allocated data structures.
osPoolId osPoolInit( const osPoolDef_t *pool_def, void *preallocatedStructure, size_t structLength );

#endif   // Memory Pool Management available
 
 
//  ==== Message Queue Management Functions ====
 
#if (defined (osFeature_MessageQ)  &&  (osFeature_MessageQ != 0))     // Message Queues available

#if (FREE_RTOS == 1)
#define QUEUE_STRUCT_SIZE (21*4)

#define osMessageQStaticAlloc(name, number, size) \
void * name[ ALIGNED_VOID_POINTER_COUNT(QUEUE_STRUCT_SIZE) + number * ALIGNED_VOID_POINTER_COUNT(size) ];

#else // NO_RTOS

/// \brief Static allocation of memory pool
/// \note This is a custom modification
#define osMessageQStaticAlloc(name, number, size) \
void * name[ 1 + number ];

#endif // RTOS select

/// Initialize a Message Queue.
/// \param[in]     queue_def     queue definition referenced with \ref osMessageQ.
/// \param[in]     thread_id     thread ID (obtained by \ref osThreadCreate or \ref osThreadGetId) or NULL.
/// \param[in]     preallocatedStructure      pre-allocated structure for use.
/// \param[in]     structLength      The length of the pre-allocated structure.
/// \return message queue ID for reference by other functions or NULL in case of error.
/// \note This is a custom add-on to the CMSIS-OS API for statically allocated data structures.
osMessageQId osMessageInit( const osMessageQDef_t *queue_def, osThreadId thread_id, void *preallocatedStructure, size_t structLength );
 
#endif     // Message Queues available
 
 
//  ==== Mail Queue Management Functions ====
 
#if (defined (osFeature_MailQ)  &&  (osFeature_MailQ != 0))     // Mail Queues available

#if (FREE_RTOS == 1)

#define osMailQStaticAlloc(name, number, size) \
osPoolStaticAlloc_NeedInit(name##_pool, number, size) \
osMessageQStaticAlloc(name##_message, number, sizeof(void*)) \
void * name[ 2 ];

#else // NO_RTOS

/// \brief Static allocation of memory pool
/// \note This is a custom modification
#define osMailQStaticAlloc(name, number, size) \
osPoolStaticAlloc_NeedInit(name##_pool, (number), (size)) \
osMessageQStaticAlloc(name##_message, (number), sizeof(void*)) \
void * name[ 2 ];

#endif // RTOS select


#define osMailQ_GetPool( name ) name##_pool
#define osMailQ_GetMessage( name ) name##_message

/// Initialize a Message Queue.
/// \param[in]     queue_def     reference to the mail queue definition obtain with \ref osMailQ
/// \param[in]     thread_id     thread ID (obtained by \ref osThreadCreate or \ref osThreadGetId) or NULL.
/// \param[in]     mailQStructure      pre-allocated structure for use.
/// \param[in]     mailQLength      The length of the pre-allocated structure.
/// \param[in]     poolStructure      pre-allocated structure for use.
/// \param[in]     poolLength      The length of the pre-allocated structure.
/// \param[in]     messageQStructure      pre-allocated structure for use.
/// \param[in]     messageQLength      The length of the pre-allocated structure.
/// \return mail queue ID for reference by other functions or NULL in case of error.
/// \note This is a custom add-on to the CMSIS-OS API for statically allocated data structures.
osMailQId osMailInit( const osMailQDef_t *queue_def, osThreadId thread_id,
                      void *mailQStructure, size_t mailQLength,
                      void *poolStructure, size_t poolLength,
                      void *messageQStructure, size_t messageQLength );
 
#endif  // Mail Queues available

#endif // __CMSIS_OS_STATIC_ALLOC_HELPER_H_INCL__



#ifdef __cplusplus
}
#endif
