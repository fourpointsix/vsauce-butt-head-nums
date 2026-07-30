#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdint.h>
#include <time.h>


// Inspired by VSauce's short
// https://www.youtube.com/shorts/y-TQq6sQ4Z0

// Hint: All butt head numbers under maxint are 6 digits long.

uint64_t numsTested = 0;
uint64_t numsFound = 0;
uint64_t loops = 0;

static inline int evaluateResult(uint64_t num, uint64_t buttHeadNum)
{
//    printf("Testing %lu,%lu\n", num, buttHeadNum);
    if (buttHeadNum == (num * 3))
    {
        printf("Butt head tripler! %lu -> %lu\n", num, buttHeadNum);
        numsFound++;
    }

    if (buttHeadNum == (num * 4))
    {
        printf("Butt head quadroupler! %lu -> %lu\n", num, buttHeadNum);
        numsFound++;
    }

    if (buttHeadNum == (num * 5))
    {
        printf("Butt head quintoupler! %lu -> %lu\n", num, buttHeadNum);
        numsFound++;
    }

    if (buttHeadNum == (num * 6))
    {
        printf("Butt head sextoupler! %lu -> %lu\n", num, buttHeadNum);
        numsFound++;
    }

    if (buttHeadNum == (num * 7))
    {
        printf("Butt head septoupler! %lu -> %lu\n", num, buttHeadNum);
        numsFound++;
    }

    if (buttHeadNum == (num * 8))
    {
        printf("Butt head octoupler! %lu -> %lu\n", num, buttHeadNum);
        numsFound++;
    }

    if (buttHeadNum == (num * 9))
    {
        printf("Butt head nonupler! %lu -> %lu\n", num, buttHeadNum);
        numsFound++;
    }
}

void testMultiplierRange(uint64_t multiplier)
{
    uint64_t numFrom = multiplier;
    uint64_t numTo = (multiplier * 10) - 1;

    // Go by tens through the core numbers, testing the moving digits around it.
    // The core is the part of the number that doesn't move.
    for (uint64_t buttHeadcore = (numFrom / 10); buttHeadcore <= numTo; buttHeadcore++)
    {
        uint64_t core = (buttHeadcore * 10);
        for (uint64_t movingDigit = 1; movingDigit <= 9; movingDigit++)
        {
            uint64_t num = core + movingDigit;
            uint64_t buttHeadNum = buttHeadcore + (movingDigit * multiplier);

            evaluateResult(num, buttHeadNum);
            loops++;
        }
    }

    numsTested += (numTo - numFrom + 1);
}

void optimized()
{
    uint64_t multiplierFrom = 10;
    uint64_t multiplierTo = 100000;

    for (uint64_t multiplier = multiplierFrom; multiplier <= multiplierTo; multiplier *= 10)
    {
        uint64_t numFrom = multiplier;
        uint64_t numTo = (multiplier * 10) - 1;

        // Go by tens through the core numbers, testing the moving digits around it.
        // The core is the part of the number that doesn't move.
        for (uint64_t buttHeadcore = (multiplier / 10); buttHeadcore < multiplier; buttHeadcore++)
        {
            uint64_t core = (buttHeadcore * 10);
            for (uint64_t movingDigit = 1; movingDigit <= 9; movingDigit++)
            {
                uint64_t num = core + movingDigit;
                uint64_t buttHeadNum = buttHeadcore + (movingDigit * multiplier);

                evaluateResult(num, buttHeadNum);
                loops++;
            }
        }

        numsTested += (numTo - numFrom + 1);
    }
}

void simple()
{
    uint64_t numFrom = 10;
    uint64_t numTo = 999999;

    for (uint64_t num = numFrom; num <= numTo; num++)
    {
        uint64_t movingDigit = num % 10;
        uint64_t buttHeadNum = num / 10;

        for (uint64_t multiplier = 10; multiplier < 1000000000; multiplier *= 10)
        {
            if (buttHeadNum < multiplier)
            {
                buttHeadNum = buttHeadNum + (movingDigit * multiplier);
                break;
            }
            loops++;
        }

        evaluateResult(num, buttHeadNum);
    }

    numsTested += (numTo - numFrom + 1);
}

int main()
{
    {
        struct timespec startTime;
        struct timespec endTime;

        printf("Simple\n===========\n");

        if (clock_gettime(CLOCK_MONOTONIC, &startTime) == -1) {
            perror("clock_gettime");
            return 1;
        }

        numsTested = 0;
        numsFound = 0;
        loops = 0;

        simple();

        if (clock_gettime(CLOCK_MONOTONIC, &endTime) == -1) {
            perror("clock_gettime");
            return 1;
        }

        printf("\nDone!\n\n");

        long long elapsed_ns = (endTime.tv_sec - startTime.tv_sec) * 1000000000LL + (endTime.tv_nsec - startTime.tv_nsec);
        double elapsed_ns_dbl = (double)elapsed_ns;
        double elapsed_ms = elapsed_ns_dbl / 1000000.0;

        printf("Numbers tested: %lu\n", numsTested);
        printf("Numbers found: %lu\n", numsFound);
        printf("\n");
        printf("Elapsed time: %lld ns (%.3f ms)\n", elapsed_ns, elapsed_ms);
        printf("Speed: %.2f ns/number\n", elapsed_ns_dbl / (double)numsTested);
        printf("Loops: %lu\n", loops);
    }
    {
        struct timespec startTime;
        struct timespec endTime;

        printf("Optimized\n===========\n");

        if (clock_gettime(CLOCK_MONOTONIC, &startTime) == -1) {
            perror("clock_gettime");
            return 1;
        }

        numsTested = 0;
        numsFound = 0;
        loops = 0;

        optimized();

        if (clock_gettime(CLOCK_MONOTONIC, &endTime) == -1) {
            perror("clock_gettime");
            return 1;
        }

        printf("\nDone!\n\n");

        long long elapsed_ns = (endTime.tv_sec - startTime.tv_sec) * 1000000000LL + (endTime.tv_nsec - startTime.tv_nsec);
        double elapsed_ns_dbl = (double)elapsed_ns;
        double elapsed_ms = elapsed_ns_dbl / 1000000.0;

        printf("Numbers tested: %lu\n", numsTested);
        printf("Numbers found: %lu\n", numsFound);
        printf("\n");
        printf("Elapsed time: %lld ns (%.3f ms)\n", elapsed_ns, elapsed_ms);
        printf("Speed: %.2f ns/number\n", elapsed_ns_dbl / (double)numsTested);
        printf("Loops: %lu\n", loops);
   }

    return 0;
}