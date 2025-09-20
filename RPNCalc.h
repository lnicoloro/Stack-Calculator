/*
 *  DatumStack.h
 *  Louis Nicoloro
 *  March 18, 2025
 *
 *  CS 15 Proj 2 Calc-you-later
 *
 *  RPNCalc class header file
 *
 */

 #ifndef __RPNCALC_H__
 #define __RPNCALC_H__

 #include "DatumStack.h"

 class RPNCalc {

    public:
        void run();
        
    private:
        DatumStack stack;
        bool stop = false;
        
        void runHelper(std::istream &ss);
        void pushTrue();
        void pushFalse();
        void pushInt(int n);
        void print(std::ostream &output);
        void boolSwitch();
        void dup();
        void swap();
        void clear();
        void drop();

        void plus();
        void minus();
        void times();
        void divide();
        void mod();
        void less();
        void more();
        void lessEq();
        void moreEq();
        void equivalent();

        bool got_int(std::string s, int *resultp);

        void exec();
        void execHelper(Datum d, std::string s);
        void commandIf();
        void file();

        Datum returnTop();
        void removeEnds(std::string &s);
 };

 #endif