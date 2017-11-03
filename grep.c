#include<stdio.h>
#include<string.h>
#include <unistd.h>
#include "grep.h"
/*ioption = 0;
roption = 0;
voption = 0;
foption = 0;
woption = 0;
coption = 0;
moption = 0;
boption = 0;
qoption = 0;
Hoption = 0;
hoption = 0;
totalOp = 0;*/

void print_usage(){
	printf("Usage:grep [OPTION]... PATTERN [FILE]...\n");
}


int countOption(int argc,char *argv[]){
		int opt = 0;
		while ((opt = getopt(argc, argv, "i::H::h::v::qw::c::r::b::f::m:")) != -1) {
					    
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
  					    boption++;
					    break;
				    case 'f':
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
		/*if(!totalOp){
			grep(fp,string,filename);	
		}
		if(qoption){
				qexit();
		}
		if (coption){
			if(totalOp == 1)
				count(fp,string);	
			else
				countop(fp,string,filename);
		}
		if(ioption){
			if(totalOp == 1)
				//insensitive(fp,string,filename);
				grep(fp,string,filename);
			else if(!woption && !voption && !moption)
				grep(fp,string,filename);
			/*else{
				for(i = 0;string[i];i++)
					string[i] = tolower(string[i]);	

			}*/	
			
		/*}
		if(woption){
			wGrep(fp,string,filename);

		}
		if(voption){
			if(totalOp == 1)
				Vgrep(fp,string,filename);
			else if(!woption && !moption)
				Vgrep(fp,string,filename);
		}
		if(moption){
				maxlines(fp,string,marg,filename);
		}
		if(Hoption){
			flag = 1;
			if(totalOp == 1){
				grep(fp,string,filename);
			}
		}
		if(hoption){
			flag = 0;
			if(totalOp == 1){
				grep(fp,string,filename);
			}
		}
		
		if(boption){
			bflag = 1;
			grep(fp,string,filename);

		}*/
		
		gfunction(fp,string,filename);
	}
	
}


/*int countop(FILE *fp, char *str,char *fname){
	if(ioption){
		printf("%d\n",cinsensitive(fp,str,fname));
	}
	else if(voption){
		printf("%d\n",CVgrep(fp,str,fname));
	}
}*/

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
			//rGrep(string);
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
