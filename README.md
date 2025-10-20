# Corner Grocer Item Tracker

Author: Nate Cowart  
Date: October 13, 2025  
Project: Corner Grocer Item Tracker  
Purpose: Guide for building, running, and understanding the project structure.

## Project Overview
This C++ program analyzes grocery item purchase frequency data for the Corner Grocer store. It reads item data from a text file and provides various ways to view and analyze the frequency of item purchases.

## Features
- **Menu Option 1**: Search for specific item and display its frequency
- **Menu Option 2**: Display all items with their numeric frequencies
- **Menu Option 3**: Display frequency histogram using asterisks
- **Menu Option 4**: Exit the program
- **Automatic Backup**: Creates frequency.dat backup file on startup

## Files Included
- `main.cpp` - Main program entry point
- `GroceryTracker.h` - Header file with class declaration
- `GroceryTracker.cpp` - Implementation of GroceryTracker class
- `CS210_Project_Three_Input_File.txt` - Input data file with grocery items
- `CornerGrocerTracker.vcxproj` - Visual Studio project file
- `Makefile` - Alternative compilation using g++
- `README.md` - This documentation file

## Compilation Instructions

### Using Visual Studio
1. Open `CornerGrocerTracker.vcxproj` in Visual Studio
2. Build the solution (Ctrl+Shift+B)
3. Run the program (F5 or Ctrl+F5)

### Using g++ Compiler
```bash
# Compile using Makefile (Linux/macOS or MSYS2 MinGW)
make

# Or compile manually
g++ -std=c++11 -Wall -Wextra -O2 -o CornerGrocerTracker main.cpp GroceryTracker.cpp
```

### Using Windows (PowerShell or CMD)
```powershell
# If using MSVC (run from a "Developer Command Prompt for VS")
./build.bat

# If using MinGW-w64 g++
g++ -std=c++11 -Wall -Wextra -O2 -o CornerGrocerTracker.exe main.cpp GroceryTracker.cpp

# Run
./CornerGrocerTracker.exe
```

## Running the Program
1. Ensure `CS210_Project_Three_Input_File.txt` is in the same directory as the executable
2. Run the compiled program
3. Follow the on-screen menu prompts

## Program Design

### Class Structure
The program uses object-oriented design with a single `GroceryTracker` class that encapsulates all functionality:

#### Private Members:
- `std::map<std::string, int> itemFrequency` - Stores item names and frequencies
- `std::string inputFileName` - Input file name
- `std::string outputFileName` - Backup file name
- `void readInputFile()` - Reads and processes input data
- `void createBackupFile()` - Creates backup frequency.dat file

#### Public Members:
- `GroceryTracker(inputFile, outputFile)` - Constructor
- `int getItemFrequency(item)` - Returns frequency of specific item
- `void displayAllFrequencies()` - Shows all items with numeric frequencies
- `void displayHistogram()` - Shows histogram with asterisks
- `void displayMenu()` - Displays menu options
- `void run()` - Main program loop

### Key Design Features
1. **Error Handling**: Input validation and file operation error checking
2. **User-Friendly Interface**: Clear menus and formatted output
3. **Case-Insensitive Search**: Consistent item name formatting
4. **Automatic Backup**: Creates frequency.dat file without user intervention
5. **Memory Efficient**: Uses std::map for O(log n) lookups
6. **Professional Formatting**: Aligned output with decorative borders

### Input Validation
- Menu choice validation with error messages
- File operation error handling
- Empty input handling
- Invalid character input protection

## Sample Output

### Menu Display
```
==================================================
         CORNER GROCER ITEM TRACKER
==================================================
1. Search for item frequency
2. Display all item frequencies
3. Display frequency histogram
4. Exit program
==================================================
```

### Frequency Report Example
```
Apples 4
Beets 3
Broccoli 7
Cantaloupe 2
...
```

### Histogram Example
```
Apples ****
Beets ***
Broccoli *******
Cantaloupe **
...
```

## Generated Files
- `frequency.dat` - Backup file created automatically containing item frequencies
- `CornerGrocerTracker.exe` - Compiled executable (Windows)
- `CornerGrocerTracker` - Compiled executable (Linux/Mac)

## Technical Specifications
- **Language**: C++11 or later
- **Compiler**: Visual Studio MSVC, g++, or clang++
- **Platform**: Windows, Linux, macOS
- **Dependencies**: Standard C++ library only
- **Memory Usage**: Minimal - uses efficient std::map container

## Author
Created for CS-210 Programming Languages course
Chada Tech - Corner Grocer Project

## Project Reflection

1) Summarize the project and what problem it was solving.
- This app ingests a daily purchase log and computes how often each grocery item is bought. Corner Grocer can use the resulting frequencies to optimize store layout and inventory by identifying high‑ and low‑demand items. The program offers three views: frequency for a specific item, a full list of all item frequencies, and a text‑based histogram.

2) What did you do particularly well?
- Clear separation of concerns in a small, cohesive class; robust input normalization (trimming and case handling) for accurate lookups; simple, readable console UI with validation; and automatic creation of a `frequency.dat` backup that mirrors the in‑memory map.

3) Where could you enhance your code? How would these improvements help?
- Input sourcing: Add a configurable file path (CLI arg or settings) to avoid working‑directory issues. This improves usability and reduces runtime errors.
- Testing: Introduce a small unit test harness for the normalization and frequency logic to prevent regressions.
- Performance: For very large logs, switch to `reserve` on unordered_map (if order doesn’t matter) to improve insert/lookup throughput.
- Logging: Gate status output (load/success/save) behind a verbose flag to keep production runs quiet and debugging runs informative.

4) Which pieces were most challenging, and how did you overcome them? What tools/resources help now?
- Ensuring consistent user experience across environments (e.g., Visual Studio vs. terminal). I normalized item names and added user‑friendly validation to make results predictable. Resources that helped: C++ reference for I/O and containers, Visual Studio project settings for working directories, and simple console I/O patterns.

5) What skills transfer to other projects or courses?
- Reading structured text input robustly; mapping problems to the right STL container; designing minimal, focused classes; handling user input safely; and writing clear documentation/readmes for classmates, instructors, or collaborators.

6) How did you make the program maintainable, readable, and adaptable?
- Meaningful names, inline comments, and compact methods; const‑correct interfaces for read‑only actions; single‑responsibility helpers (`readInputFile`, `createBackupFile`, `normalizeItemName`); and outputs that are straightforward to modify without touching core logic. These choices make the program easy to extend (e.g., alternate outputs, different input sources) with low risk.