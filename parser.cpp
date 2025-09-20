/*
 *  parser.cpp
 *  Louis Nicoloro
 *  March 11, 2025
 *
 *  CS 15 Proj 2 Calc-you-later
 *
 *  parser function implimentation
 *
 */

#include <string>
#include <vector>
#include <stdexcept>
#include <iostream>

#include "parser.h"

using namespace std;

/* parseString
 * Purpose: reads input and returns a string in the RString format. Assumes 
            whitespace between different elements and ignores elements after 
            closing }.
 * Parameters: istream &input
 * Returns: string
 * Effects: initializes both a string and vector with "{" then parses input by
 *          whitespace adding each element to the string and adding or popping 
 *          braces from the vector. If the stack is empty returns the RString
 *          otherwise throws error.
 */
 string parseRString(istream &input) {
    string temp;
    string output = "{";
    vector<string> stack = {"{"};

    while (input >> temp) {
        if (temp == "}" and stack.back() == "{") {
            stack.pop_back();
        } else if (temp == "{") {
            stack.push_back(temp);
        }
        output += " ";
        output += temp;

        if (stack.empty()) {
            return output;
        }
    }
    throw invalid_argument("Error: invalid rString");
}


