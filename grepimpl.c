#include "grep.h"
#include<string.h>
#include<stdlib.h>
#include<dirent.h>
#define RED   "\033[1m\033[31m"  
#define RESET "\x1B[0m"
#define BLU   "\x1B[34m"
#define MAG   "\x1B[35m"
#define GRN   "\x1B[32m"
void qexit(){
	exit(0);
}
void setClr(char* arr, char* a){	
	int j;
	char temp[100];
	for(j=0;arr[j]!='\0';j++)
	{
		char *p=&arr[j];
		int lenOfA=strlen(a);
		strncpy(temp,p,lenOfA);
		if(!strcmp(temp,a))
		{
			while(lenOfA>0)
			{
				printf(RED "%c" RESET, arr[j]);
				lenOfA--;	
				j++;
			}
			j--;
		}
		else
			printf("%c", arr[j]); 
	}
}

void printline(char *fname, char *line, char *string,int flag,FILE *fp){
	int fd;
  	char fd_path[255];
  	ssize_t n;
	char *filename = malloc(255);
	 
	 if(flag == 1){
		printf(MAG "%s" RESET  , fname);
			printf(BLU ":" RESET);
	 }
	if(bflag){
		printf(GRN "%ld" RESET  , ftell(fp));
		printf(BLU ":" RESET);
	}
	setClr(line,string);

}


void grep(FILE *fp, char *str,char *fname){
	char *line = NULL;
	size_t len = 0;
    	ssize_t read;
	if(fp){
		
		while ((read = getline(&line, &len, fp)) != -1 )	//reads a line at a time
			if(strstr(line,str)!= NULL){
				
				printline(fname,line,str,flag,fp);
				
			}
		
	}
	close(fp);
}
void count(FILE *fp, char *str){
	char *line = NULL;
	size_t len = 0;
    	ssize_t read;
	int c = 0;
	if(fp){
		while ((read = getline(&line, &len, fp)) != -1)	//reads a line at a time
			if(strstr(line,str)!= NULL){
				c++;
				
			}
		
	}
	printf("%d\n",c);
	close(fp);
}

void Vgrep(FILE *fp, char *str,char *fname){
	char *line = NULL;
	size_t len = 0;
    	ssize_t read;
	if(fp){
		while ((read = getline(&line, &len, fp)) != -1)	//reads a line at a time
			if(strstr(line,str) == NULL)
				printline(fname,line,str,flag,fp);		
	}
	close(fp);
}

/*void Hgrep(FILE *fp, char *str,char *fname){
	char *line = NULL;
	size_t len = 0;
    	ssize_t read;
	int fd;
  	char fd_path[255];
  	char * filename = malloc(255);
  	ssize_t n;

  	/*fd = fileno(fp);
  	sprintf(fd_path, "/proc/self/fd/%d", fd);
 	n = readlink(fd_path, filename, 255);
  	
  	filename[n] = '\0';
	if(fp){
		while ((read = getline(&line, &len, fp)) != -1)	//reads a line at a time
			if(strstr(line,str)!= NULL)
				printf("%s : %s",fname,line);
		
	}
	close(fp);
}*/


void insensitive(FILE *fp, char *str,char *fname){	// -i
	char *line = NULL;
	size_t len = 0;
    	ssize_t read;
	if(fp){
		while ((read = getline(&line, &len, fp)) != -1)	//reads a line at a time
			if(strcasestr(line,str))
				printline(fname,line,str,flag,fp);
				//printf("%s",line);
		
	}
	close(fp);
}
void maxlines(FILE *fp, char *str,int num,char *fname){	//-m
	int i = 0;	
	char *line = NULL;
	size_t len = 0;
    	ssize_t read;
	if(fp){
		while ((read = getline(&line, &len, fp)) != -1){	//reads a line at a time
			if(num == i)
				break;
			if(strstr(line,str)!= NULL){
				//printf("%s",line);
				printline(fname,line,str,flag,fp);
				i++;			
			}
			
		}	
	}
}
void rGrep(char *str){
	FILE *fp;
	DIR *d;
	struct dirent *dir;
  	d = opendir(".");
  	if (d)
  	{
	    while ((dir = readdir(d)) != NULL)
	    {
	     	fp = fopen(dir->d_name,"r");
		if(fp){
			
	     		grep(fp,str,dir->d_name);
		}
		else
		printf("not opened");
	    }

            closedir(d);
        }
}
void wGrep(FILE *fp, char *str,char *fname){

	char *line = NULL;
	char cline[1024];
	char *token;
	size_t len = 0;
    	ssize_t read;
	if(fp){
		
		while ((read = getline(&line, &len, fp)) != -1){
			strcpy(cline,line);
			token = strtok(cline," \n");
			
			while(token){
				if(!strcmp(token,str)){
					printline(fname,line,str,flag,fp);
					break;
				}			
				token = strtok(NULL," \n");
				
			}
		}
	}

}

