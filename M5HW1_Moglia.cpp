// CSC 134
// M5HW1 - Gold
// Katherine Moglia
// 11/23/2026
// Menu based program that runs questions 1 through 5.
// Each question is in its own function, and main() has a menu
// that keeps looping until the user picks the exit option.

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// declare our functions
void question1();
void question2();
void question3();
void question4();
void question5();

int main() {

  int choice = 0;

  // keep showing the menu until the user picks 6 to exit
  while (choice != 6) {
    cout << endl;
    cout << "M5HW1 Menu" << endl;
    cout << "1. Average Rainfall" << endl;
    cout << "2. Volume of a Block" << endl;
    cout << "3. Roman Numerals" << endl;
    cout << "4. Geometry Calculator" << endl;
    cout << "5. Distance Traveled" << endl;
    cout << "6. Exit" << endl;
    cout << "Enter your choice (1-6): ";
    cin >> choice;

    // call the function the user picked
    if (choice == 1) {
      question1();
    }
    else if (choice == 2) {
      question2();
    }
    else if (choice == 3) {
      question3();
    }
    else if (choice == 4) {
      question4();
    }
    else if (choice == 5) {
      question5();
    }
    else if (choice == 6) {
      cout << "Goodbye!" << endl;
    }
    else {
      cout << "Invalid choice. Please enter a number from 1 to 6." << endl;
    }
  }

  return 0;
}

// Question 1 - average rainfall for three months
void question1() {
  string month1, month2, month3;
  double rain1, rain2, rain3;
  double average;

  cout << "Enter month: ";
  cin >> month1;
  cout << "Enter rainfall for " << month1 << ": ";
  cin >> rain1;

  cout << "Enter month: ";
  cin >> month2;
  cout << "Enter rainfall for " << month2 << ": ";
  cin >> rain2;

  cout << "Enter month: ";
  cin >> month3;
  cout << "Enter rainfall for " << month3 << ": ";
  cin >> rain3;

  // add them up and divide by 3.0
  average = (rain1 + rain2 + rain3) / 3.0;

  cout << fixed << setprecision(2);
  cout << "The average rainfall for " << month1 << ", " << month2
       << ", and " << month3 << " is " << average << " inches." << endl;

  // reset the formatting so the other questions aren't stuck at 2 decimals
  cout << defaultfloat << setprecision(6);
}

// Question 2 - volume of a block (width * length * height)
void question2() {
  double width, length, height, volume;

  cout << "Enter the width of the block: ";
  cin >> width;
  // input validation - no side can be zero or less
  while (width <= 0) {
    cout << "Width must be greater than zero. Enter the width: ";
    cin >> width;
  }

  cout << "Enter the length of the block: ";
  cin >> length;
  while (length <= 0) {
    cout << "Length must be greater than zero. Enter the length: ";
    cin >> length;
  }

  cout << "Enter the height of the block: ";
  cin >> height;
  while (height <= 0) {
    cout << "Height must be greater than zero. Enter the height: ";
    cin >> height;
  }

  volume = width * length * height;

  cout << "The volume of the block is " << volume << "." << endl;
}

// Question 3 - roman numerals for 1 through 10
void question3() {
  int num;

  cout << "Enter a number (1 - 10): ";
  cin >> num;

  // input validation - only accept 1 through 10
  while (num < 1 || num > 10) {
    cout << "Invalid number. Please enter a number from 1 to 10: ";
    cin >> num;
  }

  cout << "The Roman numeral version of " << num << " is ";

  switch (num) {
    case 1:  cout << "I";    break;
    case 2:  cout << "II";   break;
    case 3:  cout << "III";  break;
    case 4:  cout << "IV";   break;
    case 5:  cout << "V";    break;
    case 6:  cout << "VI";   break;
    case 7:  cout << "VII";  break;
    case 8:  cout << "VIII"; break;
    case 9:  cout << "IX";   break;
    case 10: cout << "X";    break;
  }

  cout << "." << endl;
}

// Question 4 - geometry calculator
void question4() {
  const double PI = 3.14159;
  int choice;
  double radius, length, width, base, height, area;

  cout << endl;
  cout << "Geometry Calculator" << endl;
  cout << endl;
  cout << "1. Calculate the area of a Circle" << endl;
  cout << "2. Calculate the area of a Rectangle" << endl;
  cout << "3. Calculate the area of a Triangle" << endl;
  cout << "4. Quit" << endl;
  cout << endl;
  cout << "Enter your choice (1-4): ";
  cin >> choice;

  if (choice == 1) {
    cout << "Enter the circle's radius: ";
    cin >> radius;
    if (radius < 0) {
      cout << "The radius cannot be less than zero." << endl;
    }
    else {
      area = PI * radius * radius;
      cout << "The area is " << area << endl;
    }
  }
  else if (choice == 2) {
    cout << "Enter the rectangle's length: ";
    cin >> length;
    cout << "Enter the rectangle's width: ";
    cin >> width;
    if (length < 0 || width < 0) {
      cout << "Only enter positive values for length and width." << endl;
    }
    else {
      area = length * width;
      cout << "The area is " << area << endl;
    }
  }
  else if (choice == 3) {
    cout << "Enter the length of the triangle's base: ";
    cin >> base;
    cout << "Enter the triangle's height: ";
    cin >> height;
    if (base < 0 || height < 0) {
      cout << "Only enter positive values for base and height." << endl;
    }
    else {
      area = base * height * 0.5;
      cout << "The area is " << area << endl;
    }
  }
  else if (choice == 4) {
    // quit - just goes back to the main menu
    cout << "Returning to the main menu." << endl;
  }
  else {
    cout << "The valid choices are 1 through 4. Run the program again and select one of those." << endl;
  }
}

// Question 5 - distance traveled for each hour
void question5() {
  double speed;
  int hours;

  cout << "What is the speed of the vehicle in mph? ";
  cin >> speed;
  // input validation - no negative speed
  while (speed < 0) {
    cout << "Speed cannot be negative. Enter the speed in mph: ";
    cin >> speed;
  }

  cout << "How many hours has it traveled? ";
  cin >> hours;
  // input validation - time has to be at least 1
  while (hours < 1) {
    cout << "Hours must be at least 1. Enter the hours traveled: ";
    cin >> hours;
  }

  cout << "Hour     Distance Traveled" << endl;
  cout << "--------------------------------" << endl;

  // loop through each hour and show the distance so far
  for (int i = 1; i <= hours; i++) {
    cout << setw(3) << i << setw(15) << speed * i << endl;
  }
}
