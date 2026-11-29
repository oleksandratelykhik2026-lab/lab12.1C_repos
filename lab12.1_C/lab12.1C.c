#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "lab12.1C.h"

int CreateBinaryFile(const char* filename, int count)
{
    FILE* file = fopen(filename, "wb");

    if (file == NULL)
    {
        printf("Error creating file!\n");
        return 0;
    }

    double number;

    for (int i = 0; i < count; i++)
    {
        printf("Enter number %d: ", i + 1);

        if (scanf_s("%lf", &number) != 1)
        {
            printf("Error entering number!\n");
            fclose(file);
            return 0;
        }

        if (fwrite(&number, sizeof(double), 1, file) != 1)
        {
            printf("Error writing to file!\n");
            fclose(file);
            return 0;
        }
    }

    fclose(file);
    return 1;
}

int CalculateAverages(const char* inputFilename, const char* outputFilename)
{
    FILE* inputFile = fopen(inputFilename, "rb");

    if (inputFile == NULL)
    {
        printf("Error opening input file!\n");
        return 0;
    }

    double number;
    double min, max, sum = 0;
    int count = 0;

    while (fread(&number, sizeof(double), 1, inputFile) == 1)
    {
        if (count == 0)
            min = max = number;
        else
        {
            if (number < min)
                min = number;

            if (number > max)
                max = number;
        }

        sum += number;
        count++;
    }

    if (ferror(inputFile))
    {
        printf("Error reading input file!\n");
        fclose(inputFile);
        return 0;
    }

    fclose(inputFile);

    if (count == 0)
    {
        printf("File does not contain any numbers!\n");
        return 0;
    }

    double averageMinMax = (min + max) / 2.0;
    double averageAll = sum / count;

    FILE* outputFile = fopen(outputFilename, "wb");

    if (outputFile == NULL)
    {
        printf("Error creating output file!\n");
        return 0;
    }

    if (fwrite(&averageMinMax, sizeof(double), 1, outputFile) != 1 ||
        fwrite(&averageAll, sizeof(double), 1, outputFile) != 1)
    {
        printf("Error writing results!\n");
        fclose(outputFile);
        return 0;
    }

    fclose(outputFile);
    return 1;
}

int PrintBinaryFile(const char* filename)
{
    FILE* file = fopen(filename, "rb");

    if (file == NULL)
    {
        printf("Error opening file!\n");
        return 0;
    }

    double number;
    int count = 0;

    printf("Content of the file:\n");

    while (fread(&number, sizeof(double), 1, file) == 1)
    {
        printf("%.2f\n", number);
        count++;
    }

    if (ferror(file))
    {
        printf("Error reading file!\n");
        fclose(file);
        return 0;
    }

    fclose(file);

    if (count == 0)
    {
        printf("File is empty!\n");
        return 0;
    }

    return 1;
}
