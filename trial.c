#include<stdio.h>
#include<string.h>
#include <unistd.h>
#include "grep.h"
int ioption = 0;
int roption = 0;
int voption = 0;
int foption = 0;
int woption = 0;
int coption = 0;
int moption = 0;
int boption = 0;
int qoption = 0;
int Hoption = 0;
int hoption = 0;
int totalOp = 0;
int marg;
void print_usage(){
	printf("Usage:grep [OPTION]... PATTERN [FILE]...\n");
}


int countOption(int argc,char *argv[]){
		int opt = 0;
		while ((opt = getopt(argc, argv, "i::H::h::v::qw::c::r::b::f::m:")) != -1) {
					    
				switch(opt) {
				    case 'i':
					    ioption++;
						printf("i");
					    totalOp++;
					    break;
				    case 'm':
					    marg = atoi(optarg);
					    moption++;
   					    totalOp++;
					    printf("m %d",marg);
					    break;
				    case 'H':
					    printf("H");
					    Hoption++;
					    totalOp++;
					    
					    break;
				    case 'h':
					    printf("h");
					    hoption++;
					    totalOp++;
					    break;
				    case 'v':
					    printf("v");
				            voption++;
					    totalOp++;
					    
					    break;
				    case 'q':
				            printf("q");
					    totalOp++;
  					    qoption++;
					    break;
				    case 'w':
				            printf("w");
					    totalOp++;
  					    woption++;
					    break;
				   case 'c':
				            printf("c");
					    totalOp++;
  					    coption++;
					    break;
				   case 'r':
				            printf("r");
					    totalOp++;
  					    roption++;
					    break;
				   case 'b':
				            printf("b");
					    totalOp++;
  					    boption++;
					    break;
				    case 'f':
				            printf("f");
					    totalOp++;
  					    roption++;
					    break;
				   
				}
	
	
	 		}


		return totalOp;
}

void fileOp(char *filename,char *string){
	FILE *fp = fopen(filename,"r");
	int i;
	
	if(!fp){
		fprintf(stderr, "grep: %s: No such file or directory\n", filename);
		return;
	}
	else{
		if(!totalOp){
			grep(fp,string,filename);	
		}
		if(qoption){
				qexit();
		}
		if (coption){
			count(fp,string);		
		}
		if(ioption){
			if(totalOp == 1)
				insensitive(fp,string,filename);
			else{
				for(i = 0;string[i];i++)
					string[i] = tolower(string[i]);	
			

			}	
			
		}
		if(voption){
				Vgrep(fp,string,filename);
		}
		if(moption){
				maxlines(fp,string,marg,filename);
		}
		if(Hoption){
				flag = 1;
				grep(fp,string,filename);
		}
		if(hoption){
				flag = 0;
				grep(fp,string,filename);
		}
		if(woption){
			wGrep(fp,string,filename);

		}
		if(boption){
			bflag = 1;
			grep(fp,string,filename);

		}
		
		
	}
}

int main(int argc,char *argv[]){
	int opt = 0, i = 0;
	char *in_fname = NULL;
	char *string;
	FILE *fp;
	size_t len = 0;
    	ssize_t read;
	if(argc < 3)
		print_usage();
	else{
		i = countOption(argc,argv);
		if(moption){
			i = i + 2;
			string = argv[i];
		}
		else{
			i = i + 1;
			string = argv[i];
		}
		if(roption){
			flag = 1;
			rGrep(string);
			return;
		}
		i = i + 1;
		if(!(argc == i + 1))
			flag = 1;
		while(i<argc){
			fileOp(argv[i], string);
			i++;		
		}
		
	}
	return 0;
		 
}
