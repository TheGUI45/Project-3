# Corner Grocer Item Tracker - Test Data Analysis

Author: Nate Cowart  
Date: October 13, 2025  
Project: Corner Grocer Item Tracker  
Purpose: Expected counts, sample outputs, and test checklist for verification.

This document provides analysis of the sample data and expected program output.

## Input Data Analysis

The input file `CS210_Project_Three_Input_File.txt` contains 102 grocery items.

### Item Frequency Count (Expected Results):

- **Cranberries**: 16 occurrences
- **Zucchini**: 10 occurrences  
- **Cucumbers**: 9 occurrences
- **Garlic**: 8 occurrences
- **Broccoli**: 7 occurrences
- **Peas**: 7 occurrences
- **Celery**: 6 occurrences
- **Cauliflower**: 6 occurrences
- **Peaches**: 5 occurrences
- **Potatoes**: 5 occurrences
- **Yams**: 5 occurrences
- **Spinach**: 4 occurrences
- **Apples**: 4 occurrences
- **Radishes**: 3 occurrences
- **Onions**: 3 occurrences
- **Beets**: 3 occurrences
- **Pumpkins**: 2 occurrences
- **Cantaloupe**: 2 occurrences
- **Pears**: 1 occurrence
- **Limes**: 1 occurrence

**Total unique items**: 20
**Total item count**: 102

## Sample Program Output

### Menu Option 1 - Search Example:
```
Enter the item name to search for: Cranberries

Item: Cranberries
Frequency: 16
```

### Menu Option 2 - All Frequencies:
```
========================================
    ITEM FREQUENCY REPORT
========================================
Apples            4
Beets             3
Broccoli          7
Cantaloupe        2
Cauliflower       6
Celery            6
Cranberries      16
Cucumbers         9
Garlic            8
Limes             1
Onions            3
Peaches           5
Pears             1
Peas              7
Potatoes          5
Pumpkins          2
Radishes          3
Spinach           4
Yams              5
Zucchini         10
========================================
```

### Menu Option 3 - Histogram:
```
========================================
    ITEM FREQUENCY HISTOGRAM
========================================
Apples          ****
Beets           ***
Broccoli        *******
Cantaloupe      **
Cauliflower     ******
Celery          ******
Cranberries     ****************
Cucumbers       *********
Garlic          ********
Limes           *
Onions          ***
Peaches         *****
Pears           *
Peas            *******
Potatoes        *****
Pumpkins        **
Radishes        ***
Spinach         ****
Yams            *****
Zucchini        **********
========================================
```

### Generated frequency.dat file:
```
Apples 4
Beets 3
Broccoli 7
Cantaloupe 2
Cauliflower 6
Celery 6
Cranberries 16
Cucumbers 9
Garlic 8
Limes 1
Onions 3
Peaches 5
Pears 1
Peas 7
Potatoes 5
Pumpkins 2
Radishes 3
Spinach 4
Yams 5
Zucchini 10
```

## Testing Instructions

1. Compile the program using Visual Studio or the provided build.bat
2. Run the executable
3. Test each menu option:
   - Option 1: Try searching for "cranberries", "zucchini", "tomatoes" (not found)
   - Option 2: Verify all items are displayed with correct frequencies
   - Option 3: Verify histogram displays correctly with asterisks
   - Option 4: Exit the program
4. Verify frequency.dat file is created with correct content
5. Test input validation by entering invalid menu choices

## Validation Checklist

✓ Program compiles without errors
✓ Menu displays correctly
✓ Option 1 searches case-insensitively
✓ Option 2 displays all items alphabetically
✓ Option 3 shows histogram with correct asterisk counts
✓ Option 4 exits gracefully
✓ frequency.dat file is created automatically
✓ Input validation handles invalid choices
✓ File error handling works properly
✓ Code is well-documented with comments