#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <time.h>

// Inspired by VSauce's short
// https://www.youtube.com/shorts/y-TQq6sQ4Z0

// Hint: All butt head numbers under maxint are 6 digits long.

int numsTested = 0;
int numsFound = 0;
long long loops = 0;

int evaluateResult(int num, int buttHeadNum)
{
    if (buttHeadNum == (num * 3))
    {
        printf("Butt head tripler! %d -> %d\n", num, buttHeadNum);
        numsFound++;
    }

    if (buttHeadNum == (num * 4))
    {
        printf("Butt head quadroupler! %d -> %d\n", num, buttHeadNum);
        numsFound++;
    }

    if (buttHeadNum == (num * 5))
    {
        printf("Butt head quintoupler! %d -> %d\n", num, buttHeadNum);
        numsFound++;
    }

    if (buttHeadNum == (num * 6))
    {
        printf("Butt head sextoupler! %d -> %d\n", num, buttHeadNum);
        numsFound++;
    }

    if (buttHeadNum == (num * 7))
    {
        printf("Butt head septoupler! %d -> %d\n", num, buttHeadNum);
        numsFound++;
    }

    if (buttHeadNum == (num * 8))
    {
        printf("Butt head octoupler! %d -> %d\n", num, buttHeadNum);
        numsFound++;
    }

    if (buttHeadNum == (num * 9))
    {
        printf("Butt head nonupler! %d -> %d\n", num, buttHeadNum);
        numsFound++;
    }
}

int testMultiplierRange(int multiplier)
{
    int numFrom = multiplier;
    int numTo = (multiplier * 10) - 1;

    // Go by tens through the core numbers, testing the moving digits around it.
    // The core is the part of the number that doesn't move.
    for (int buttHeadcore = (numFrom / 10); buttHeadcore <= numTo; buttHeadcore++)
    {
        int core = (buttHeadcore * 10);
        for (int movingDigit = 1; movingDigit <= 9; movingDigit++)
        {
            int num = core + movingDigit;
            int buttHeadNum = buttHeadcore + (movingDigit * multiplier);

            evaluateResult(num, buttHeadNum);
            loops++;
        }
        loops++;
    }

    numsTested += (numTo - numFrom + 1);
}

void optimized()
{
    for (int multiplier = 10; multiplier <= 100000; multiplier *= 10)
    {
        int numFrom = multiplier;
        int numTo = (multiplier * 10) - 1;

        // Go by tens through the core numbers, testing the moving digits around it.
        // The core is the part of the number that doesn't move.
        for (int buttHeadcore = (numFrom / 10); buttHeadcore <= (numTo / 10); buttHeadcore++)
        {
            int core = (buttHeadcore * 10);
            for (int movingDigit = 1; movingDigit <= 9; movingDigit++)
            {
                int num = core + movingDigit;
                int buttHeadNum = buttHeadcore + (movingDigit * multiplier);

                evaluateResult(num, buttHeadNum);
                loops++;
            }
            loops++;
        }

        numsTested += (numTo - numFrom + 1);
        loops++;
    }
}

void simple()
{
    int numFrom = 10;
    int numTo = 999999;

    for (int num = numFrom; num <= numTo; num++)
    {
        int movingDigit = num % 10;
        int buttHeadNum = num / 10;

        for (int multiplier = 10; multiplier < 1000000000; multiplier *= 10)
        {
            if (buttHeadNum < multiplier)
            {
                buttHeadNum = buttHeadNum + (movingDigit * multiplier);
                break;
            }
            loops++;
        }

        evaluateResult(num, buttHeadNum);
        loops++;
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

        printf("Numbers tested: %d\n", numsTested);
        printf("Numbers found: %d\n", numsFound);
        printf("\n");
        printf("Elapsed time: %lld ns (%.3f ms)\n", elapsed_ns, elapsed_ms);
        printf("Speed: %.2f ns/number\n", elapsed_ns_dbl / (double)numsTested);
        printf("Loops: %lld\n", loops);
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

        printf("Numbers tested: %d\n", numsTested);
        printf("Numbers found: %d\n", numsFound);
        printf("\n");
        printf("Elapsed time: %lld ns (%.3f ms)\n", elapsed_ns, elapsed_ms);
        printf("Speed: %.2f ns/number\n", elapsed_ns_dbl / (double)numsTested);
        printf("Loops: %lld\n", loops);
   }

    return 0;
}