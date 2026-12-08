
#ifndef HEADER_H

#define HEADER_H
//struct  

struct DataFilesValues//curry the galaxies wavelength
{
	int* totalDataNumbers;
	double** dataFileOneError;//the spectrum array
	double** dataFileOneFlux;//the spectrum array
	double** dataFileOneWave;//the spectrum array
};

//struct

//struct  

struct models//curry the galaxies wavelength
{
	double** xWavelengthPoints;
	double** yWavelengthPoints;//the spectrum array
	double* age;
	double* tv;
};

//struct

//struct

struct numSquare//curry the galaxies wavelength
{
double** exToTheSquare;
double** xValues;
double** yValues;
};

//struct

#endif
