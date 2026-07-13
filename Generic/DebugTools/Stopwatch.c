#include <string.h>

#include "Stopwatch.h"
#include "CRQ_TimestampApi.h"

Stopwatch_t * Stopwatch_Init(uint8_t *byteBuffer, size_t numOfBytes)
{
    Stopwatch_t *ctx = NULL;
    
    if ((byteBuffer != NULL) && (numOfBytes >= sizeof(Stopwatch_t)))
    {
        ctx = (Stopwatch_t*)byteBuffer;

        memset(byteBuffer, 0, numOfBytes);
        ctx->numOfStopwatches = (numOfBytes - sizeof(Stopwatch_t)) / sizeof(TimeData_t) + 1;
    }

    return ctx;
}

void Stopwatch_Reset(Stopwatch_t *ctx)
{
    if (ctx != NULL)
    {
        memset(&ctx->stopwatches[0], 0, sizeof(ctx->stopwatches[0]) * ctx->numOfStopwatches);
    }
}

uint32_t Stopwatch_GetStartTime(Stopwatch_t *ctx, size_t index)
{
    if ((ctx != NULL) && (index < ctx->numOfStopwatches))
    {
        return ctx->stopwatches[index].startTimestampUs;
    }
    else
    {
        return 0;
    }
}

uint32_t Stopwatch_GetElapsedTime(Stopwatch_t *ctx, size_t index)
{
    if ((ctx != NULL) && (index < ctx->numOfStopwatches))
    {
        return ctx->stopwatches[index].elapsedTimeUs;
    }
    else
    {
        return 0;
    }
}

void Stopwatch_Start(Stopwatch_t *ctx, size_t index)
{
    if ((ctx != NULL) && (index < ctx->numOfStopwatches))
    {
        ctx->stopwatches[index].startTimestampUs = Cirque_GetTimestampUs();
    }
}

void Stopwatch_Stop(Stopwatch_t *ctx, size_t index)
{
    if ((ctx != NULL) && (index < ctx->numOfStopwatches))
    {
        ctx->stopwatches[index].elapsedTimeUs += Cirque_GetTimestampUs() - ctx->stopwatches[index].startTimestampUs;
    }
}

void Stopwatch_Clear(Stopwatch_t *ctx, size_t index)
{
    if ((ctx != NULL) && (index < ctx->numOfStopwatches))
    {
        ctx->stopwatches[index].elapsedTimeUs = 0;
    }
}

size_t Stopwatch_GetMaxSupported(Stopwatch_t *ctx)
{
    if (ctx != NULL)
    {
        return ctx->numOfStopwatches;
    }
    else
    {
        return 0;
    }
}


static Stopwatch_t *DefaultStopwatch = NULL;

void Stopwatch_SetDefault(Stopwatch_t *ctx) { DefaultStopwatch = ctx; }
void Stopwatch_Default_Reset() { Stopwatch_Reset(DefaultStopwatch); }
uint32_t Stopwatch_Default_GetElapsedTime(size_t index) { return Stopwatch_GetElapsedTime(DefaultStopwatch, index); }
void Stopwatch_Default_Start(size_t index) { Stopwatch_Start(DefaultStopwatch, index); }
void Stopwatch_Default_Stop(size_t index) { Stopwatch_Stop(DefaultStopwatch, index); }
void Stopwatch_Default_Clear(size_t index) { Stopwatch_Clear(DefaultStopwatch, index); }
size_t Stopwatch_Default_GetMaxSupported(void) { return Stopwatch_GetMaxSupported(DefaultStopwatch); }
