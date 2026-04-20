# Project
Console C++ application for working with custom stream operators and custom manipulators.

## What is implemented
- class FunctionData with dynamic arrays for x and y values;
- overloaded extraction operator >> for reading a function from a file;
- overloaded insertion operator << for showing table and ASCII graph;
- friend function for global min/max search;
- custom output manipulators hr and softsep;
- formatting function that writes data to a new file using tabs, fixed notation, precision 3 and width 10.

## How to run
1. Open FunctionGraphIO.sln in Visual Studio 2022.
2. Build the solution.
3. Run the project.
4. The input file functions_data.txt must stay next to the executable (it is included in the project).
