// ProjectTwo.cpp : Enhancement of the course planner program to use an AVL search tree for storing and searching courses.
//Richard Purtha
//11/19/2026

// Import necessary libraries for input/output, string manipulation, file handling, and data structures
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <limits>

// Include the header files for the Course structure and AVLTree class
#include "AVLTree.h"

//Use the standard namespace
using namespace std;

//Convert string to uppercase for consistent searching
void convertCase(string& toConvert) {

	//Loop through each character in the string
    for (unsigned int i = 0; i < toConvert.length(); i++) {

		//If the character is an alphabetic character
        if (isalpha(toConvert[i])) {

			//Convert the character to uppercase
            toConvert[i] = toupper(toConvert[i]);
        }
    }
}

//Tokenizes a line based on the comma delimiter into a vector of strings
vector<string> Tokens(const string& lineFeed) {
    vector<string> lineTokens;
    string token;
    stringstream stream(lineFeed);

    while (getline(stream, token, ',')) {
        lineTokens.push_back(token);
    }

    return lineTokens;
}

// Loads courses from a CSV file into the AVLTree
void loadCourses(const string& csvPath, AVLTree* courseList) {
    ifstream inFS(csvPath);

    if (!inFS.is_open()) {
        cout << "Error: Could not open course file: "
            << csvPath << endl;
        return;
    }

    string line;
    int loaded = 0;
    int skipped = 0;

    while (getline(inFS, line)) {
        if (line.empty()) {
            continue;
        }

        vector<string> tokens = Tokens(line);

        if (tokens.size() < 2 ||
            tokens[0].empty() ||
            tokens[1].empty()) {

            cout << "Skipping invalid course record: "
                << line << endl;

            ++skipped;
            continue;
        }

        Course course;
        course.courseNumber = tokens[0];
        course.courseTitle = tokens[1];

        for (size_t i = 2; i < tokens.size(); ++i) {
            if (!tokens[i].empty()) {
                course.prerequisites.push_back(tokens[i]);
            }
        }

        if (courseList->insert(course)) {
            ++loaded;
        }
        else {
            ++skipped;
        }
    }

    cout << "Loaded " << loaded
        << " course(s); skipped " << skipped
        << ". Total: " << courseList->size()
        << ". AVL height: " << courseList->height()
        << endl;
}

//Displays the course information
void displayCourse(Course course) {

	//Output course number and title followed by prerequisites preface
    cout << course.courseNumber << ", " << course.courseTitle << endl;
    cout << "Prerequisites: ";

	//Check if there are any prerequisites and output none if empty
    if (course.prerequisites.empty()) {

        cout << "none" << endl;
    }

	//Else output all prerequisites
    else {

		//Loop through each prerequisite
        for (unsigned int i = 0; i < course.prerequisites.size(); i++) {

			//Output the prerequisite
            cout << course.prerequisites.at(i);

			//If there are multiple prerequisites, put a comma between them
            if (course.prerequisites.size() > 1 && i < course.prerequisites.size() - 1) {

                cout << ", ";
            }
        }
    }

	//Output a new line at the end
    cout << endl;
}

//Waits for user to press enter before continuing
void wait_for_enter() {
    cout << "Press ENTER to continue..." << endl;

    // Wait for a new line character (Enter key press)
    cin.get();

}

//Main program execution starts here
int main(int argc, char* argv[]) {

    //Process command line arguments
    string csvPath, courseSearchKey;

    //Initialize all the variables
    Course course;
    bool valid;
    int choice = 0;

	//Process command line arguments to get csvPath and optional courseSearchKey
    switch (argc) {
    case 2:
        csvPath = argv[1];
        break;
    case 3:
        csvPath = argv[1];
        courseSearchKey = argv[2];
        break;
    default:
        //Assigns the default file if not provided or found from user input
        csvPath = "CS 300 ABCU_Advising_Program_Input.csv";
    }

	//Initialize the AVLTree to hold the course list
    AVLTree courseList;

	cout << "Welcome to the course planner!" << endl;

	//Main menu loop to continue until user exits
    while (choice != 9) {

		//Display the menu options
        cout << "Menu:" << endl;
        cout << "  1. Load Courses" << endl;
        cout << "  2. Display All Courses" << endl;
        cout << "  3. Find Course" << endl;
        cout << "  9. Exit" << endl;
        cout << "Enter choice: ";

		//Reset variables for each loop
        courseSearchKey = "";        
        string anyKey = " ";
        choice = 0;

		//Input validation and menu selection
        try {

			//Get user menu choice
            cin >> choice;

            // If user entered something invalid (like a letter)
            if (cin.fail()) {

                //Clear fail state
                cin.clear(); 

                //Discard the bad input
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

				//Output invalid input message
                cout << "Invalid input. Please enter a number from the menu." << endl;

				//Waits for user to press enter before continuing
                wait_for_enter();

                //Clears the cin operator of extra input or any errors generated by bad input, e.g., 'a'
                cin.ignore();

                //Clears the console to redraw a fresh menu after each operation is completed by the user
                system("cls");

                //Restart the menu loop
                continue;   
            }

            //Validate numeric input
            if (!((choice > 0 && choice < 4) || choice == 9)) {

				//Output invalid choice message
                cout << choice << " is not a valid option. Please select one of the available options." << endl;

				//Waits for user to press enter before continuing
                wait_for_enter();

                //Clears the cin operator of extra input or any errors generated by bad input, e.g., 'a'
                cin.ignore();

                //Clears the console to redraw a fresh menu after each operation is completed by the user
                system("cls");

				//Restart the menu loop
                continue;
            }

			//Process the valid menu choice
            switch (choice) {
				//Load Courses based on user provided csvPath
            case 1:

				//Clears the input buffer
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

				//Prompts user for csvPath then gets full line including spaces
				cout << "Please enter the csv path to the course file: " << endl;
				getline(cin, csvPath); 

                //Complete the method call to load the courses
                loadCourses(csvPath, &courseList);

				//Waits for user to press enter before continuing
                wait_for_enter();

				//Exit case
                break;
            
			//Display all courses in order
            case 2:

				//Output preface message
                cout << "Here is a sample schedule:" << endl;

				// Output all courses in order using the inOrder traversal method of the AVLTree
                courseList.inOrder([](const Course& course) {
                    cout << course.courseNumber
                        << ", " << course.courseTitle
                        << endl;
                    });

				//Waits for user to press enter before continuing
                wait_for_enter();

				//Exit case
                break;

				// Search for a course based on user input
				// Case enclosed in braces to allow variable declarations within the case
            case 3: {

                //Prompt user for course to search
                cout << "\nWhat course would you like to search for? " << endl;
                cin >> courseSearchKey;

                //Converts the case of the user input for consistent searching
                convertCase(courseSearchKey);

                // Search for the course in the AVLTree using the search method
                const Course* foundCourse = courseList.search(courseSearchKey);

                // If the course is found, display the course information
                if (foundCourse != nullptr) {
                    displayCourse(*foundCourse);
                }
                // If the course is not found, output a message indicating that
                else {
                    cout << "\nCourse ID " << courseSearchKey << " not found." << endl;
                }

                //Waits for user to press enter before continuing
                wait_for_enter();

                //Exit case
                break;
            }

			//Exit the program
            case 9:

				//Exit case
                break;

			//Validation catch for invalid menu choice
            default:

				//Should not reach here due to prior validation, but just in case
                throw 2;
            }
        }

		//Validation
        catch (int err) {

			//Output invalid choice message
            cout << choice << " is not a valid option. Please select one of the available options." << endl;
            
			//Waits for user to press enter before continuing
            wait_for_enter();
        }

        //Clears the cin operator of extra input or any errors generated by bad input, e.g., 'a'
        cin.ignore();

		//Clears the console to redraw a fresh menu after each operation is completed by the user
        system("cls");
    }

	//Output exit message
    cout << "Thank you for using the course planner!" << endl;

	//Free the memory used by the binary search tree
    return 0;
}
