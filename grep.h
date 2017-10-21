#include<stdio.h>
/*int ioption = 0;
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
int flag = 0;*/
int flag;
int bflag;
void maxlines(FILE *fp, char *str,int num,char *fname);
void insensitive(FILE *fp, char *str,char *fname);
void grep(FILE *fp, char *str,char *fname);
void qexit();
void setClr(char* arr, char* a);
void printline(char *fname, char *line, char *string,int flag,FILE *fp);
void count(FILE *fp, char *str);
void Vgrep(FILE *fp, char *str,char *fname);
void rGrep(char *str);
void wGrep(FILE *fp, char *str,char *fname);

