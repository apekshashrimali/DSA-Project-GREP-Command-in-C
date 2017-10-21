						GREP COMMAND


SYNOPSIS
       grep [OPTIONS] PATTERN [FILE...]
DESCRIPTION
       grep  searches the named input FILEs for lines containing a match to the given PATTERN. 
       By default, grep prints the matching lines.
OPTIONS
   Matching Control
       -i, --ignore-case
              Ignore case distinctions in both the PATTERN and the input files.  (-i is specified by POSIX.)

       -v, --invert-match
	      invert the sense of matching, to select non-matching lines.
       -b, --byte-offset
	     Print the byte offset within the input file before each line of output.

       -w, --word-regexp
	     Select only those lines containing matches that form whole words. 

       -r, --recursive
	     Read all files under each directory, recursively;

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
             If the input is standard input from a regular file, and NUM matching lines are output, grep ensures that the standard input is
             positioned to just after the last matching line before exiting, regardless of the presence of trailing context lines.  
