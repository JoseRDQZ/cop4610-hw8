/*
 * ===============================================================================
 * HOMEWORK-8: FIFO AND SECOND CHANCE PAGE REPLACEMENT ALGORITHMS
 * Student Implementation Template
 *
 * REQUIREMENTS:
 * - FIFO algorithm using victim pointer (circular queue)
 * - Second Chance (Clock) algorithm with reference bits
 * - Exact output format matching expected outputs
 */

#include "page_replacement.h"

/* ======================================================================================== */
/* FIFO PAGE REPLACEMENT ALGORITHM                                                          */
/* ======================================================================================== */

void fifo(int pages[], int n, int frames) {
    int frame[MAX_FRAMES];
    int k = 0;                                         // victim pointer
    int page_faults = 0;
    char page_fault_occurrence[MAX_PAGES] = {0};

    /* Initialize frames to empty (-1) */
    for (int j = 0; j < frames; j++) {
        frame[j] = -1;
    }

    printf("FIFO Page Replacement Algorithm\n");
    printf("-------------------------------\n");

    for (int i = 0; i < n; i++) {
        int page = pages[i];
        int hit = 0;

        /* Check if page is already in a frame */
        for (int j = 0; j < frames; j++) {
            if (frame[j] == page) {
                hit = 1;
                break;
            }
        }

        if (!hit) {
            /* Page fault: replace at victim frame */
            frame[k] = page;
            k = (k + 1) % frames;      /* advance victim pointer circularly */
            page_faults++;
            page_fault_occurrence[i] = 'Y';

            printf("Page %d loaded. Page fault occurred. ", page);
            display_frames(frame, frames);
        } else {
            /* Page hit */
            page_fault_occurrence[i] = 'N';

            printf("Page %d already in memory. No page fault. ", page);
            display_frames(frame, frames);
        }
    }

    /* ---------- Summary ---------- */
    printf("\nFIFO Summary\n");
    printf("==============\n");

    printf("Reference String: ");
    for (int i = 0; i < n; i++) {
        printf("%d", pages[i]);
        if (i < n - 1) {
            printf(" ");
        }
    }

    printf("\nPage Faults:      ");
    for (int i = 0; i < n; i++) {
        char c = page_fault_occurrence[i] ? page_fault_occurrence[i] : 'N';
        printf("%c", c);
        if (i < n - 1) {
            printf(" ");
        }
    }

    printf("\nTotal Page Faults: %d\n", page_faults);
    printf("Hit Ratio (Number_of_Page_Hits / Total_Number_of_Pages): %.2f%%\n",
           100.0 * (n - page_faults) / n);
}


/* ======================================================================================== */
/* SECOND CHANCE (CLOCK) PAGE REPLACEMENT                                                   */
/* ======================================================================================== */

void second_chance(int pages[], int n, int frames) {
    int frame[MAX_FRAMES];
    int ref[MAX_FRAMES] = {0};                         /* reference bits */
    int k = 0;                                         /* clock hand / victim pointer */
    int page_faults = 0;
    char page_fault_occurrence[MAX_PAGES] = {0};

    /* Initialize frames and reference bits */
    for (int j = 0; j < frames; j++) {
        frame[j] = -1;
        ref[j] = 0;
    }

    printf("Second Chance (Clock) Page Replacement Algorithm\n");
    printf("----------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        int page = pages[i];
        int hit_index = -1;

        /* Check if page already in a frame (hit) */
        for (int j = 0; j < frames; j++) {
            if (frame[j] == page) {
                hit_index = j;
                break;
            }
        }

        if (hit_index != -1) {
            /* Page hit: set reference bit */
            ref[hit_index] = 1;
            page_fault_occurrence[i] = 'N';

            printf("Page %d already in memory. Reference bit set. ", page);
            display_frames(frame, frames);
        } else {
            /* Page fault */
            int empty_index = -1;

            /* First, look for an empty frame */
            for (int j = 0; j < frames; j++) {
                if (frame[j] == -1) {
                    empty_index = j;
                    break;
                }
            }

            if (empty_index != -1) {
                /* Empty frame available: load page here */
                frame[empty_index] = page;
                ref[empty_index] = 1;
                page_faults++;
                page_fault_occurrence[i] = 'Y';

                printf("Page %d loaded into empty frame. ", page);
                display_frames(frame, frames);
            } else {
                /* All frames full: perform Second Chance scan */
                while (ref[k] == 1) {
                    ref[k] = 0;                 /* give second chance */
                    k = (k + 1) % frames;       /* advance clock hand */
                }

                /* Found a frame with reference bit 0: replace this frame */
                frame[k] = page;
                ref[k] = 1;
                page_faults++;
                page_fault_occurrence[i] = 'Y';

                printf("Page %d replaces page with reference bit 0. ", page);
                display_frames(frame, frames);

                k = (k + 1) % frames;          /* advance clock hand after replacement */
            }
        }
    }

    /* ---------- Summary ---------- */
    printf("\nSecond Chance Summary\n");
    printf("======================\n");

    printf("Reference String: ");
    for (int i = 0; i < n; i++) {
        printf("%d", pages[i]);
        if (i < n - 1) {
            printf(" ");
        }
    }

    printf("\nPage Faults:      ");
    for (int i = 0; i < n; i++) {
        char c = page_fault_occurrence[i] ? page_fault_occurrence[i] : 'N';
        printf("%c", c);
        if (i < n - 1) {
            printf(" ");
        }
    }

    printf("\nTotal Page Faults: %d\n", page_faults);
    printf("Hit Ratio (Number_of_Page_Hits / Total_Number_of_Pages): %.2f%%\n",
           100.0 * (n - page_faults) / n);
}


/* ======================================================================================== */
/* REQUIRED STUBS FOR LRU AND OPTIMAL (DRIVER NEEDS THEM — HW8 DOES NOT GRADE THEM)        */
/* ======================================================================================== */

void lru(int pages[], int n, int frames) {
    (void)pages;
    (void)n;
    (void)frames;
    printf("\nLRU algorithm is not implemented in this homework.\n");
}

void optimal(int pages[], int n, int frames) {
    (void)pages;
    (void)n;
    (void)frames;
    printf("\nOptimal algorithm is not implemented in this homework.\n");
}


/* ======================================================================================== */
/* END OF FILE                                                                              */
/* ======================================================================================== */

