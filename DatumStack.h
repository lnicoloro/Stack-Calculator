/*
 *  DatumStack.h
 *  Louis Nicoloro
 *  March 11, 2025
 *
 *  CS 15 Proj 2 Calc-you-later
 *
 *  DatumStack class header file
 *
 */

 #ifndef __DATUMSTACK_H__
 #define __DATUMSTACK_H__

 #include "Datum.h"
 #include <vector>

 class DatumStack {
    public:
        DatumStack();
        DatumStack(Datum arr[], int size);

        bool isEmpty();
        void clear();
        int size();
        Datum top();
        void pop();
        void push(Datum datum);

    private:
        std::vector<Datum> stack;

 };

 #endif