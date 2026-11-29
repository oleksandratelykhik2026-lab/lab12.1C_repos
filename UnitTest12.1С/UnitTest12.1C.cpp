
#include "pch.h"
#include "CppUnitTest.h"
#include "../lab12.1_C/lab12.1C.h"
#include <cstdio>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest121C
{
    TEST_CLASS(BinaryFileTests)
    {
    public:
        TEST_METHOD(TestCalculateAverages)
        {
            const char* input = "test_input.bin";
            const char* output = "test_output.bin";

            FILE* file = nullptr;
            fopen_s(&file, input, "wb");

            double numbers[] = { 2, 4, 6, 8, 10 };
            fwrite(numbers, sizeof(double), 5, file);
            fclose(file);

            Assert::AreEqual(1, CalculateAverages(input, output));

            fopen_s(&file, output, "rb");

            double first, second;
            fread(&first, sizeof(double), 1, file);
            fread(&second, sizeof(double), 1, file);
            fclose(file);

            Assert::AreEqual(6.0, first, 0.001);
            Assert::AreEqual(6.0, second, 0.001);

            remove(input);
            remove(output);
        }

        TEST_METHOD(TestCalculateAveragesEmptyFile)
        {
            const char* input = "empty.bin";
            const char* output = "empty_output.bin";

            FILE* file = nullptr;
            fopen_s(&file, input, "wb");
            fclose(file);

            Assert::AreEqual(0, CalculateAverages(input, output));

            remove(input);
        }

        TEST_METHOD(TestPrintBinaryFile)
        {
            const char* filename = "test_print.bin";

            FILE* file = nullptr;
            fopen_s(&file, filename, "wb");

            double numbers[] = { 3, 7, 11 };
            fwrite(numbers, sizeof(double), 3, file);
            fclose(file);

            Assert::AreEqual(1, PrintBinaryFile(filename));

            remove(filename);
        }
    };
}
