#include<stdio.h>
#include<string.h>
#include <unistd.h>
#include "grep.h"

void print_usage(){
	printf("Usage:grep [OPTION]... PATTERN [FILE]...\n");
}


int countOption(int argc,char *argv[]){
		int opt = 0;
		while ((opt = getopt(argc, argv, "i::H::h::v::qw::c::r::b::f:m:")) != -1) {
					    
				switch(opt) {
				    case 'i':
					    ioption++;
					    ignoreCase = 1;
					    totalOp++;
					    break;
				    case 'm':
					    marg = atoi(optarg);
					    moption++;
   					    totalOp++;
					    break;
				    case 'H':
					    Hoption++;
					    totalOp++;
					    
					    break;
				    case 'h':
					    hoption++;
					    totalOp++;
					    break;
				    case 'v':
				            voption++;
					    totalOp++;
					    
					    break;
				    case 'q':
					    totalOp++;
  					    qoption++;
					    break;
				    case 'w':
					    totalOp++;
  					    woption++;
					    break;
				   case 'c':
					    totalOp++;
  					    coption++;
					    break;
				   case 'r':
					    totalOp++;
  					    roption++;
					    break;
				   case 'b':
					    totalOp++;
					    bflag = 1;
  					    boption++;
					    break;
				    case 'f':
					    totalOp++;
  					    foption++;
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
		gfunction(fp,string,filename);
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
		else if(!foption){
			i = i + 1;
			string = argv[i];
		}
		if(roption){
			flag = 1;
			//rGrep(string);
			return;
		}
		i = i + 1;
		if(!(argc == i + 1))
			flag = 1;
		if(foption){
			fp = fopen(argv[i],"r");
			if(fp){
				i++;
				while(i < argc){
					fopt(fp,argv[i]);	
					i++;			
				}
			}
			return;		
		}
		while(i<argc){
			fileOp(argv[i], string);
			i++;		
		}
		
	}
	return 0;
		 
}
