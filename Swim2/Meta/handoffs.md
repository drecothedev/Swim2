# Handoff summaries
### 12/03/2026 at University of Washington
I was able to make some good progress. I corrected majority of the prescedence issues and i'm confident that single line arithmetic should preserve pemdas and evaluate to a correct answer. 

#### Critical Issues: 
- program does not work once a new line is detected  // Completed
- Error reporting needs work 
#### Potential next steps: 
- Test how performance is effected with using exrended arithmetic equations
- implement a hadError method for the parser and track which line an errro occured on . 

## 12/06/26 
Date and time studied: 12:40
Completed changes: Updated error handling so now a line is reported on each type of error. Lexical analysis errors will now force main to exit before starting the parser. 
Build/clean/rebuild results: Errors are correctly reported. Tested with: 
2 + 3;
4 @ 3; 
Remaining submission requirements: add new features hopefully
Next small action: 
One thing I can now explain:
I can now explian how recursive descent works and how to report errors properly. 
