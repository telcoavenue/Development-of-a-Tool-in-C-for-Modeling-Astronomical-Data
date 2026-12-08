
//
//The main C file of astronomical_data_modelling program
//
//created by Constantinos Constantinou - Student I.D. : F20081610 - on 13/04/2014             
//
//for the senior project : Development of a tool in C for modelling astronomical data .
//
//For Dr. Vicky Papadopoulou _  Senior Project Advisor 
//
//compiler used: tcc for windows O.S. and gcc for Linux OS
//
//text editor used: SciTe [http://www.scintilla.org/SciTE.html]
//
//code comments: enabled 
//
//help sources: 
//===========
//http://www.eskimo.com/~scs/cclass/int/sx9b.html
//http://www.cs.swarthmore.edu/~newhall/unixhelp/C_arrays.html#dynamic
//http://www.thinkage.ca/english/gcos/expl/c/lib/fopen.html
//http://stackoverflow.com/questions/2662353/writing-into-a-file-in-c
//
//compile in cmd by entering : tcc astronomical_data_main.c ||  gcc astronomical_data_main.c  (can use both(tcc,gcc [if available on OS distribution] ) in unix/linux/windos OS environments or alternatively can use tcc on windows OS environments )
//
//running exe by entering in cmd : astronomical_data_main.exe (windows) or by running ./a.out(Linux) or by compiling program with the following command gcc -o asData astronomical_data_main.c and then running the ./asData 
//

//==============================================================//included libraries

#include <stdio.h>//include standard input output  

#include <stdlib.h>//include standard library

#include <string.h>//include string/char library  for char declaration 

#include "header.h"

	struct DataFilesValues data;// initialize struct models values ... 

int errorfluxwave(int dfLines)//begin of main 
{
	
	//======================================================================================================================
	//Defining main function data types 

	FILE *openOnTheFly;//pointer to a file , open existing file 
	
	char **fileContents;//associated with the openOnTheFly file 
	
	int f1=0;//while loop pointer that adds fileContents multi-array driving integer 
	
	char dbPath[100];
	
	char *dbp=dbPath;
	
	int i=0;//the main method for loop(s) driving integer 
	
	int totalAR=0;//gives the total array rows of each array
	
	int userChoice=0;//takes the user choice from the data input menu 

	//char fileName[100];
	
	//char *fn=fileName;

	//switch case 2 involve arrays
	//
	// galaxyName, galaxyNumber, galaxySpectrum initial declaration 
	
	//char **galaxyName;//this string array receives the galaxy names
	
	//char **galaxySpectrum;//this string array receives the galaxy names
	
	//char **galaxyNumInChar;//receives the galaxyNumber as a string in order next, to save it on a file 
	
	//char **finalArrayToFile;//receives all the above 3 character array elements and saves them on a file 
	
	//switch case 2 involve arrays
	
	//file access parameters
	
	//FILE *dataFile;//pointer to a file , create file 
	
	//struct DataFilesValues data;// initialize struct models values ... 
	
	//file access parameters
		
	//======================================================================================================================
	
	 //printf("\n Please enter the file name, containing the Galaxies names, numbers and datafiles name. \n  Please enter here the file name:");//welcome message to the user
	
	//scanf("%d",&userChoice);
	
	//printf("\n\n");

		printf("\n\nPlease enter in the file name ([file_name].[file_extension]) , that contains the astronomical data.\n\nPlease enter the file name here: ");
		
		scanf("%s",&*dbp);
		
		openOnTheFly=fopen(dbp,"r+");
		
if(openOnTheFly==NULL)//if file does not exist, then program will be terminated 
{
	
printf("\nError:File open error.\nFile do not exist on O.S. file system.\nCan not open file: %s",dbp);
	
	printf("\n\nNow program will be terminated!!!\n\n");
	
return 1;//terminate program
	
}//end of if statement

char junk[100];//initialized for the perpose of line numbers of the file counting 

f1=0;

/*

//read the total line number of gateway.txt 
 while(junk!=EOF)
{
	
junk=fgetc(openOnTheFly);
	
if(junk == '\n') 
{
	
f1++;//carries the number of the file lines 
	
}
	    
}//end of the whike loop
//read the total line number of gateway.txt 

*/

while(!feof(openOnTheFly))
{
fgets(junk,sizeof(junk),openOnTheFly);//write a line from a file;save it in the line buffer;save the size of the line buffer;
		printf("\n junk is: %s",junk);
f1++;
}

printf("\n f1 is:%d \n",f1);

fclose(openOnTheFly);//close file after finishing reading from it;

//================================================================================================================
//tokenize

printf("\n%s\n",dbp);

openOnTheFly=fopen(dbp,"r+");

int lineTokkens=0;

int length=0;

int arithmos=0;
		
char *results = NULL;

char deliminary[] =" ";

char mark[100];

int cr=0;

while(cr<(f1-1))
{

fgets(mark,sizeof(mark),openOnTheFly);//write a line from a file;save it in the line buffer;save the size of the line buffer;
				
  length = strlen(mark);//int len takes as value the length of userInput array by strlen(...........) command 
		
                if( mark[length-1] == '\n' )//if statement 
		{//open
			
                    mark[length-1] = 0;
			
		}
		
			//===============================================================================================================================================

                results=strtok(mark,deliminary);//result take the first tokken of the word entered by the user;
		
		//====================================================================================================
		
                while (results!=NULL)//while
                {//open
			
			//printf("\n%s",results);
			
			if(cr==1)
			{
			lineTokkens++;
			}
			
                        results = strtok(NULL,deliminary);//result take the rest of the tokkens of the word entered by the user;as long as the while loop executes;
			
			if(results==NULL)
			{
				//do nothing ;;; just do not count empty space as line tokken 
			}
						
                }//while close
		
		cr++;
		
}
fclose(openOnTheFly);//close file after finishing reading from it;

//printf("\n\n LineTokkens:%d",lineTokkens);

 fileContents=(char **)malloc(sizeof(char *)*(f1*f1));//implement multi dimensional array with malloc command ;;;;; ///// holds the contents of the host file, in this case the g.txt

for(i=0;i<f1+1;i++)
{
	fileContents[i]=(char *)malloc(sizeof(char )*(lineTokkens));
}

//=================================================================================================================

//printf("%s",dbp);

int tokkensCounter=0;

cr=0;

char** fileNamesCarrier;//keeps the file names that will be accessed by the program 
fileNamesCarrier=(char **)malloc(sizeof(char )*(f1*f1));
for(i=0;i<f1;i++)
{
	fileNamesCarrier[i]=(char *)malloc(sizeof(char)*f1);
}

char* bufferTokens;
bufferTokens=(char *)malloc(f1);

char myChar[1000];
			
//char *m=myChar;

openOnTheFly=fopen(dbp,"r");

printf("%s",dbp);

int find=0;
		
for(i=0;i<f1;i++)
{

	fgets(myChar,sizeof(myChar),openOnTheFly);//write a line from a file;save it in the line buffer;save the size of the line buffer;
	
	printf("\n mark is: %s",myChar);

  length = strlen(myChar);//int len takes as value the length of userInput array by strlen(...........) command 
		
            if( myChar[length-1] == '\n' )//if statement 
		{
			
                  myChar[length-1] = 0;
			
		}
		
			//===============================================================================================================================================

          results=strtok(myChar,deliminary);//result take the first tokken of the word entered by the user;
		
		//====================================================================================================
		
              while (results!=NULL)//while
               {
						
			tokkensCounter++;
			
			printf("\ntokkensCounter:%d",tokkensCounter);
			printf("\n***%s",results);
			
		if(tokkensCounter==3)
		{
			
		//strcpy(fileNamesCarrier[find],results);
			
			strcpy(fileNamesCarrier[find],results);
				
		printf("\n\n ||argument 3:%s||||fileNamesArgument[%d]:%s|| ",results,find,fileNamesCarrier[find]);
			
			//strcpy(m,results);
			
		find++;
				
		}
			
		results = strtok(NULL,deliminary);//result take the rest of the tokkens of the word entered by the user;as long as the while loop executes;
			
		}
		
	tokkensCounter=0;
		
}

fclose(openOnTheFly);//close file after finishing reading from it;
	
cr=0;

i=0;
	
char fnc[100];

strcpy(fnc,fileNamesCarrier[0]);

char fncNew[100];

strcpy(fncNew,fileNamesCarrier[0]);
strcat(fncNew,".txt");

printf("\n\n || fnc:%s || fncNew:%s || \n\n",fnc,fncNew);

dfLines=0;//carries the total number of each data file .... 

int drivingPoint=0;//drives the cells selected by the fileNameCarrier array, by beginning from the index one ... 

  rename(fnc,fncNew);//rename the datafile, so it can be accessed by the programme ... 
  
//  printf("\n\n || fnc:%s || fncNew:%s || \n\n",fnc,fncNew);

	openOnTheFly=fopen(fncNew,"r+");
	
	/*
	
		while(fgets(mark,sizeof(mark),openOnTheFly)!=NULL)//write a line from a file;save it in the line buffer;save the size of the line buffer;
		{
			dfLines++;//gives the total lines of the file .....
		}
		
	*/
	
	dfLines=0;
	
	f1=0;
	
while(!feof(openOnTheFly))
{
fgets(junk,sizeof(junk),openOnTheFly);//write a line from a file;save it in the line buffer;save the size of the line buffer;
		printf("\n junk is: %s",junk);
f1++;
	
	dfLines++;
}
		
		printf("%d",dfLines);
		
		fclose(openOnTheFly);//close file after finishing reading from it;
		
			openOnTheFly=fopen(fncNew,"r+");
		
		int x=0;
		
		data.totalDataNumbers=(int*)malloc(f1);
		
	while(x<156)
	{
			
		fgets(mark,sizeof(mark),openOnTheFly);
			
		//printf("\n%s\n",mark);
		
		if(x==0)
		{
		length = strlen(mark);//int len takes as value the length of userInput array by strlen(...........) command 
                if( mark[length-1] == '\n' )//if statement 
		{//open
			
                    mark[length-1] = 0;
			
		}
                results=strtok(mark,deliminary);//result take the first tokken of the word entered by the user;
                while (results!=NULL)//while
                {//open
			
			data.totalDataNumbers[x+1]=atoi(results);
			
			//printf("\n :%d \n",data.totalDataNumbers[x+1]);
			
                        results = strtok(NULL,deliminary);//result take the rest of the tokkens of the word entered by the user;as long as the while loop executes;
									
                }//while close  
		}
		
	        if(x==98)
		{
		 length = strlen(mark);//int len takes as value the length of userInput array by strlen(...........) command 
                if( mark[length-1] == '\n' )//if statement 
		{//open
			
                    mark[length-1] = 0;
			
		}
                results=strtok(mark,deliminary);//result take the first tokken of the word entered by the user;
                while (results!=NULL)//while
                {//open
			
                        results = strtok(NULL,deliminary);//result take the rest of the tokkens of the word entered by the user;as long as the while loop executes;
			
			tokkensCounter++;
						
                }//while close  
	        }
		
		x++;
		
	}
	
	printf("\n%d \n",tokkensCounter);

fclose(openOnTheFly);//close file after finishing reading from it;

//======================================================================
	
	data.dataFileOneError=(double**)malloc((dfLines)*sizeof(double*));
	
	data.dataFileOneFlux=(double**)malloc((dfLines)*sizeof(double*));
	
	data.dataFileOneWave=(double**)malloc((dfLines)*sizeof(double*));
	
	for(i=0;i<dfLines;i++)
	{
		data.dataFileOneError[i]=(double*)malloc((tokkensCounter+1)*sizeof(double*));
		data.dataFileOneFlux[i]=(double*)malloc((tokkensCounter+1)*sizeof(double*));
		data.dataFileOneWave[i]=(double*)malloc((tokkensCounter+1)*sizeof(double*));
	}
	
	//=================================================================================================================
	
openOnTheFly=fopen(fncNew,"r+");
	
	printf("\n  It displays: %s \n",fncNew);
	
char** cache2=(char**)malloc((dfLines)*sizeof(char*));
		 
for(i=0;i<dfLines;i++)
{
	cache2[i]=(char*)malloc((tokkensCounter+1)*sizeof(char*));
}

int w=0;

char mark2[100];

//fgets(mark2,sizeof(mark2),openOnTheFly);
	
while(w<dfLines-2)
{

fgets(mark2,sizeof(mark2),openOnTheFly);
	
	printf(" \n mark is:%s \n ",mark);
	
		//strcpy(cache2[w],mark2);
	
//printf(" \n Line[%d]: char mark2:%s char cache2:%s \n ",(w+1),mark2,cache2[w]);//write a line from a file;save it in the line buffer;save the size of the line buffer
	
	//strcpy(fileContents[i],mark);
	
//printf("\n|| File Line:%d , Contents:%s",i+1,fileContents[i]);
		       
  length = strlen(mark2);//int len takes as value the length of userInput array by strlen(...........) command 
		
                if( mark2[length-1] == '\n' )//if statement 
		{//open
			
                    mark2[length-1] = 0;
			
		}
			//===============================================================================================================================================

              results=strtok(mark2,deliminary);//result take the first tokken of the word entered by the user;
		
		//====================================================================================================
		
                while (results!=NULL)//while
                {//open
						
			tokkensCounter++;
			
			printf("\ntokkensCounter:%d",tokkensCounter);
			printf("\n***%s",results);
			
			if(w>0)
			{
			
			if(tokkensCounter==1)
			{
				
				data.dataFileOneWave[w-1][0]=atof(results);
								
			}
			
			if(tokkensCounter==2)
			{
				
				data.dataFileOneFlux[w-1][0]=atof(results);
								
			}
			
			if(tokkensCounter==3)
			{
				
                            data.dataFileOneError[w-1][0]=atof(results);
				
				//printf("\n Error [%d][%d] :%f   \n",w-1,0,data.dataFileOneError[w-1][0]);
								
			}
			
		        }
			
		results = strtok(NULL,deliminary);//result take the rest of the tokkens of the word entered by the user;as long as the while loop executes;
			
                }//while close
		
		if(w>0)
		{
		printf("\n Wave[%d][%d]:%f          Flux[%d][%d] :%f        Error [%d][%d] :%f   \n",w-1,0,data.dataFileOneWave[w-1][0],w-1,0,data.dataFileOneFlux[w-1][0],w-1,0,data.dataFileOneError[w-1][0]);
		}

	tokkensCounter=0;
	
w++;
	
}

for(i=0;i<dfLines;i++)
{
	//printf("\n Wave[%d][%d]:%f          Flux[%d][%d] :%f        Error [%d][%d] :%f   \n",w-1,0,data.dataFileOneWave[w-1][0],w-1,0,data.dataFileOneFlux[w-1][0],w-1,0,data.dataFileOneError[w-1][0]);
	}

fclose(openOnTheFly);//close file after finishing reading from it;


for(i=0;i<dfLines;i++)
{
	printf("\n Wave[%d][%d]:%f          Flux[%d][%d] :%f        Error [%d][%d] :%f   \n",i,0,data.dataFileOneWave[i][0],i,0,data.dataFileOneFlux[i][0],i,0,data.dataFileOneError[i][0]);
}


//drivingPoint++;//increment after the first data file was accessed and it contents stored on the appropriate arrays ... 

//dfLines=0;
	
	//copy contents to file

 int columns=0;

FILE *f = fopen("errorfluxwave.txt" , "w+");

if (f == NULL)
{
    printf("Error opening file!\n");
    exit(1);
}
	
	for(i=0;i<dfLines;i++)
	{
		
	//fprintf(f," Wave[%d][%d]:%f          Flux[%d][%d] :%f        Error [%d][%d] :%f  ",i,0,data.dataFileOneWave[i][0],i,0,data.dataFileOneFlux[i][0],i,0,data.dataFileOneError[i][0]);
		
		fprintf(f,"%f     %f     %f     ",data.dataFileOneWave[i][0],data.dataFileOneFlux[i][0],data.dataFileOneError[i][0]);
		
		fprintf(f,"\n");
		
	}

fclose(f);
	
		    printf("\n\n File errorfluxwave.txt creation successful !!! \n\n");
	
		//copy contents to file
	
	  rename(fncNew,fnc);//rename the tet datafile, so it can be accessed by the programme again ... 

	
	return dfLines;
	
	
}// end of main() ;;;;;
//
//

struct numSquare mathValues;// initialize struct models values ... 

struct models ofGalaxies;// initialize struct models values ... 

int pointsMining()//begin of main 
{
	
	printf("\n\n\n checkpoint !!! \n\n\n");
	
	FILE *fp;//pointer to a file with name fp aka short for file pointer
	
	int i=0;//for loops driving integer

	int j=0;
	
	int f1=0;//int f1 carries the total file line numbers

	char fileName[100];//a vector of 100 characters (a 1X100 matrix)
	
	char *fn=fileName;//pointer to fileName char vector array
	
	double** pool;

	//struct DataFilesValues data;// initialize struct models values ... 

	//==========================================================================================================

	printf("\nWelcome at Data Mining Flasher V1.0.\n\n\n Please enter the name of the file you want to open and write from it [caution, the format of the name should be [[filename].[file extension]]] : ");//Input reguest message to the user 
	
	scanf("%s",&*fn);//take input from the user
	
	printf("\n\n");//leave to lines space on the command shell window
	
	printf("\n\n\n checkpoint !!! \n\n\n");

	fp=fopen(fn,"r");//open file and read from it 
	
while(fp==NULL)//if file does not exist, then program will prompt the user for an additional input of the file name, in order to enter the correct file 
{
	
printf("\nError:File open error.\nCan not open file: %s",fn);
	
	printf("\nPlease enter an existing file [caution, the format of the name should be [[filename].[file extension]]] here:");
	
	scanf("%s",&*fn);//take input from the user
	
	printf("\n\n");//leave to lines space on the command shell window

	fp=fopen(fn,"r");//open file and read from it 
	
}//end of if statement

printf("\n\n\n checkpoint !!! \n\n\n");

char junk[100];//initialized for the perpose of line numbers of the file counting 

f1=0;

/*

//read the total line number of gateway.txt 
 while(junk!=EOF)
{
	
junk=fgetc(openOnTheFly);
	
if(junk == '\n') 
{
	
f1++;//carries the number of the file lines 
	
}
	    
}//end of the whike loop
//read the total line number of gateway.txt 

*/

while(!feof(fp))
{
fgets(junk,sizeof(junk),fp);//write a line from a file;save it in the line buffer;save the size of the line buffer;
		printf("\n junk is: %s",junk);
f1++;
}

	printf("\n Total lines of the file:%d\n",f1);

printf("\n\n\n checkpoint !!! \n\n\n");

//store the x-wavelength values/points of the galaxy 
//double** xWavelengthPoints;
//
//store the x-wavelength values/points of the galaxy 
//
//stores temporary each line of the file
//
//tokens of the buffer carrier
double* bufferTokens;
bufferTokens=(double *)malloc(f1);
//tokens of the buffer carrier
//
char** carrier;
//
//display through a car array the file contents

fclose(fp);//close file after finishing reading from it;

	fp=fopen(fn,"r");//open file and read from it 

int v=0;

int tokkensOfLine=0;//counts the total points of every single line that a file containes ... 

double totalXYCurves=0,ageTV=0,totalCurveTokkens=0;

char line[100];

int mux0=0,mux1=0;//driving integers of the multiplexer type main progrsm ... 

		char *result = NULL;
		
		char delims[] =" ";
		
		int len=0;//it's the integer that is used by the program in order to remove \n from the commands entered by the user;For example,if the user enter exit and after press enter then string input will be not "enter" but "enter\n"   		
		
		int associate=0;//the associate pointer integer with the Array[][];

//prints the lines of the reguested file by the user

while(v<f1)
{

	//the command code bellow;split the command inserted by the user to pieces;actually it splied it into parts any time user press space;
			///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	if(v==0)
	{
		fgets(line,sizeof(line),fp);//write a line from a file;save it in the line buffer;save the size of the line buffer;
		
				//======================================================================================//take user(string) input ;;; tokenize it and then add the tokens to the arrys
		
					//printf("\n\n");
			
		//===============================================================================================================================================================================
		
		 int len=0;
		
		char *result = NULL;
		
                len = strlen(line);//int len takes as value the length of userInput array by strlen(...........) command 
		
                if( line[len-1] == '\n' )//if statement 
		{//open
			
                    line[len-1] = 0;
			
		}
		
			//===============================================================================================================================================

                result=strtok(line,delims);//result take the first tokken of the word entered by the user;
		
		//====================================================================================================
                
                while (result!=NULL)//while
                {//open
			
		bufferTokens[associate]=atof(result);

				associate++;

                                 tokkensOfLine++;
			
                        result = strtok(NULL,delims);//result take the rest of the tokkens of the word entered by the user;as long as the while loop executes;
			
                }//while close

                 for(i=0;i<tokkensOfLine;i++)
                 {
                        if(i==0){
                        ageTV=(int)bufferTokens[i];}
                        if(i==1){
                        totalXYCurves=(int)bufferTokens[i];}
                        if(i==2){
                        totalCurveTokkens=(int)bufferTokens[i];}
                 }
		
		//====================================================================================================

//store the y-wavelength values/points of the galaxy 
//		 
ofGalaxies.xWavelengthPoints=(double**)malloc((f1)*sizeof(double*));
//
//store the y-wavelength values/points of the galaxy 

ofGalaxies.age=(double *)malloc(totalXYCurves*2);

ofGalaxies.tv=(double *)malloc(totalXYCurves*2);

//ofGalaxies.yWavelengthPoints=(double**)malloc((f1)*sizeof(double*));

pool=(double**)malloc((f1)*sizeof(double*));
	
	carrier=(char**)malloc((f1)*sizeof(char*));
		 
for(i=0;i<f1;i++)
{
	carrier[i]=(char*)malloc((totalXYCurves*2)*sizeof(char*));
}
		 
                    tokkensOfLine=0;

                        associate=0;
		 
			//printf("\n\n");
		
		//======================================================================================//take user(string) input ;;; tokenize it and then add the tokens to the arrys 
		
	}
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	else{
fgets(line,sizeof(line),fp);//write a line from a file;save it in the line buffer;save the size of the line buffer;

	//printf("Line[%d]:%s\n",(v+1),line);
	
	strcpy(carrier[v],line);}
	
	v++;
	
}//end of main code

fclose(fp);//close file after finishing reading from it;

printf("\n\n\n checkpoint !!! \n\n\n");

	char* space=(char*)malloc(totalCurveTokkens+1.00000);
	
	associate=0;
	
	int ArrayCellsUsed=0;//max array cells used over a single line 

int xwp=0;

int ywpCOLS=0;

int ywpROWS=0;

tokkensOfLine=0;
	
	int ct=(int)totalCurveTokkens;
	
	//printf("\n\n%d\n\n",ct);

i=0;

v=1;

len=0;

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//find the max tokkens of a line
		
		strcpy(space,carrier[v]);
		
                len = strlen(space);//int len takes as value the length of userInput array by strlen(...........) command 
		
                if( space[len-1] == '\n' )//if statement 
		{//open
			
                    space[len-1] = 0;
			
		}
		
			//===============================================================================================================================================

                result=strtok(space,delims);//result take the first tokken of the word entered by the user;
		
		//====================================================================================================
                
		//printf(" || character:%s \n",result);
		
                while (result!=NULL)
                {//open
			
			
			if(result!=NULL)
			{
				
			//printf(" || character: %s \n",result);

			associate++;
				
			ArrayCellsUsed++;
				
			}

                        result = strtok(NULL,delims);//result take the rest of the tokkens of the word entered by the user;as long as the while loop executes;
			
			//printf(" || character: %s \n",result);
			
			if(result==NULL)
			{
			
			//printf(" || character:%s \n",result);
				
			}

		}
		
		//printf("\n %d \n",associate);
	
	printf(" \n  total array blocks used:%d \n ",ArrayCellsUsed);
		
		//double** pool=(double**)malloc((f1-( totalXYCurves ))*sizeof(double*));
		
		ofGalaxies.yWavelengthPoints=(double**)malloc((f1-( totalXYCurves ))*sizeof(double*));
		
for(i=0;i<f1;i++)
{
	
	//ofGalaxies.yWavelengthPoints[i]=(double *)malloc((ArrayCellsUsed*2)*sizeof(double*));//create cache multi dymension array columns for each array row
	
           pool[i]=(double *)malloc((ArrayCellsUsed*2)*sizeof(double*));//create cache multi dymension array columns for each array row
	
	 ofGalaxies.xWavelengthPoints[i]=(double *)malloc((ArrayCellsUsed*2)*sizeof(double*));	
	
	//pool[i]=(double *)malloc((ArrayCellsUsed*2)*sizeof(double*));
	
	 ofGalaxies.yWavelengthPoints[i]=(double *)malloc((ArrayCellsUsed*2)*sizeof(double*));
	
}

printf("\n\n\n checkpoint !!! \n\n\n");

	//char* s=(char*)malloc(ArrayCellsUsed*2);

char temp[1000];

		associate=1;
	
xwp=0;

ywpCOLS=0;

ywpROWS=0;

tokkensOfLine=0;
	
	ct=(int)totalCurveTokkens;

int txyc=(int)totalXYCurves;
	
	//printf("\n\n%d\n\n",ct);

int trigger=0;

i=0;

int u=0;

v=0;

len=0;
	
	int g=0;
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////trnsfer all values from char arry to double array 

printf("\n\n\n checkpoint !!! pool array data inport ... \n\n\n");

while(g<(f1))
{
		
for(i=0;i<25;i++)
	{
	//printf("*");
		if(i==(25-1))
		{
			//printf("\n\n");
			}	
		}
		
		strcpy(temp,carrier[g]);
	
	printf("%s \n %s \n",carrier[g] , temp);
		
			for(i=0;i<25;i++)
	{
	//printf("*");
		if(i==(25-1))
		{
			//printf("\n\n");
			}	
		}
		
                len = strlen(temp);//int len takes as value the length of userInput array by strlen(...........) command 
		
                if( temp[len-1] == '\n' )//if statement 
		{//open
			
                    temp[len-1] = 0;
			
		}
		
			//===============================================================================================================================================

                result=strtok(temp,delims);//result take the first tokken of the word entered by the user;
		
		//====================================================================================================
                
		//printf(" || character:%s \n",result);
		
                while (result!=NULL)
                {//open
			
			if(result!=NULL)
			{
		//ofGalaxies.yWavelengthPoints[ywpROWS][ywpCOLS]=atof(result);
			  
			  pool[ywpROWS][ywpCOLS]=atof(result);
			
			//printf(" || double:%f  \n",ofGalaxies.yWavelengthPoints[ywpROWS][ywpCOLS]); 
				
				ywpCOLS++;

			associate++;
				
			}

                        result = strtok(NULL,delims);//result take the rest of the tokkens of the word entered by the user;as long as the while loop executes;
			
			//printf(" || character: %s \n",result);
			
			if(result==NULL)
			{
			//printf(" || character:%s \n",result);
			}

		}
		
		//printf("\n %d \n",associate);
		
	for(i=0;i<25;i++)
	{
	//printf("*");
		if(i==(25-1))
		{
			//printf("\n\n");
		}	
	}
		
	printf(" int g , value is: %d \n",g);
	
	ywpCOLS=0;
	
	ywpROWS++;

	g++;
	
}

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////store x wavelength values in double array 

printf("\n\n\n checkpoint !!! pool array data inport ... \n\n\n");

g=0;//reset g value

i=0;

j=0;

associate=1;

int rows=0;

double sumOfX=0.0;

for(i=1;i<15;i++)
{
		//printf("\n\n");
	
	for(j=0;j<6;j++)
	{
	
			//xWavelengthPoints[i][j]=ofGalaxies.yWavelengthPoints[i][j]; 
			
	  ofGalaxies.xWavelengthPoints[i][j]=pool[i][j]; 
			
				//printf("|| %f ",xWavelengthPoints[i][j]);
				
							//	printf("|| %f ",ofGalaxies.yWavelengthPoints[i][j]);

                    sumOfX=sumOfX+ofGalaxies.xWavelengthPoints[i][j];
			

	if((i%16)==0)
	{
		
	for(j=0;j<sizeof(double);j++)
	{
	//printf("|| %f ",ofGalaxies.yWavelengthPoints[i][j]);
	}
	
	}
	
	//printf("\n\n");
		
	}
}

printf(" \n The sum of X wavelength spectrum values is: %f \n",sumOfX);

int jar=15;

int y=0;

int orient=0;

trigger=0;

double sum=0;

while(jar!=(f1))
{
	
	if((jar%15)==0)
	{
		
	for(j=0;j<(ageTV);j++)
	{
		
	//printf("|| %f ",ofGalaxies.yWavelengthPoints[jar][j]);
		
		if(j==0)
		{
		//ofGalaxies.age[y]=ofGalaxies.yWavelengthPoints[jar][0];
		  
		  ofGalaxies.age[y]=pool[jar][0];
		  
			//printf("|| age:%f ",ofGalaxies.age[y]);
			
			orient++;
			
		}

		if(j==1)
		{
                  //ofGalaxies.tv[y]=ofGalaxies.yWavelengthPoints[jar][1];
		  
		  ofGalaxies.tv[y]=pool[jar][1];
		  
			//printf("|| tv:%f  ||",ofGalaxies.tv[y]);
		}
		
		y++;
		
	}
	
	//printf("\n");
	
	}
	
	if((jar%15)!=0)
	{
	
	for(j=0;j<sizeof(double);j++)
	{
		
				//pool[rows][j]=ofGalaxies.yWavelengthPoints[jar][j];
	  
	 ofGalaxies.yWavelengthPoints[rows][j]=pool[jar][j];
		
		//printf(" \n || yWavelengthPoints[%d][%d]:%f pools[%d][%d]:%f  ",jar,j,ofGalaxies.yWavelengthPoints[jar][j],rows,j,pool[rows][j]);
		
		//sum=sum+ofGalaxies.yWavelengthPoints[jar][j];
	 
	 sum=sum+pool[jar][j];
		
		//printf("||%f ",pool[rows][j]);
		
	}
	
	//printf("\n");
	
	rows++;
	
	}
	
	jar++;
	
}

printf(" \n  The total sum of y values is: %f   \n ",sum);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	rows=0;

/*
mathValues.yValues=(double **)malloc(sizeof(double *)*(45));
for(i=0;i<85;i++)
{
	mathValues.yValues[i]=(double*)malloc(sizeof(double )*(90));
}
*/

	int counter=0;
	
	int col=0;
		
	int columns=(int)sizeof(double)-2;
	
	for(i=0;i<f1-( totalXYCurves );i++)
	{
		
		//printf(" Line:%d \n Contents: ",(i+1));
		
		for(j=0;j<columns;j++)
		{
		  
		//printf(" %f ",pool[rows][j]);
		  
		//  printf(" || ofGalaxies.yWavelengthPoints[%d][%d]:%f || ",rows,j,ofGalaxies.yWavelengthPoints[rows][j]);
			
			//mathValues.yValues[col][counter]=ofGalaxies.yWavelengthPoints[rows][j];
			
			//printf(" || mathValues.yValues[%d][%d]:%f || ",col,counter,mathValues.yValues[col][counter]);
			
			counter++;
		  
		}
		
		printf("\n");
		
		if(counter==84)
		{
			
			counter=0;
			
			col++;
			
		}
		
		rows++;
		
	}
	
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int epilogi=0;

int door=0;

int case1=0;

printf("\n\n\n Welcome at the last stage of the Data Mining Flasher V1.0 Program.\nPlease choose an oprtion from the following options menu,\nby simply entering the appropriate number when reguested by the program:\n[1] Show Models Age and TV \n[2] Show X axis Spectrum \n[3] Show Y axis Spectrums\n[4] EXIT \n\nPlease enter here your choice:");
		
scanf("%d",&epilogi);

if(epilogi<1||epilogi>4)
{
	do
	{
		
		printf("\nDear User, you've entered a number rather than the one allowed from the system.\nThe allowed choices of entry are:\n[1] Show Models Age and TV \n[2] Show X axis Spectrum \n[3] Show Y axis Spectrums\n[4] EXIT \n\nPlease enter here your choice:");
	
		scanf("%d",&epilogi);
		
	}
	while(epilogi<1||epilogi>4);
}

do 
{
	
	if(door>0)
	{
		printf("\nMenu options:\n");
	printf("\nThe allowed choices of entry are:\n[1] Show Models Age and TV \n[2] Show X axis Spectrum \n[3] Show Y axis Spectrums\n[4] EXIT \n\nPlease enter here your choice:");
		scanf("%d",&epilogi);
	}

switch(epilogi)
{
	case 1:
		
		printf("\n\n");
		
	for(i=0;i<(totalXYCurves);i++)
	{
		for(j=0;j<ageTV;j++)
		{
			
		if(j==0)
		{
		printf("|| age:%f ",ofGalaxies.age[case1]);	
		}
		
		if(j==1)
		{
                printf("|| tv:%f ||\n",ofGalaxies.tv[case1]);
		}
		
		case1++;
		
	        }
		
	}
	
	printf("\n\n");
	
	door++;
	
		break;
	
	case 2:
		
		printf("\n\n");
		
	for(i=0;i<15;i++)
	{
		for(j=0;j<sizeof(double)-2;j++)
		{
			
			printf(" || %f ",ofGalaxies.xWavelengthPoints[i][j]);
			
		}
		printf("\n");
	}
	
		printf("\n\n");
	
	door++;
	
		break;
	
	case 3:
		
	//code goes here 
	
		rows=0;
	
	int counter=0;
	
	//int col=0;
		
	int columns=(int)sizeof(double)-2;
	
	for(i=0;i<f1-( totalXYCurves );i++)
	{
		
		printf(" Line:%d \n Contents: ",(i+1));
		
		for(j=0;j<columns;j++)
		{
		  
		//printf(" %f ",pool[rows][j]);
		  
		printf(" || ofGalaxies.yWavelengthPoints[%d][%d]:%f || ",rows,j,ofGalaxies.yWavelengthPoints[rows][j]);
			
			//mathValues.yValues[col][counter]=ofGalaxies.yWavelengthPoints[rows][j];
			
			//printf(" || mathValues.yValues[%d][%d]:%f || ",col,counter,mathValues.yValues[col][counter]);
		  
		}
		
		printf("\n");
		
		/*
		
		if(counter==84)
		{
			
			counter=0;
			
			col++;
			
		}
		
		*/
		
		rows++;
		
	}
	
	door++;
	
		break;
	
}


}
while(epilogi!=4);


////extract contents from the carrier char array
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

if(epilogi==4)
{
		//printf("\nThank you for using  Data Mining Flasher V1.0 \n Now program will close. \n Program created by Constantinos Constantinou \n European University of Cyprus University Senior Student \n Student I.D.: F20081610 \n Day:14/12/2013 \n [-_-] \n\n");

	//return 0;//terminates main by returning 0 value in the end of the program 
}

//copy contents to file

columns=0;

FILE *f;

f = fopen("yVal.txt" , "w+");

if (f == NULL)
{
    printf("Error opening file!\n");
    exit(1);
}
		
	rows=0;
	
	columns=(int)sizeof(double);
	
	for(i=0;i<f1-( totalXYCurves );i++)
	{
		
		 // printf(" Line:%d \n Contents: ",(i+1));  
		
		for(j=0;j<6;j++)
		{
		
			if(j==0)
			{
				
			fprintf(f," Line: %d :::::  ",(i+1));    
				
			}	
			
		  fprintf(f,"%f ",ofGalaxies.yWavelengthPoints[rows][j]);
		  
		}
		
		fprintf(f,"\n");
		
		rows++;
		
	}

fclose(f);
	
		    printf("\n\n File yVal.txt creation successful !!! \n\n");
		    
		//copy contents to file
	
	//copy contents to file

f= fopen("xVal.txt" , "w+");

if (f == NULL)
{
    printf("Error opening file!\n");
    exit(1);
}
		
	rows=0;
	
	columns=(int)sizeof(double);
	
	for(i=0;i<15;i++)
	{
		//printf(" Line:%d \n Contents: ",(i+1));
		for(j=0;j<sizeof(double)-2;j++)
		{
			
			fprintf(f,"%f ",ofGalaxies.xWavelengthPoints[i][j]);
			
		}
		
		//fprintf(f,"\n");
		
	}

fclose(f);

		    printf("\n\n File xVal.txt creation successful !!! \n\n");

		//copy contents to file
	
		return (f1-totalXYCurves);
	
}//end of  int main()
//

//==============================================================//included libraries

struct numSquare mathValues;// initialize struct models values ... 

int main()
{
	
	int i=0;
	
int loop=0;
	
	mathValues.exToTheSquare=(double **)malloc(sizeof(double *)*(50));//implement multi dimensional array with malloc command ;;;;; ///// holds the contents of the host file, in this case the g.txt
for(i=0;i<45;i++)
{
	mathValues.exToTheSquare[i]=(double*)malloc(sizeof(double)*(1));
}


mathValues.xValues=(double **)malloc(sizeof(double *)*(90));
for(i=0;i<85;i++)
{
	mathValues.xValues[i]=(double*)malloc(sizeof(double )*(1));
}
	
		//===========================================================================================

loop=pointsMining();

	int rows=0;

	int columns=(int)sizeof(double);

int j=0;
	
	for(i=0;i<loop;i++)
	{
		printf(" Line:%d \n Contents: ",(i+1));
		for(j=0;j<columns;j++)
		{
		
		printf(" %f ",ofGalaxies.yWavelengthPoints[rows][j]);
		  
		}
		
		printf("\n");
		
		rows++;
		
	}
	
		//===========================================================================================
	
		int dfLines=0;
		
	int rounds=errorfluxwave(dfLines);
	
	//printf("\n\n int rounds=%d int dflLines=%d \n\n",rounds,dfLines);
	
for(i=0;i<rounds;i++)
{
	//printf("\n Wave[%d][%d]:%f          Flux[%d][%d] :%f        Error [%d][%d] :%f   \n",i,0,data.dataFileOneWave[i][0],i,0,data.dataFileOneFlux[i][0],i,0,data.dataFileOneError[i][0]);
}

	printf("\n Program access this part of the code:mathValues struct types declaration ... \n");

	columns=(int)sizeof(double);

int xxx=(int)sizeof(double)-2;

printf("\n\n\n%d\n\n\n",xxx);

int follow=0;

int tinoC23=0;

	for(i=0;i<15;i++)
	{
		
		if(i==0)
		{
			//printf(" \n integer i is egual to 0 !!! \n");
			for(tinoC23=0;tinoC23<1000;tinoC23++)
			{
				
			//printf(" \n wait state %d \n",(tinoC23+1));
				
			}
		}
		
		if(i>0)
		{
			//printf(" \n integer i is bigger than 0 !!! \n");
		for(j=0;j<sizeof(double)-2;j++)
		{
			
			mathValues.xValues[follow][0]=ofGalaxies.xWavelengthPoints[i][j];
			
			printf(" mathValues.xValues[%d][%d]:%f ||",follow,0,mathValues.xValues[follow][0]);
		       
			follow++;
			
			printf("\n");
			
		}
		
		if(follow==85)
		{
			
			printf(" mathValues.xValues[%d][%d]:%f ||",follow,0,mathValues.xValues[follow-1][0]);
			
			i=1000;//loop termination 
			
		}
		
		}
	}
	
	// ... one time ...
	
	//x values array is presorted, so no need for sorting
	
	// ........ no code here ....... 
	
	//linear interpolation x value
	
	double xValue=0.0;
	
	xValue=data.dataFileOneWave[0][0];
	
	mathValues.xValues[84][0]=xValue;
	
	// ... code in order to sort the mathValues.xValues[][] array ........  
	
//printf("\n data.dataFileOneWave[0][0]: %f \n\n mathValues.xValues[84][0]: %f \n",data.dataFileOneWave[0][0],mathValues.xValues[84][0]);
	
	printf("\n xValue: %f \n",xValue);
		
		//test the correctness of the code .... 
	
	follow=0;

       tinoC23=0;

	for(i=0;i<15;i++)
	{
		
		if(i==0)
		{
			
			//printf(" \n integer i is egual to 0 !!! \n");
			
			for(tinoC23=0;tinoC23<1000;tinoC23++)
			{
				
			//printf(" \n wait state %d \n",(tinoC23+1));
				
			}
		}
		
		if(i>0)
		{
			
			//printf(" \n integer i is bigger than 0 !!! \n");
			
		for(j=0;j<sizeof(double)-2;j++)
		{
			
			mathValues.xValues[follow][0]=ofGalaxies.xWavelengthPoints[i][j];
			
			//printf(" mathValues.xValues[%d][%d]:%f ||",follow,0,mathValues.xValues[follow][0]);
		       
			follow++;
			
			printf("\n");
			
		}
		
		if(follow==85)
		{
			
			i=1000;//loop termination 
		}
		
		}
	}
	
	//test the correctness of the code .... 
	
	//find the before and after x values
	
	int xBefore=0;
	
	int xAfter=0;
	
	int xCurrent=0;
	
	double xHigh=0.0;
	
	double xLow=0.0;
	
for(i=0;i<84;i++)
{
	
if(xValue>mathValues.xValues[i][0])
 {
	 
xCurrent=i;
xBefore=i;
xAfter=i-1;
	 
if((i-1)<0)
  {
xBefore=0.0;
  }
  
xHigh=mathValues.xValues[xAfter][0];
xLow=mathValues.xValues[xBefore][0];
  
i=10000;//loop termination statement
  
 }
 
}

//test x values of linear interpolation ... 

printf("\n xlow:%f xhigh:%f \n",xLow,xHigh);
	
	// ... mul time ...  while loop contents --> run 44 times 

int whileLoopRunTimes=0;

rows=0;

columns=(int)sizeof(double)-2;

int totalRounds=616;

j=0;

int yDrive=0;

double yResult=0.0;

int x2=0;

rows=0;

//=================================================================================================================================
//sorting of the elements of the y array

mathValues.yValues=(double **)malloc(sizeof(double *)*(45));
for(i=0;i<85;i++)
{
	mathValues.yValues[i]=(double*)malloc(sizeof(double )*(90));
}
	
	int counter=0;
	
	int col=0;

	for(i=0;i<loop;i++)
	{
		
		//printf(" Line:%d \n Contents: ",(i+1));
		
		for(j=0;j<columns;j++)
		{
		  
		//printf(" %f ",pool[rows][j]);
		  
		//  printf(" || ofGalaxies.yWavelengthPoints[%d][%d]:%f || ",rows,j,ofGalaxies.yWavelengthPoints[rows][j]);
			
			mathValues.yValues[col][counter]=ofGalaxies.yWavelengthPoints[rows][j];
			
			//printf(" || mathValues.yValues[%d][%d]:%f || ",col,counter,mathValues.yValues[col][counter]);
			
			counter++;
		  
		}
		
		//printf("\n");
		
		if(counter==84)
		{
			
			counter=0;
			
			col++;
			
		}
		
		rows++;
		
	}

		int z,y,m;
		
		double temp=0.0;
		
		int x=0;
	
		double* space=(double*)malloc(sizeof(double)*90);
		
		int und=0;
	
	//take y values array columns and sort them ... 
		
	for(z=0;z<44;z++)//outer loop
	{
			
		//printf(" Line:%d \n",z+1);
			
		for(y=0;y<84;y++)//inner loop
		{
		
			//printf("|| mathValues.yValues[%d][%d]:%f ",z,y,mathValues.yValues[z][y]);
			
			space[und]=mathValues.yValues[z][y];
		
			und++;
			
		}//end of inner loop
		
		//printf("\n\n");
		
		und=0;
		
		double constantinos=0.0;
		
		for(i=0;i<84;i++)//outer loop
		{
			
			//constantinos=space[i];
			
		for(j=0;j<84;j++)//inner loop
		{
			
			if(space[j]>=space[i])
			{
				
				temp=space[j];
				
				space[j]=space[i];
				
				space[i]=temp;
				
				//constantinos=space[i];
				
			}
			
		}//end of inner loop
		
		}//end of outer loop
		
		z=z+0;
		
		for(y=0;y<84;y++)//inner loop
		{
		
			mathValues.yValues[z][y]=space[und];
					
			//printf("|| mathValues.yValues[%d][%d]:%f ",z,y,mathValues.yValues[z][y]);
			
			und++;
			
		}//end of inner loop
		
		//printf("\n\n");
		
	und=0;
		
	}//end of outer loop
	
		//take y values array columns and sort them ... 
		
//=================================================================================================================================

		printf("\n while loop ::: begin \n");
		
		int val=loop;
		
		int a=0;
	
		double yValue=0;
	
	yValue=data.dataFileOneFlux[0][0];
	
	printf("\n yValue:%f \n",yValue);

	j=0;
	
 //  begin of y values y loop  ..... 	
do //  begin of y values y loop  ..... 
{
	
	a++;
	
	//printf("\n  Loop runs %d times \n",a);
	
	yDrive=0;//zero yDrive in order to reuse it again ... 
	
	for(i=0;i<85;i++)
	{
		
	//printf("\n\n mathValues.yValues[][]:%f ||",mathValues.yValues[i][0]);
		
	}
	
	 // sorting of the 14 y values of the the y var final array .... 
	//sorting code
	
	//printf("\n\n\n");
	
		//mathValues.yValues[84][0]=yValue;
		
	for(i=0;i<85;i++)
	{
		
	//printf("\n\n mathValues.yValues[][]:%f ||",mathValues.yValues[i][0]);
		
	}
	
	//printf("\n\n\n\n");
	
	//linar interpolation y value
	
	//take before and after y values
	
	int yBefore=0;
	
	int yAfter=0;
	
	int yCurrent=0;
	
	double yHigh=0.0;
	
	double yLow=0.0;
	
for(i=0;i<85;i++)
{
	
if(yValue<mathValues.yValues[j][i])
 {
	 
yCurrent=i;
yBefore=i-1;
yAfter=i;
	 
if((i-1)<0)
  {
yBefore=0.0;
  }
  
yHigh=mathValues.yValues[j][i];
yLow=mathValues.yValues[j][i-1];
  
i=10000;//loop termination statement
  
 }
 
}

printf("\n ylow:%f yhigh:%f \n",yLow,yHigh);

//apply the linear interpolation formula	
		
	 yResult=((xValue-xLow)*(yHigh-yLow))/((xHigh-xLow)+yLow);

//save result to x^2 array
		
	mathValues.exToTheSquare[x2][0]=yResult;
	
	whileLoopRunTimes++;//while loop "life" counter ........  

         x2++;

         j++;
	
	if(whileLoopRunTimes==0)
	{
		
		printf("\n\n yValues while loop will end now !!! \n\n");
		
	}

	// end of while loop  
}while(whileLoopRunTimes<44);  // end of while loop  
// end of while loop  

		printf("\n while loop ::: end \n");

	//return 0;//end o main() class statement ... 

	for(i=0;i<44;i++)
	{
	
	printf("\n\n mathValues.exToTheSquare[%d][%d]:%f ||",i,0,mathValues.exToTheSquare[i][0]);
	
	}

//find the shortest # of the x^2 array and find it on the y values array
	
	double fin=0.0;
	fin=mathValues.exToTheSquare[0][0];
	
	int finPointer=1;
	
	for(i=0;i<44;i++)
	{
		
	if(fin>mathValues.exToTheSquare[i][0])
	{
		
		fin=mathValues.exToTheSquare[i][0];
		
		 finPointer=(i);
		
	}
		
	//printf("\n The smaller number is in the cell: %d \n",finPointer);
	
	}
	
	printf("\n\n\n The smaller number is in the cell: %d \n",finPointer);

//save the contents on a .txt file

columns=0;

FILE *f;

f = fopen("yDB.txt" , "w+");

if (f == NULL)
{
    printf("Error opening file!\n");
    exit(1);
}
		
	rows=0;
	
	columns=(int)sizeof(double)-2;
	
	for(i=0;i<84;i++)
	{
			
		  fprintf(f," %f ",mathValues.yValues[finPointer-1][i]);
		
		rows++;
		
		if((rows%6)==0)
		{
		
	//	fprintf(f,"\n");

		}
		  
	}
		
	//fprintf(f,"\n");
		
fclose(f);
	
	//save the contents on a .txt file
	
		    printf("\n\n File yDB.txt creation successful !!! \n\n");
		    
// confirmation of the saved contents on the .txt file
	
	f = fopen("x2.txt" , "w+");

if (f == NULL)
{
    printf("Error opening file!\n");
    exit(1);
}
	
	for(i=0;i<44;i++)
	{
			
		  fprintf(f," %f ",mathValues.exToTheSquare[i][0]);
		  
	}
		
fclose(f);
	
	//save the contents on a .txt file
	
		    printf("\n\n File x2.txt creation successful !!! \n\n");
		    
// confirmation of the saved contents on the .txt file

	
	printf("\n\n\n END OF MAIN CLASS !!! \n\n\n");

		printf("\n\n (-_-) \n\n");
	
		return 0;//end o main() class statement ... 
	
}

//==============================================================//included libraries
//
//
//
//
//
