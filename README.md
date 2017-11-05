
Title of the project - Grep Command
Your name - Apeksha Mahesh Shrimali
MIS ID - 141703011
 
Syntax:-
       ./grep [OPTIONS] PATTERN [FILE...]

DESCRIPTION
       Created grep command that searches for the string in the file and prints the line containing the string.

Combined Options
	Combined options work with the syntax as
		 ./grep [-OPTION1] [-OPTION2] [-OPTION_N]  PATTERN [FILE...]

How project is developed -
	I have used the if else part to combine the options in a single function "gfunction". Also i have used the flags to mark and identify which options are combined. For the -f option i have designed the different function as it takes two files as input without taking the string as input.
	As some options take different number of options so that calculation is done in main part of grep.c file. 
	Functions :-
		1) int countOption(int argc,char *argv[]) 
			(In grep.c file)count the total number of options entered and set the flags for each option.
		2) void gfunction(FILE *fp, char *str,char *fname)
			(In gfunction.c) Implementation coding of each option is wriiten in it except for -f.
		3) void fopt(FILE *fp1,char *file)
			(In gfunction.c) Implementation coding of -f code.
OPTIONS
   
       -i, --ignore-case
              Ignore case distinctions in both the PATTERN and the input files(used strcasestr).

       -v, --invert-match
	      Invert the sense of matching, to select non-matching lines.

       -w, --word-regexp
	     Select only those lines containing matches that form whole words(used strtok). 

       -q, --quiet
	     Do not write anything to standard output. 
	     Exit immediately with zero status if any match is found, even if an error was detected.

       -c, --count
	     Suppress normal output; instead print a count of matching lines for each input file.

       -H, --with-filename 	
             Print the filename for each match.

       -h, --no-filename 	
             Suppress the prefixing of filenames on output when multiple files are searched.

       -m NUM, --max-count=NUM
	     Stop reading a file after NUM matching lines. 
       -f 
		matches a line from the first file to the second file and print that lines.
