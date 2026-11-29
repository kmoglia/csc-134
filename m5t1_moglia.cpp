#include <iostream>
#include <string>
using namespace std;

// CSC 134
// M5T1 - Basic Functions
// Katherine Moglia
// 11/9/26

// Goal -
// Use one value returning function (formatAnswer)
// and one void function (printAnswer), and call both in main()

// declare our functions
string formatAnswer(int answer);
void printAnswer(string msg);

int main() {
    int answer = 5;
    string message;
    message = formatAnswer(answer);
    printAnswer(message);
    return 0;
}

// define functions
string formatAnswer(int answer) {
    // Make a nice looking string containing the answer
    string answerMessage;
    answerMessage = "The answer is ";
    answerMessage += to_string(answer);
    return answerMessage;
}

void printAnswer(string msg) {
    // display our message
    cout << msg << endl;
}
