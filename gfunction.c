#include "grep.h"
#include<string.h>
#include<stdlib.h>
#include<dirent.h>
#define RED   "\033[1m\033[31m"  
#define RESET "\x1B[0m"
#define BLU   "\x1B[34m"
#define MAG   "\x1B[35m"
#define GRN   "\x1B[32m"
void colorPrint(char* arr, char* a){	// takes each character of input string and prints it in colour	
	int j = 0;
	char t[100];
	while(arr[j]!='\0')
	{
		char * p=&arr[j];	//contains that part of line which is not being tested
		int len=strlen(a);
		strncpy(t,p,len);
		if(!strcmp(t,a))	//if matches 
		{
			while(len>0)
			{
				printf(RED "%c" RESET, arr[j]);
				len--;	
				j++;
			}
			j--;
		}
		else
			printf("%c", arr[j]); //if string of line does not match with given string then print as it is. 
		j++; // j indexed to next character.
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
	colorPrint(line,string);

}
void gfunction(FILE *fp, char *str,char *fname){
	int i = 0, c = 0;	
	char *line = NULL;
	size_t len = 0;
    	ssize_t read;
	char cline[1024];
	char *token;	
	if(qoption)
		exit(0);
	
	if(totalOp == 0 || (totalOp==1 && hoption) || (totalOp==1 && Hoption) || (totalOp == 1 && coption) || (totalOp==2 && coption && 		hoption)  || (totalOp==2 && coption && Hoption)){

		if(hoption)
			flag = 0;
		if(Hoption)
			flag = 1;
		if(fp){
			while ((read = getline(&line, &len, fp)) != -1){	//reads a line at a time
					if(strstr(line,str)!= NULL){
						if(coption)
							c++;
						else	
						printline(fname,line,str,flag,fp);
					}
			}
			if(coption){	//to print filenames in color when coption is used
				if (flag == 0)
					printf("%d\n",c);
				else if(flag != 0){
					printf(MAG "%s" RESET  , fname);
					printf(BLU ":" RESET);
					printf("%d\n",c);				

				}
					
			}
			fclose(fp);
		
		 }
			
	}
	else if((totalOp == 1 && ioption) ||(totalOp == 2 && ioption && coption)|| (totalOp == 2 && ioption && hoption) ||(totalOp == 2 && 		ioption && Hoption) || (totalOp ==3 && ioption && coption && (hoption || Hoption))){
		if(fp){

			if(hoption)
				flag = 0;
			if(Hoption)
				flag = 1;
			while ((read = getline(&line, &len, fp)) != -1){	//reads a line at a time
				if(strcasestr(line,str)){	
					if(coption)
						c++;
					else
						printline(fname,line,str,flag,fp);
					//printf("%s",line);
				}
		
			}
			if(coption){
				if (flag == 0)
					printf("%d\n",c);
				else if(flag != 0){
					printf(MAG "%s" RESET  , fname);
					printf(BLU ":" RESET);
					printf("%d\n",c);				

				}
					
			}
			fclose(fp);		
		}
	}
	else if((totalOp == 1 && voption) || (totalOp == 2 && voption && coption)|| (totalOp == 2 && voption && hoption)|| (totalOp == 2 && 		voption && Hoption) || (totalOp == 3 && voption && coption && (hoption || Hoption))){
		if(fp){

			if(hoption)
				flag = 0;
			if(Hoption)
				flag = 1;
			while ((read = getline(&line, &len, fp)) != -1){
				if(strstr(line,str) == NULL)
					if(coption)
						c++;
					else
						printline(fname,line,str,flag,fp);
					
			}
			if(coption){
				if (flag == 0)
					printf("%d\n",c);
				else if(flag != 0){
					printf(MAG "%s" RESET  , fname);
					printf(BLU ":" RESET);
					printf("%d\n",c);				

				}
					
			}
			fclose(fp);
		}
		
	}
	else if((totalOp == 1 && moption) || (totalOp == 2 && moption && coption)|| (totalOp == 2 && moption && hoption)|| (totalOp == 2 && 		moption && Hoption)||(totalOp == 3 && moption && coption && (hoption || Hoption))){
		if(fp){

			if(hoption)
				flag = 0;
			if(Hoption)
				flag = 1;
			while ((read = getline(&line, &len, fp)) != -1){	//reads a line at a time
				if(marg == i)
					break;
				if(strstr(line,str)!= NULL){
					//printf("%s",line);
					if(coption)
						c++;
					else
						printline(fname,line,str,flag,fp);
					i++;
				}
			}
			if(coption){
				if (flag == 0)
					printf("%d\n",c);
				else if(flag != 0){
					printf(MAG "%s" RESET  , fname);
					printf(BLU ":" RESET);
					printf("%d\n",c);				

				}
					
			}
			fclose(fp);	
		}
	}
	else if((totalOp == 1 && woption) ||(totalOp == 2 && woption && coption) ||(totalOp == 2 && woption && hoption)||(totalOp == 2 && 		woption && Hoption) || (totalOp == 3 && woption && coption && (hoption || Hoption))){
		if(fp){

			if(hoption)
				flag = 0;
			if(Hoption)
				flag = 1;
			while ((read = getline(&line, &len, fp)) != -1){
				strcpy(cline,line);
				token = strtok(cline," \n");
				while(token){
					if(!strcmp(token,str)){
						if(coption){
							c++;
							break;
						}
						else{
							printline(fname,line,str,flag,fp);
							break;
						}
					}			
					token = strtok(NULL," \n");
				}
			}
			if(coption){
				if (flag == 0)
					printf("%d\n",c);
				else if(flag != 0){
					printf(MAG "%s" RESET  , fname);
					printf(BLU ":" RESET);
					printf("%d\n",c);				

				}
					
			}
			fclose(fp);
		}
	}
	else if((totalOp == 2 && ioption && woption) || (totalOp == 3  && ioption && woption && (coption || hoption || Hoption)) || (totalOp 		== 4&& ioption && woption && coption && (hoption || Hoption))){	
		
		if(fp){

			if(hoption)
				flag = 0;
			if(Hoption)
				flag = 1;
			while ((read = getline(&line, &len, fp)) != -1){
				strcpy(cline,line);
				token = strtok(cline," \n");			
				while(token){
						if(!strcasecmp(token,str)){
							if(coption){
								c++;
								break;
							}
							else{
								printline(fname,line,str,flag,fp);
								break;
							}
						}
					        token = strtok(NULL," \n");
				}		
				
				
			}
			if(coption){
				if (flag == 0)
					printf("%d\n",c);
				else if(flag != 0){
					printf(MAG "%s" RESET  , fname);
					printf(BLU ":" RESET);
					printf("%d\n",c);				

				}
					
			}
			fclose(fp);
		}
	}

	else if((totalOp == 2 && ioption && voption) || (totalOp == 3 && ioption && voption && (coption || hoption || Hoption)) || (totalOp == 		4 && ioption && voption && coption && (hoption || Hoption))){
		if(fp){

			if(hoption)
				flag = 0;
			if(Hoption)
				flag = 1;
			while ((read = getline(&line, &len, fp)) != -1){	//reads a line at a time
				if(!strcasestr(line,str)){	
					if(coption)
						c++;
					else
						printline(fname,line,str,flag,fp);
					//printf("%s",line);
				}
		
			}
			if(coption){
				if (flag == 0)
					printf("%d\n",c);
				else if(flag != 0){
					printf(MAG "%s" RESET  , fname);
					printf(BLU ":" RESET);
					printf("%d\n",c);				

				}
					
			}
			fclose(fp);		
		}
	
	}	
	else if((totalOp == 2 && ioption && moption) || (totalOp ==3 && ioption && moption && (coption || hoption || Hoption)) || (totalOp ==4 		&& ioption && moption && coption && (hoption || Hoption))){
		if(fp){ 

			if(hoption)
				flag = 0;
			if(Hoption)
				flag = 1;
			while ((read = getline(&line, &len, fp)) != -1){	//reads a line at a time
				if(marg == i)
					break;
				else if(strcasestr(line,str)){
					//printf("%s",line);
					if(coption){
						c++;i++;
					}
					else{
						printline(fname,line,str,flag,fp);
						i++;
					}
					
				}

			}
			if(coption){
				if (flag == 0)
					printf("%d\n",c);
				else if(flag != 0){
					printf(MAG "%s" RESET  , fname);
					printf(BLU ":" RESET);
					printf("%d\n",c);				

				}
					
			}
			fclose(fp);	
		}

	}

	else if((totalOp == 2 && woption && voption) || (totalOp == 3 && woption && voption && (coption || hoption || Hoption)) || (totalOp == 		4 && woption && voption && coption && (hoption || Hoption))){
		if(fp){

			if(hoption)
				flag = 0;
			if(Hoption)
				flag = 1;
			while ((read = getline(&line, &len, fp)) != -1){
				strcpy(cline,line);
				token = strtok(cline," \n");			
				while(token){
						if(strcmp(token,str)){
							if(coption){
								c++;
								break;
							}
							else{
								printline(fname,line,str,flag,fp);
								break;
							}
						}
					        token = strtok(NULL," \n");
				}		
				
				
			}
			if(coption){
				if (flag == 0)
					printf("%d\n",c);
				else if(flag != 0){
					printf(MAG "%s" RESET  , fname);
					printf(BLU ":" RESET);
					printf("%d\n",c);				

				}
					
			}
			fclose(fp);
		}
	}

	else if((totalOp == 3 && woption && voption && ioption) || (totalOp == 4 && ioption && woption && voption && (coption || hoption ||	Hoption)) || (totalOp == 5 && ioption && voption && woption && coption && (hoption || Hoption))){  //????
		
		if(fp){

			if(hoption)
				flag = 0;
			if(Hoption)
				flag = 1;
			out4:
			while ((read = getline(&line, &len, fp)) != -1){
				strcpy(cline,line);
				token = strtok(cline," \n");			
				while(token){
						if(strcasecmp(token,str)){
							if(coption){
								c++;
								goto out4;
							}
							else{
								printline(fname,line,str,flag,fp);
								goto out4;
							}
						}
					        token = strtok(NULL," \n");
				}		
				
				
			}
			if(coption){
				if (flag == 0)
					printf("%d\n",c);
				else if(flag != 0){
					printf(MAG "%s" RESET  , fname);
					printf(BLU ":" RESET);
					printf("%d\n",c);				

				}
					
			}
			fclose(fp);
		}


	}
	else if((totalOp == 2 && woption && moption) || (totalOp == 3 && woption && moption && (coption || hoption || Hoption)) || (totalOp == 		4 && woption && moption && coption && (hoption || Hoption))){
		if(fp){
			if(hoption)
				flag = 0;
			if(Hoption)
				flag = 1;
			out:
			while ((read = getline(&line, &len, fp)) != -1){
				if(i == marg)
					break;
				strcpy(cline,line);
				token = strtok(cline," \n");
				while(token){
					if(strcmp(token,str) == 0){
						if(coption){
							c++;
							i++;
							goto out;
						}
						else{
							printline(fname,line,str,flag,fp);
							i++;
							goto out;
						}
					}			
					token = strtok(NULL," \n");
				
				}
				
				
			}
			if(coption){
				if (flag == 0)
					printf("%d\n",c);
				else if(flag != 0){
					printf(MAG "%s" RESET  , fname);
					printf(BLU ":" RESET);
					printf("%d\n",c);				

				}
					
			}
			fclose(fp);
		}
	}

	else if((totalOp == 3 && woption && moption && ioption) || (totalOp == 4 && woption && moption && ioption && (coption || hoption || 		Hoption)) || (totalOp == 5 && woption && moption && coption && ioption && (hoption || Hoption))){
		if(fp){

			if(hoption)
				flag = 0;
			if(Hoption)
				flag = 1;
			out1:
			while ((read = getline(&line, &len, fp)) != -1){
				if(i == marg)
					break;
				strcpy(cline,line);
				token = strtok(cline," \n");
				while(token){
					if(!strcasecmp(token,str)){
						if(coption){
							c++;
							i++;
							goto out1;
						}
						else{
							printline(fname,line,str,flag,fp);
							i++;
							goto out1;
						}
					}			
					token = strtok(NULL," \n");
				
				}
				
			}
			if(coption){
				if (flag == 0)
					printf("%d\n",c);
				else if(flag != 0){
					printf(MAG "%s" RESET  , fname);
					printf(BLU ":" RESET);
					printf("%d\n",c);				

				}
					
			}
			fclose(fp);
		}
	}
	else if((totalOp==2 && voption && moption) || (totalOp==3 && voption && moption && (coption || hoption || Hoption)) || (totalOp == 4 		&& voption && moption && coption && (hoption || Hoption))){
		if(fp){

			if(hoption)
				flag = 0;
			if(Hoption)
				flag = 1;
			while ((read = getline(&line, &len, fp)) != -1){
				if(marg == i)
					break;
				if(strstr(line,str) == NULL){
					if(coption){
						c++;
						i++;
					}
					else{
						printline(fname,line,str,flag,fp);
						i++;
					}
				}
					
			}
			if(coption){
				if (flag == 0)
					printf("%d\n",c);
				else if(flag != 0){
					printf(MAG "%s" RESET  , fname);
					printf(BLU ":" RESET);
					printf("%d\n",c);				

				}
					
			}
			fclose(fp);
		}
	}
	else if((totalOp==3 && voption && moption && ioption) || (totalOp==4 && voption && moption && ioption && (coption || hoption || 	Hoption)) || (totalOp == 5 && voption && moption && coption && ioption && (hoption || Hoption))){
		if(fp){

			if(hoption)
				flag = 0;
			if(Hoption)
				flag = 1;
			while ((read = getline(&line, &len, fp)) != -1){
				if(marg == i)
					break;
				if(!strcasestr(line,str)){
					if(coption){
						c++;
						i++;
					}
					else{
						printline(fname,line,str,flag,fp);
						i++;
					}
				}
					
			}
			if(coption){
				if (flag == 0)
					printf("%d\n",c);
				else if(flag != 0){
					printf(MAG "%s" RESET  , fname);
					printf(BLU ":" RESET);
					printf("%d\n",c);				

				}
					
			}
			fclose(fp);
		}
	}
	else if((totalOp == 3 && woption && voption && moption) || (totalOp==4 && woption && voption && moption && (coption || hoption || 		Hoption)) || (totalOp==5 && woption && voption && moption && coption && (hoption || Hoption))){
		if(fp){

			if(hoption)
				flag = 0;
			if(Hoption)
				flag = 1;
			out2:
			while ((read = getline(&line, &len, fp)) != -1){
				if(marg == i)
					break;
				strcpy(cline,line);
				token = strtok(cline," \n");
				while(token){
					if(strcmp(token,str) != 0){
						if(coption){
							c++;
							i++;
							goto out2;
						}
						else{
							printline(fname,line,str,flag,fp);
							i++;
							goto out2;
						}
					}			
					token = strtok(NULL," \n");
				}
				
			}
			if(coption){
				if (flag == 0)
					printf("%d\n",c);
				else if(flag != 0){
					printf(MAG "%s" RESET  , fname);
					printf(BLU ":" RESET);
					printf("%d\n",c);				

				}
					
			}
			fclose(fp);
		}		
	}
	if((totalOp == 4 && ioption && woption && voption && moption) || (totalOp ==5 && ioption && woption && voption && moption && (coption 		|| hoption || Hoption)) || (totalOp == 6 && ioption && moption && woption && voption && coption && (hoption || Hoption))){
		if(fp){

			if(hoption)
				flag = 0;
			if(Hoption)
				flag = 1;
			out3:
			while ((read = getline(&line, &len, fp)) != -1){
				if(marg == i)
					break;
				strcpy(cline,line);
				token = strtok(cline," \n");
				while(token){
					if(strcasecmp(token,str) != 0){
						if(coption){
							c++;
							i++;
							goto out3;
						}
						else{
							printline(fname,line,str,flag,fp);
							i++;
							goto out3;
						}
					}			
					token = strtok(NULL," \n");
				}
				
			}
			if(coption){
				if (flag == 0)
					printf("%d\n",c);
				else if(flag != 0){
					printf(MAG "%s" RESET  , fname);
					printf(BLU ":" RESET);
					printf("%d\n",c);				

				}
					
			}
			fclose(fp);
		}			
	}
}
void fopt(FILE *fp1,char *file){
	int i = 0, c = 0;	
	char *line1 = NULL;
	char *line2 = NULL;
	size_t len = 0;
    	ssize_t read;
	FILE *fp2 = fopen(file,"r");
	if(fp2){
		while((read = getline(&line1, &len, fp1)) != -1){
			while((read = getline(&line2, &len, fp2)) != -1){
				if((totalOp == 1 && foption) || (totalOp == 2 && foption && coption)){
					if(strstr(line2,line1)){
						if(coption){
							c++;
							break;						
						}
						else{
							printf(MAG "%s" RESET  , file);
							printf(BLU ":" RESET);
							printf(RED "%s" RESET,line2);
							break;
						}				
					}
				}
				else if((totalOp == 2 && foption && ioption) || (totalOp ==3 && foption && ioption && coption)){
					if(strcasestr(line2,line1)){
						if(coption){
							c++;
							break;
						}
						else{
							printf(MAG "%s" RESET  , file);
							printf(BLU ":" RESET);
							printf(RED "%s" RESET,line2);
							break;
						}				
					}
				}
			}
			fseek(fp2, 0, SEEK_SET);
			
		}	
		if(coption)
			printf("%d\n",c);
		fclose(fp1);
		fclose(fp2);

	}

}
