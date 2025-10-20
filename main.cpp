// Author: Nate Cowart
// Date: October 13, 2025
// Project: Corner Grocer Item Tracker
// Description: Program entry point; constructs GroceryTracker and runs the UI.
#include "GroceryTracker.h"
#include <iostream>

/**
 * Main function - Entry point for the Corner Grocer Item Tracking Program
 * Creates a GroceryTracker instance and runs the program
 */
int main() {
    try {
        // Create GroceryTracker instance with input and output file names
        GroceryTracker tracker("CS210_Project_Three_Input_File.txt", "frequency.dat");
        
        // Run the main program loop
        tracker.run();
        
    } catch (const std::exception& e) {
        // Handle any unexpected exceptions
        std::cerr << "An error occurred: " << e.what() << std::endl;
        std::cout << "Press Enter to exit...";
        std::cin.get();
        return 1;
    }

    return 0;
}