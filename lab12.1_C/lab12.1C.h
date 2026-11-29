#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#ifdef __cplusplus
extern "C" {
#endif

	int CreateBinaryFile(const char* filename, int count);
	int CalculateAverages(const char* inputFilename, const char* outputFilename);
	int PrintBinaryFile(const char* filename);

#ifdef __cplusplus
}
#endif

#endif