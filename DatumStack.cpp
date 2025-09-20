/*
 *  parser.cpp
 *  Louis Nicoloro
 *  March 11, 2025
 *
 *  CS 15 Proj 2 Calc-you-later
 *
 *  DatumStack class implimentation
 *
 */

 #include "DatumStack.h"


 #include <stdexcept>

 using namespace std;

 /* constructor DatumStack()
 * Purpose: initializes Datum to empty stack
 * Parameters: nothing
 * Returns: nothing
 * Effects: initilizes DatumStack with empty stack
 */
DatumStack::DatumStack() {}

 /* constructor DatumStack(Datum arr[], int size)
 * Purpose: initializes Datum stack with existing array of Datum
 * Parameters: Datum arr[], int size
 * Returns: nothing
 * Effects: iterates through given array and adds each element to back of the
 *          stack
 */
 DatumStack::DatumStack(Datum arr[], int size) {
    for (int i = 0; i < size; i++) {
        stack.push_back(arr[i]);
    }
 }

/* isEmpty
 * Purpose: returns if DatumStack is empty
 * Parameters: nothing
 * Returns: bool
 * Effects: calls empty() and returns bool
 */
bool DatumStack::isEmpty() {
    return stack.empty();
}

/* clear
 * Purpose: makes stack empty
 * Parameters: nothing
 * Returns: nothing
 * Effects: calls clear to empty the stack
 */
void DatumStack::clear() {
    this->stack.clear();
}

/* size
 * Purpose: returns number of Datum elements in the DatumStack
 * Parameters: nothing
 * Returns: int
 * Effects: calls size() to get number of elements in DatumStack then converts
 *          from size_type to int with static_cast
 */
int DatumStack::size() {
    return static_cast<int>(stack.size());
}

/* top
 * Purpose: returns Datum element at the top of the DatumStack
 * Parameters: nothing
 * Returns: datum
 * Effects: calls empty() and throws runtime error if stack is empty, 
 *          otherwise calls back() to return the element at the end/top of
 *          the stack
 */
Datum DatumStack::top() {
    if (stack.empty()) {
        throw runtime_error("empty_stack");
    }
    return stack.back();
}

/* pop
 * Purpose: removes the top element of the DatumStack
 * Parameters: nothing
 * Returns: nothing
 * Effects: calls empty() and throws runtime error if stack is empty, 
 *          otherwise calls pop_back() to remove the element from the back/top
 *          of the stack
 */
void DatumStack::pop() {
    if (stack.empty()) {
        throw runtime_error("empty_stack");
    }
    stack.pop_back();
}

/* push
 * Purpose: add element to the top of the stack
 * Parameters: Datum
 * Returns: nothing
 * Effects: calls puch_back to add datum element to the top of the stack
 */
void DatumStack::push(Datum datum) {
    stack.push_back(datum);
}