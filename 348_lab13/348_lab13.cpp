/*
EECS 348 Lab 13
Debugging and Testing
Inputs: None, the inputs are hard coded 
Outputs: The correct and buggy function output. 
1 = true (student fails), and 0 = false (student passes).
-----------------------------
Collaborators: None
Author: Aaron Ammons
Date Created: 11/22/25



Question Answers
------------------------------------------------------------
1. Is there a fault in the program?
Yes, there is a fault in the program. The for-loop should 
start at index 0, but instead it starts at index 1. This 
means that the first lecture is skipped each time, which 
creates an incorrect count for absence. 


2. Test case that does NOT execute the fault:
Any attendance record that is valid must have a size of 10. 
Thus, the loop (which always starts at index 1), will 
always execute, so the fault is always executed. The line 
with the fault is inevitably reached for every valid input 
size. 


3. Test case that executes the fault but does NOT cause an error state:
Skipping index 0 will not change the outcome since index 0 was "1". 
Input: [1,0,0,0,1,1,1,1,1,1]
Buggy output: TRUE
Correct output: TRUE


4. Test case that causes an error state but NOT a failure:
The inside absence count is incorrect, but the final behavior is correct
Input: [0,1,1,1,1,1,1,1,1,1]
Buggy output: FALSE
Correct output: FALSE


5. Test case that results in failure:
Since the absence is ignored at index 0, the program will undercount the
absences and produce the incorrect final value that is returned. 
Input: [0,0,0,1,1,1,1,1,1,1]
Buggy output: FALSE
Correct output: TRUE
*/



#include <iostream>
#include <vector>
using namespace std; 


//original function containing bugs 
bool failLecture_buggy(const vector<int>& attendance_records) {
    int absent_count = 0;
    for (int i = 1; i < attendance_records.size(); ++i) {//location of fault (starts at index 1)
        absent_count += (attendance_records[i] == 0);
    }
    return absent_count >= 3;
}

//corrected function without bugs 
bool failLecture_correct(const vector<int>& attendance_records) {
    int absent_count = 0;
    for (int i = 0; i < attendance_records.size(); ++i){//correctly starts at index 0
        absent_count += (attendance_records[i] == 0);
    }
    return absent_count >= 3;
}

int main(){
    //test case 1: execute fault, no error state 
    vector<int> t1 = {1,0,0,0,1,1,1,1,1,1};
    cout << "Test 1 buggy: " << failLecture_buggy(t1) << endl;
    cout << "Test 1 correct: " << failLecture_correct(t1) << endl;
    cout << "-------------------------------\n";

    //test case 2: error state, no failure 
    vector<int> t2 = {0,1,1,1,1,1,1,1,1,1};
    cout << "Test 2 buggy: " << failLecture_buggy(t2) << endl;
    cout << "Test 2 correct: " << failLecture_correct(t2) << endl;
    cout << "-------------------------------\n";

     //test case 3: failure 
    vector<int> t3 = {0,0,0,1,1,1,1,1,1,1};
    cout << "Test 3 buggy: " << failLecture_buggy(t3) << endl;
    cout << "Test 3 correct: " << failLecture_correct(t3) << endl;
    cout << "-------------------------------\n";


    return 0;
}
