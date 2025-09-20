/*
 *  RPNCalc.cpp
 *  Louis Nicoloro
 *  March 20, 2025
 *
 *  CS 15 Proj 2 Calc-you-later
 *
 *  RPNCalc class implimentation
 *
 */

#include <string>
#include <cstdio>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <fstream>
#include <limits>

#include "RPNCalc.h"
#include "parser.h"


using namespace std;

/*
 * Name: got_int 
 * Purpose:    determines whether a string contains an encoding of an
 *             integer value and loads said integer into an integer
 *             variable whose address has been passed to this function.
 *             An integer encoding contains an optional sign and
 *             a sequence of digits.  Extraneous whitespace is
 *             ignored.
 * Parameters: s contains a string that might encode an integer.
 *             resultp contains the address of an integer variable to
 *             store the integer from s in, should the conversion
 *             succeed.
 *             can be parsed from said string
 * Returns:    true if an integer was successfully parsed from the
 *             provided string;
 *             false otherwise (s did not contain a valid integer
 *             encoding)
 * Effects:    *resultp will be set the integer value encoded by s
 *             on success; otherwise it is undetermined (may be set
 *             if there are extra characters after digits)
 *
 * Author: Mark A. Sheldon, Tufts University, Fall 2016
 * Note to students: you do not have to modify this comment!
 */
bool RPNCalc::got_int(string s, int *resultp)
{
    char extra;  /* Holds first non-whitespace character after integer */
                 /* Should not match anything:  want "3." to fail      */
    return sscanf(s.c_str(), " %d %c", resultp, &extra) == 1;
}

/* run
 * Purpose: passes cin to runHelper function
 * Parameters: nothing
 * Returns: nothing
 * Effects: passes cin to runHelper function
 */
void RPNCalc::run() {
    runHelper(cin);
}

/* runHelper
 * Purpose: initializes the RPNCalc class and takes input from an istream to 
            call the various functions of RPNCalc. 
 * Parameters: istream &ss
 * Returns: nothing
 * Effects: Initializes the RPCalc class, compares input to the various
 *          commands and calls a method of the RPNCalc class based on the 
 *          command. If the command quit is input the stop element of the 
 *          RPNCalc object is set to true to exit the while loop. This method
 *          is used so that nested runHelper() functions can all be exited.
 */
void RPNCalc::runHelper(istream &ss) {
    string temp;
    try {
    while (ss >> temp) {
        int number;

        if (temp == "quit") {
            this->stop = true;
            return;
        }
        else if (temp == "#t") {
            pushTrue();
        }
        else if (temp == "#f") {
            pushFalse();
        }
        else if (got_int(temp, &number)) {
            pushInt(number);
        }
        else if (temp == "not") {
            boolSwitch();
        }
        else if (temp == "print") {
            print(cout);
        }
        else if (temp == "clear") {
            clear();
        }
        else if (temp == "drop") {
            drop();
        }
        else if (temp == "dup") {
            dup();
        }
        else if (temp == "swap") {
            swap();
        }
        else if (temp == "+") {
            plus();
        }
        else if (temp == "-") {
            minus();
        }
        else if (temp == "*") {
            times();
        }
        else if (temp == "/") {
            divide();
        }
        else if (temp == "mod") {
            mod();
        }
        else if (temp == "<") {
            less();
        }
        else if (temp == ">") {
            more();
        }
        else if (temp == "<=") {
            lessEq();
        }
        else if (temp == ">=") {
            moreEq();
        }
        else if (temp == "==") {
            equivalent();
        }
        else if (temp == "{") {
            try {
                Datum d{parseRString(ss)};
                stack.push(d);
            } catch (invalid_argument &e) {
                cerr << e.what() << endl;
            }
        }
        else if (temp == "exec") {
            exec();
        }
        else if (temp == "if") {
            commandIf();
        }
        else if (temp == "file") {
            file();
        }
        else {
            cerr << temp << ": unimplemented" << endl;
        }

        if (stop) {
            return;
        }
    } 
    } catch (runtime_error &e) {
        cerr << e.what() << endl;
    } catch (invalid_argument &e) {
        cerr << e.what() << endl;
    }
}

/* pushTrue
 * Purpose: pushes a Datum with bool True onto the stack
 * Parameters: nothing
 * Returns: nothing
 * Effects: creates Datum and pushes it onto the stack
 */
void RPNCalc::pushTrue() {
    Datum d(true);
    stack.push(d);
}

/* pushFalse
 * Purpose: pushes a Datum with bool False onto the stack
 * Parameters: nothing
 * Returns: nothing
 * Effects: creates Datum and pushes it onto the stack
 */
void RPNCalc::pushFalse() {
    Datum d(false);
    stack.push(d);
}

/* pushInt
 * Purpose: pushes a Datum with int onto the stack
 * Parameters: int
 * Returns: nothing
 * Effects: creates Datum with specified int and pushes it onto the stack
 */
void RPNCalc::pushInt(int n) {
    Datum d(n);
    stack.push(d);
}

/* print
 * Purpose: prints out datum at top of stack without popping
 * Parameters: output
 * Returns: nothing
 * Effects: cconverts top Datum to str and prints to specified output
 */
void RPNCalc::print(ostream &output) {
    try {
        output << stack.top().toString() << endl;
    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* boolSwitch
 * Purpose: if top of stack is a bool switches with opposite bool
 * Parameters: nothing
 * Returns: nothing
 * Effects: if top Datum is not a bool throws error, otherwise calls pop()
 *          then calls pushTrue or pushFalse. Catches thrown error and sends
 *          error message to cerr.
 */
void RPNCalc::boolSwitch() {
    try {
        if (stack.isEmpty()) {
            throw runtime_error("empty_stack");
        }
        else if (not stack.top().isBool()) {
            throw invalid_argument("top of stack not boolean");
        }
        else if (stack.top().toString() == "#t") {
            stack.pop();
            pushFalse();
        } 
        else {
            stack.pop();
            pushTrue();
        }
    } catch (invalid_argument &e) {
        cerr << "Error: " << e.what() << endl;
    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* clear
 * Purpose: makes stack empty
 * Parameters: nothing
 * Returns: nothing
 * Effects: calls clear to empty the stack
 */
void RPNCalc::clear() {
    stack.clear();
}

/* drop
 * Purpose: pops top element
 * Parameters: nothing
 * Returns: nothing
 * Effects: tries to call pop() to remove top element, catches error thrown if
 *          stack is empty.
 */
void RPNCalc::drop() {
    try {
        stack.pop();
    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* dup
 * Purpose: duplicates top element on the stack
 * Parameters: nothing
 * Returns: nothing
 * Effects: uses copy constructor to copy top element then pushed the copy
 *          onto the stack
 */
void RPNCalc::dup() {
    try {
        Datum d{stack.top()};
        stack.push(d);
    }
    catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* swap
 * Purpose: swaps the positions of the top two elements of the stack
 * Parameters: nothing
 * Returns: nothing
 * Effects: tries calling returnTop() twice to store the top two elements of
 *          the stack as Datum, then pushes both elements onto the stack in 
 *          reversed order, catches error if stack is empty and sends error 
 *          message to cerr.
 */
void RPNCalc::swap() {
    try {
        Datum d1 = returnTop();
        Datum d2 = returnTop();
        stack.push(d1);
        stack.push(d2);
    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* plus
 * Purpose: pops top two elements and pushes sum to stack
 * Parameters: nothing
 * Returns: nothing
 * Effects: tries calling returnTop() twice to store the top two elements of
 *          the stack as Datum before converting to ints, then pushes the sum 
 *          of both elements onto the stack, catches error if stack is empty or
 *          if the top two Datum are not int and sends error message to cerr.
 */
void RPNCalc::plus() {
    
    try {
        Datum d2 = returnTop();
        Datum d1 = returnTop();
        int n1 = d1.getInt();
        int n2 = d2.getInt();
        pushInt(n1 + n2);
    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* minus
 * Purpose: subtracts the top int on the stack from the second to top
 * Parameters: nothing
 * Returns: nothing
 * Effects: tries calling returnTop() twice to store the top two elements of
 *          the stack as Datum before converting to ints, then pushes the 
 *          result of the second from the top int minus the top int onto the 
 *          stack, catches error if stack is empty or if top two Datum are not
 *          int and sends error message to cerr.
 */
void RPNCalc::minus() {
    try {
        Datum d2 = returnTop();
        Datum d1 = returnTop();
        int n1 = d1.getInt();
        int n2 = d2.getInt();
        pushInt(n1 - n2);
    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* times
 * Purpose: multiplies top two elements and pushes product to stack
 * Parameters: nothing
 * Returns: nothing
 * Effects: tries calling returnTop() twice to store the top two elements of
 *          the stack as Datum, then pushes the product of both elements onto
 *          the stack, catches error if stack is empty or if the top two Datum
 *          are not int and sends error message to cerr.
 */
void RPNCalc::times() {
    try {
        Datum d2 = returnTop();
        Datum d1 = returnTop();
        int n1 = d1.getInt();
        int n2 = d2.getInt();
        pushInt(n1 * n2);
    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* divide
 * Purpose: divides second from the top int by the top int
 * Parameters: nothing
 * Returns: nothing
 * Effects: tries calling returnTop() twice to store the top two elements of
 *          the stack as Datum before converting to ints, then pushes the 
 *          result of dividing the second from the top int by the top int onto
 *          the stack, catches error if stack is empty or if top two Datum are
 *          not int and sends error message to cerr.
 */
void RPNCalc::divide() {
    try {
        Datum d2 = returnTop();
        Datum d1 = returnTop();
        int n1 = d1.getInt();
        int n2 = d2.getInt();
        pushInt(n1 / n2);
    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* mod
 * Purpose: returns the remainder of the second to the top int divided by the
            top int
 * Parameters: nothing
 * Returns: nothing
 * Effects: tries calling returnTop() twice to store the top two elements of
 *          the stack as Datum before converting to ints, then pushes the 
 *          remainder of dividing the second from the top int by the top int 
 *          onto the stack, catches error if stack is empty or if top two Datum
 *          are not int and sends error message to cerr.
 */
void RPNCalc::mod() {
    try {
        Datum d2 = returnTop();
        Datum d1 = returnTop();
        int n1 = d1.getInt();
        int n2 = d2.getInt();
        pushInt(n1 % n2);
    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* less
 * Purpose: determines if the element second from the top is less than the
            top element
 * Parameters: nothing
 * Returns: nothing
 * Effects: tries calling returnTop() twice to store the top two elements of
 *          the stack as Datum, then pushes the result of the operator
 *          onto the stack, catches error if stack is empty or if top two Datum
 *          are not int and sends error message to cerr.
 */
void RPNCalc::less() {
    try {
        Datum d2 = returnTop();
        Datum d1 = returnTop();
        d1 < d2 ? pushTrue() : pushFalse();
    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* more
 * Purpose: determines if the element second from the top is more than the
            top element
 * Parameters: nothing
 * Returns: nothing
 * Effects: tries calling returnTop() twice to store the top two elements of
 *          the stack as Datum, then pushes the result of the operator
 *          onto the stack, catches error if stack is empty or if top two Datum
 *          are not int and sends error message to cerr.
 */
void RPNCalc::more() {
    try {
        Datum d2 = returnTop();
        Datum d1 = returnTop();
        d2 < d1 ? pushTrue() : pushFalse();
    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* lessEq
 * Purpose: determines if the element second from the top is <= the
            top element
 * Parameters: nothing
 * Returns: nothing
 * Effects: tries calling returnTop() twice to store the top two elements of
 *          the stack as Datum, then pushes the result of the operator
 *          onto the stack, catches error if stack is empty or if top two Datum
 *          are not int and sends error message to cerr.
 */
void RPNCalc::lessEq() {
    try {
        Datum d2 = returnTop();
        Datum d1 = returnTop();
        d1 < d2 or d1 == d2 ? pushTrue() : pushFalse();
    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* moreEq
 * Purpose: determines if the element second from the top is >= the
            top element
 * Parameters: nothing
 * Returns: nothing
 * Effects: tries calling returnTop() twice to store the top two elements of
 *          the stack as Datum, then pushes the result of the operator
 *          onto the stack, catches error if stack is empty or if top two Datum
 *          are not int and sends error message to cerr.
 */
void RPNCalc::moreEq() {
    try {
        Datum d2 = returnTop();
        Datum d1 = returnTop();
        d2 < d1 or d1 == d2 ? pushTrue() : pushFalse();
    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* equivalent
 * Purpose: determines if the element second from the top is == to the
            top element
 * Parameters: nothing
 * Returns: nothing
 * Effects: tries calling returnTop() twice to store the top two elements of
 *          the stack as Datum, then pushes the result of the operator
 *          onto the stack, catches error if stack is empty.
 */
void RPNCalc::equivalent() {
    try {
        Datum d2 = returnTop();
        Datum d1 = returnTop();
        d1 == d2 ? pushTrue() : pushFalse();
    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* exec
 * Purpose: passes top element of stack to execHelper()
 * Parameters: nothing
 * Returns: nothing
 * Effects: tries calling returnTop() to store the top element as a datum then
 *          calls execHelper() passing in top element and an error message.
 *          Catches if the top element is not an RString and sends error
 *          message to cerr.
 */
void RPNCalc::exec() {
    try {
        Datum d = returnTop();
        string error_message = "Error: cannot execute non rstring";
        execHelper(d, error_message);
    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* execHelper
 * Purpose: processes the contents of an RString on the top of the stack
 * Parameters: Datum d and string s
 * Returns: nothing
 * Effects: throws an error if the passed datum is not an RString, otherwise
 *          the RString is converted into a format readable by runHelper() by
 *          converting to a string stream, then a string, then calling
 *          removeEnds() to remove the curly braces on either end of the before
 *          converting back to a string stream to pass into the runHelper() 
 *          function.
 */
void RPNCalc::execHelper(Datum d, string s) {
    try {
        if (not d.isRString()) {
            throw invalid_argument(s);
        }

        // changes RString to readable format for runHelper()
        stringstream ss(d.getRString());
        string commandString = ss.str();
        removeEnds(commandString);
        stringstream commands(commandString);

        runHelper(commands);

    } catch (invalid_argument &e) {
        cerr << e.what() << endl;
    } 
}

/* commandIf
 * Purpose: executes an RString based on the result of testcase
 * Parameters: nothing
 * Returns: nothing
 * Effects: tries storing the top three elements of the stack as datum, then
 *          then dependant on the result fo the test case calls execHelper()
 *          to execute the specified RString. Catches if invalid argument is
 *          used in the if statement and if the stack is empty.
 */
void RPNCalc::commandIf() {
    try {
        Datum dFalse = returnTop();
        Datum dTrue = returnTop();
        Datum dTest = returnTop();

        string error_message = "Error: expected rstring in if branch";

        try {
            if (dTest.getBool()) {
                execHelper(dTrue, error_message);
            }
            else {
                execHelper(dFalse, error_message);
            }
        } catch (runtime_error) {
            cerr << "Error: expected boolean in if test" << endl;
        }

    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
}

/* file
 * Purpose: parses a files contents as commands
 * Parameters: nothing
 * Returns: nothing
 * Effects: calls returnTop() to store the top element as an RString, then
 *          tries to convert the file contents into a readible format to be 
 *          passed to runHelper by converting to a stringstream, then string,
 *          then calling removeEnds() twise to remove the brace and space from
 *          either end before converting back to a stream. If the file opens
 *          the contents of the file are passed into runHelper(). Catches if
 *          the element is not an RString, if the stack is empty, or if the
 *          file is not able to be opened.
 */
void RPNCalc::file() {
    try {
        Datum d = returnTop();

        if (not d.isRString()) {
            cerr << "Error: file operand not rstring" << endl;
        } else {
            
            // changes file contents to readable format for runHelper()
            stringstream ss(d.getRString());
            string file_name = ss.str();
            removeEnds(file_name);
            removeEnds(file_name);
            ifstream file;
            file.open(file_name);

            if (file.is_open()) {
                runHelper(file);
                file.close();
            }
            else {
                cerr << "Unable to read " << file_name << endl;
            }
        } 
    } catch (runtime_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
} 

/* returnTop()
 * Purpose: returns the top datum of the stack 
 * Parameters: nothing
 * Returns: Datum
 * Effects: throws error if the stack is empty, otherwise stores the top
 *          element of the stack as a Datum before calling drop and returning
 *          the datum element at the top of the stack.
 */
Datum RPNCalc::returnTop() {
    if (stack.isEmpty()) {
        throw runtime_error ("empty_stack");
    }
    Datum d = stack.top();
    drop();
    return d;
}

/* removeEnds()
 * Purpose: remove the first and last char in a string
 * Parameters: string &s
 * Returns: nothing
 * Effects: removes the first and last characters of a string
 */
void RPNCalc::removeEnds(string &s) {
    if (not s.empty()) {
        s.pop_back();
        s.erase(0,1);
    }
}