// Author: Nate Cowart
// Date: October 13, 2025
// Project: Corner Grocer Item Tracker
// Description: Implementation of GroceryTracker methods including file I/O,
//              frequency computation, menu loop, and formatted outputs.
#include "GroceryTracker.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <limits>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

/**
 * Constructor - initializes the GroceryTracker with file names
 * Automatically reads the input file and creates backup file
 */
GroceryTracker::GroceryTracker(const std::string& inputFile, const std::string& outputFile) 
    : inputFileName(inputFile), outputFileName(outputFile) {
    readInputFile();
    createBackupFile();
}

/**
 * Reads items from the input file and populates the frequency map
 * Each line in the file should contain one item name
 */
void GroceryTracker::readInputFile() {
    std::cout << "[Sales Data File Loading ....]" << std::endl;
    std::ifstream inputFile(inputFileName);
    std::string item;

    // Check if file opened successfully
    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open input file: " << inputFileName << std::endl;
        std::cout << "[Sales Data File Load FAILED]" << std::endl;
        return;
    }

    // Read each item from file and increment its frequency
    while (std::getline(inputFile, item)) {
        const std::string normalized = normalizeItemName(item);
        if (!normalized.empty()) {
            itemFrequency[normalized]++;
        }
    }

    inputFile.close();
    std::cout << "[Sales Data File Load SUCCESS]" << std::endl;
}

/**
 * Creates a backup data file with item frequencies
 * File format: ItemName Frequency (one per line)
 */
void GroceryTracker::createBackupFile() {
    std::ofstream outputFile(outputFileName);

    // Check if file opened successfully for writing
    if (!outputFile.is_open()) {
        std::cerr << "Error: Could not create backup file: " << outputFileName << std::endl;
        std::cout << "[Back-up File Save FAILED]" << std::endl;
        return;
    }

    // Write each item and its frequency to the backup file
    for (const auto& pair : itemFrequency) {
        outputFile << pair.first << " " << pair.second << std::endl;
    }

    outputFile.close();
    std::cout << "[Back-up File Saved]" << std::endl;
}

/**
 * Gets the frequency of a specific item (case-insensitive search)
 * @param item - the item to search for
 * @return frequency count of the item (0 if not found)
 */
int GroceryTracker::getItemFrequency(const std::string& item) const {
    const std::string searchItem = normalizeItemName(item);
    auto it = itemFrequency.find(searchItem);
    return (it != itemFrequency.end()) ? it->second : 0;
}

/**
 * Displays all items with their numeric frequencies
 * Items are displayed in alphabetical order
 */
void GroceryTracker::displayAllFrequencies() const {
    // Color-code severity: low (red), warning (yellow), stocked (green)
    const char* RESET  = "\x1b[0m";
    const char* RED    = "\x1b[31m";
    const char* YELLOW = "\x1b[33m";
    const char* GREEN  = "\x1b[32m";
    if (itemFrequency.empty()) {
        std::cout << "No items found." << std::endl;
        return;
    }

    // Display each item with its frequency (simple item count per line)
    for (const auto& pair : itemFrequency) {
        const int cnt = pair.second;
        const char* C = (cnt <= 2) ? RED : (cnt <= 5 ? YELLOW : GREEN);
        std::cout << C << pair.first << RESET << " "
                  << C << cnt << RESET << std::endl;
    }
}

/**
 * Displays all items with histogram representation using asterisks
 * Each asterisk represents one occurrence of the item
 */
void GroceryTracker::displayHistogram() const {
    const char* RESET  = "\x1b[0m";
    const char* NAMEC  = "\x1b[1;37m";   // bright white for item name
    const char* RED    = "\x1b[31m";
    const char* YELLOW = "\x1b[33m";
    const char* GREEN  = "\x1b[32m";
    if (itemFrequency.empty()) {
        std::cout << "No items found." << std::endl;
        return;
    }

    // Display each item with asterisks representing frequency
    for (const auto& pair : itemFrequency) {
        std::cout << NAMEC << pair.first << RESET << " ";
        // Print asterisks equal to the frequency, color-grading across the bar
        const int n = pair.second;
        for (int i = 0; i < n; ++i) {
            double ratio = (n > 0) ? (static_cast<double>(i + 1) / n) : 0.0;
            if (ratio <= (1.0 / 3.0)) {
                std::cout << RED << "*";
            } else if (ratio <= (2.0 / 3.0)) {
                std::cout << YELLOW << "*";
            } else {
                std::cout << GREEN << "*";
            }
        }
        std::cout << RESET << std::endl;
    }
}

/**
 * Displays the main menu options
 */
void GroceryTracker::displayMenu() const {
    std::cout << std::string(28, '-') << std::endl;
    std::cout << "----> Corner Grocer <----" << std::endl;
    std::cout << std::string(70, '=') << std::endl;
    std::cout << "1. Display frequency for a specific item" << std::endl;
    std::cout << "2. Display a list of all items and their frequencies" << std::endl;
    std::cout << "3. Display histogram of all items" << std::endl;
    std::cout << "4. Exit Application" << std::endl;
    std::cout << "Please enter your selection as a number 1-4: ";
}

/**
 * Runs the main program loop
 * Handles user input and menu navigation with input validation
 */
void GroceryTracker::run() {
    int choice = 0;
    std::string searchItem;

#ifdef _WIN32
    // Enable ANSI color sequences in Windows 10+ consoles (best effort)
    {
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hOut != INVALID_HANDLE_VALUE) {
            DWORD mode = 0;
            if (GetConsoleMode(hOut, &mode)) {
                mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
                SetConsoleMode(hOut, mode);
            }
        }
    }
#endif

    // Main program loop
    do {
        displayMenu();
        
        // Input validation for menu choice
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input! Please enter a number between 1-4." << std::endl;
            std::cin.clear(); // Clear error flags
            std::cin.ignore(10000, '\n'); // Ignore invalid input
            continue;
        }

        // Clear input buffer of the trailing newline to safely getline later
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                // Menu Option 1: Search for specific item frequency
                std::cout << "\nEnter the item name to search for: ";
                std::getline(std::cin, searchItem);

                // Normalize for consistent lookup
                searchItem = normalizeItemName(searchItem);
                if (!searchItem.empty()) {
                    int frequency = getItemFrequency(searchItem);
                    std::cout << "Frequency: " << frequency << std::endl;
                } else {
                    std::cout << "No item name entered." << std::endl;
                }
                break;

            case 2:
                // Menu Option 2: Display all frequencies
                displayAllFrequencies();
                break;

            case 3:
                // Menu Option 3: Display histogram
                displayHistogram();
                break;

            case 4:
                // Menu Option 4: Exit program
                std::cout << "\nThank you for using Corner Grocer Item Tracker!" << std::endl;
                std::cout << "Goodbye!" << std::endl;
                break;

            default:
                // Handle invalid menu choices
                std::cout << "Invalid choice! Please select a number between 1-4." << std::endl;
                break;
        }

        // Pause for user to read output (except on exit)
        if (choice != 4 && choice >= 1 && choice <= 3) {
            std::cout << "\nPress Enter to continue...";
            std::cin.get();
        }

    } while (choice != 4);
}

// -------------------------
// Helper functions (private)
// -------------------------

std::string GroceryTracker::trim(const std::string& s) {
    if (s.empty()) return s;
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

std::string GroceryTracker::normalizeItemName(const std::string& input) {
    std::string t = trim(input);
    if (t.empty()) return t;
    std::transform(t.begin(), t.end(), t.begin(), [](unsigned char c){ return static_cast<char>(std::tolower(c)); });
    t[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(t[0])));
    return t;
}