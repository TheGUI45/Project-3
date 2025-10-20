// Author: Nate Cowart
// Date: October 13, 2025
// Project: Corner Grocer Item Tracker
// Description: Header declaring the GroceryTracker class that loads item data,
//              tracks frequencies, and exposes reporting/histogram functions.
#ifndef GROCERYTRACKER_H
#define GROCERYTRACKER_H

#include <map>
#include <string>

/**
 * GroceryTracker class handles item frequency tracking for Corner Grocer
 * Provides functionality to read item data, track frequencies, and display results
 */
class GroceryTracker {
private:
    std::map<std::string, int> itemFrequency; // Map to store item names and their frequencies
    std::string inputFileName;                // Name of the input file
    std::string outputFileName;               // Name of the backup output file

    /**
     * Reads items from the input file and populates the frequency map
     */
    void readInputFile();

    /**
     * Creates a backup data file with item frequencies
     */
    void createBackupFile();

    /**
     * Trims leading and trailing whitespace from a string
     */
    static std::string trim(const std::string& s);

    /**
     * Normalizes an item name for consistent storage and lookup:
     * - Trims whitespace
     * - Converts to lowercase, then capitalizes first character (Proper Case)
     */
    static std::string normalizeItemName(const std::string& input);

public:
    /**
     * Constructor - initializes file names and loads data
     * @param inputFile - name of the input file containing item data
     * @param outputFile - name of the backup file to create
     */
    GroceryTracker(const std::string& inputFile, const std::string& outputFile);

    /**
     * Gets the frequency of a specific item
     * @param item - the item to search for
     * @return frequency count of the item (0 if not found)
     */
    int getItemFrequency(const std::string& item) const;

    /**
     * Displays all items with their numeric frequencies
     */
    void displayAllFrequencies() const;

    /**
     * Displays all items with histogram representation using asterisks
     */
    void displayHistogram() const;

    /**
     * Displays the main menu options
     */
    void displayMenu() const;

    /**
     * Runs the main program loop
     */
    void run();
};

#endif // GROCERYTRACKER_H