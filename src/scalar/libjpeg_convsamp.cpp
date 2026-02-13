#include <stddef.h>
#include <stddef.h>


typedef unsigned char JSAMPLE;
typedef short JCOEF;
typedef JCOEF *JCOEFPTR; 


#define DCTSIZE         8
#define DCTSIZE2        64


#define MAXJSAMPLE      255
#define CENTERJSAMPLE   128

typedef short DCTELEM;
typedef unsigned short UDCTELEM;
typedef unsigned int JDIMENSION;
typedef unsigned int UDCTELEM2;


typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;

/*
 * Load data into workspace, applying unsigned->signed conversion.
 * 
 * This function converts sample data from unsigned (0..255) to signed 
 * (-128..127) format by subtracting CENTERJSAMPLE (128), which is required
 * for DCT processing.
 *
 * Parameters:
 *   sample_data: 2D array of sample data (input image block)
 *   start_col: starting column in the sample data
 *   workspace: output workspace array (DCTSIZE2 elements)
 */
void convsamp(JSAMPARRAY sample_data, JDIMENSION start_col, DCTELEM *workspace)
{
    DCTELEM *workspaceptr;
    JSAMPROW elemptr;
    int elemr;

    workspaceptr = workspace;
    

    for (elemr = 0; elemr < DCTSIZE; elemr++) {
        elemptr = sample_data[elemr] + start_col;

        *workspaceptr++ = (*elemptr++) - CENTERJSAMPLE;
        *workspaceptr++ = (*elemptr++) - CENTERJSAMPLE;
        *workspaceptr++ = (*elemptr++) - CENTERJSAMPLE;
        *workspaceptr++ = (*elemptr++) - CENTERJSAMPLE;
        *workspaceptr++ = (*elemptr++) - CENTERJSAMPLE;
        *workspaceptr++ = (*elemptr++) - CENTERJSAMPLE;
        *workspaceptr++ = (*elemptr++) - CENTERJSAMPLE;
        *workspaceptr++ = (*elemptr++) - CENTERJSAMPLE;
    }
}

