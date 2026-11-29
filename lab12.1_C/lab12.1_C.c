#include <stdio.h>
#include "lab12.1C.h"

int main()
{
    char inputFilename[100];
    char outputFilename[100];
    int count;

    printf("Enter input file name: ");
    scanf_s("%99s", inputFilename, (unsigned)sizeof(inputFilename));

    printf("Enter output file name: ");
    scanf_s("%99s", outputFilename, (unsigned)sizeof(outputFilename));

    printf("Number of numbers: ");
    scanf_s("%d", &count);

    if (count <= 0)
    {
        printf("The number of numbers must be positive!\n");
        return 1;
    }

    if (!CreateBinaryFile(inputFilename, count))
        return 1;

    if (!CalculateAverages(inputFilename, outputFilename))
        return 1;

    printf("\nCounting results:\n");
    PrintBinaryFile(outputFilename);

    return 0;
}