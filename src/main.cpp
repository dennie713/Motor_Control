#include "../include/mainwindow.hpp"
#include "../include/Motion_Setting.h"
#include "../include/Mouse_Defines.h"

#include <QSplashScreen>
#include <QApplication>
#include <chrono>
#include <thread>
#include <QTextEdit>
#include <iostream>
#include <cstdlib>  // For std::atof
#include <limits>
#include <windows.h> // For Windows API functions
// Function to initialize console for input/output
void initializeConsole() {
    FreeConsole(); // Detach from any existing console
    AllocConsole(); // Allocate a new console
    AttachConsole(GetCurrentProcessId()); // Attch to the current process
    freopen("CON", "w", stdout); // Redirect satdout to the console
    freopen("CON", "w", stderr); // Redirect stderr to the console
    freopen("CON", "r", stdin); // Redirect stdin to the console
}

// void ControlSerial() {
//     MyThread():run();
//     MainWindow():
// }

int main(int argc, char *argv[]) {
    initializeConsole(); // Initialize the new console window
    // MainWindow mainWindow;

    // Prompt user for Vmax
    int Vmax = 0;
    std::cout << "Please input following parameter: \n";
    std::cout << "Input velocity(Vmax): ";
    while (!(std::cin >> motion.Parameter.Vmax)) {
        std::cin.clear(); // Clear the error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard invalid input
        std::cout << "Invalid input. Please enter a numeric value for Vmax: ";
    }
    // Prompt user for Amax
    int Amax = 0;
    std::cout << "Input acceleration(Amax): ";
    while (!(std::cin >> motion.Parameter.Amax)) {
        std::cin.clear(); // Clear the error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard invalid input
        std::cout << "Invalid input. Please enter a numeric value for Amax: ";
    }
    // Prompt user for Curvetype
    int CurveType = 0;
    std::cout << "Input CurveType: ";
    while (!(std::cin >> motion.Parameter.CurveType)) {
        std::cin.clear(); // Clear the error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard invalid input
        std::cout << "Invalid input. Please enter a numeric value for CurveType: ";
	}
	int MotionType = 0;
    std::cout << "Input MotionType: ";
    while (!(std::cin >> motion.Parameter.MotionType)) {
        std::cin.clear(); // Clear the error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard invalid input
        std::cout << "Invalid input. Please enter a numeric value for MotionType: ";
    }
    

    // Perform some checks or calculations here
    int error_code = 0;
  
    if (motion.Parameter.Vmax > 50 * CircleRad || motion.Parameter.Amax > 4500) {
        error_code = 3;
        std::cout << "Error code: " << error_code << "\n";
    } else {
        std::cout << "Vmax: " << motion.Parameter.Vmax << ", Amax: " << motion.Parameter.Amax << "\n";
    }


    // Wait for user input before exiting
    std::cout << "Press Enter to exit...";
    std::cin.ignore(); // Ignore the newline character left in the buffer
    std::cin.get(); // Wait for the Enter key press

    return 0;
}