/*
 *  unit_tests.cpp
 *  Louis Nicoloro
 *  March 11, 2025
 *
 *  CS 15 Proj 2 Calc-you-later
 *
 *  unit tests
 *
 */

#include "parser.h"
#include "DatumStack.h"
#include "RPNCalc.h"

#include <iostream>
#include <sstream>
#include <vector>
#include <cassert>


using namespace std;

// tests parser with complex input
void test_parser_valid() {
    string test = "{ 1 2 \n +    }  *    3 }";
    stringstream ss(test);
    string output = parseRString(ss);
    assert(output == "{ { 1 2 + } * 3 }");
}

// tests that parser throws exception for missing closing brace
void test_parser_no_closing_brace() {
    string test = "{ 1 2 + ";
    stringstream ss(test);
    
    bool invalid_argument_error_thrown = false;
    std::string error_message = "";
    try
    {
        string output = parseRString(ss);
    }
    catch (const std::invalid_argument &e)
    {
        invalid_argument_error_thrown = true;
        error_message = e.what();
    }

    assert(invalid_argument_error_thrown);
    assert(error_message == "Error: invalid rString");
}

// tests how parser behave with trailing ints (after closing brace)
void test_parser_trailing_ints() {
    string test = "{ 1 2 \n +    }  *    3 } 1 4 5 6";
    stringstream ss(test);
    string output = parseRString(ss);
    assert(output == "{ { 1 2 + } * 3 }");
}

// tests default constructor and isEmpty for empty DatumStack
void test_datumStack_constructor() {
    DatumStack test{};
    assert(test.isEmpty());
}

// tests constructor and isEmpty for non-empty DatumStack
void test_datumStack_array_constructor() {
    Datum arr[] = {Datum{1}, Datum{true}, Datum{false}, 
                 Datum{'c'}, Datum{"string"}};
    DatumStack test{arr, 5};
    assert(not test.isEmpty());
}

// tests clear on non-empty DatumStack
void test_datumStack_clear() {
    Datum arr[] = {Datum{1}, Datum{true}, Datum{false}, 
                 Datum{'c'}, Datum{"string"}};
    DatumStack test{arr, 5};
    test.clear();
    assert(test.isEmpty());
}

// tests size on non-empty and empty DatumStack
void test_datumStack_size() {
    Datum arr[] = {Datum{1}, Datum{true}, Datum{false}, 
                 Datum{'c'}, Datum{"string"}};
    DatumStack test{arr, 5};
    assert(test.size() == 5);
    test.clear();
    assert(test.size() == 0);
}

// tests top on non-empty DatumStack
void test_datumStack_top_nonempty() {
    Datum arr[] = {Datum{1}, Datum{true}, Datum{false}, 
                 Datum{'c'}, Datum{"string"}};
    DatumStack test{arr, 5};
    assert(test.top().toString() == "string");
}

// tests size on empty DatumStack
void test_datumStack_top_empty() {
    DatumStack test{};
    bool runtime_error_thrown = false;
    std::string error_message = "";
    try
    {
        test.top();
    }
    catch (const std::runtime_error &e)
    {
        runtime_error_thrown = true;
        error_message = e.what();
    }

    assert(runtime_error_thrown);
    assert(error_message == "empty_stack");
}

// tests pop on non_empty DatumStack
void test_datumStack_pop_nonempty() {
    Datum arr[] = {Datum{1}, Datum{true}, Datum{'c'}, 
                 Datum{5}, Datum{"string"}};
    DatumStack test{arr, 5};
    test.pop();
    assert(test.top().toString() == "5");
}

// tests pop on empty DatumStack
void test_datumStack_pop_empty() {
    DatumStack test{};
    bool runtime_error_thrown = false;
    std::string error_message = "";
    try
    {
        test.pop();
    }
    catch (const std::runtime_error &e)
    {
        runtime_error_thrown = true;
        error_message = e.what();
    }

    assert(runtime_error_thrown);
    assert(error_message == "empty_stack");
}

// tests push on DatumStack
void test_datumstack_push() {
    DatumStack test{};
    test.push(Datum{"one"});
    assert(test.top().toString() == "one");
    test.push(Datum{"two"});
    assert(test.top().toString() == "two");
}

// tests pushTrue for RPNCalc
void RPNCalc_test_pushTrue() {
    RPNCalc calc;
    calc.pushTrue();
    stringstream ss;
    calc.print(ss);
    assert(ss.str() == "#t\n");
}

// tests pushFalse for RPNCalc
void RPNCalc_test_pushFalse() {
    RPNCalc calc;
    calc.pushFalse();
    stringstream ss;
    calc.print(ss);
    assert(ss.str() == "#f\n");
}

// tests pushInt for RPNCalc
void RPNCalc_test_pushInt() {
    RPNCalc calc;
    calc.pushInt(5);
    stringstream ss;
    calc.print(ss);
    assert(ss.str() == "5\n");
}

// tests "not" for bool on top of stack
void RPNCalc_test_boolSwitch() {
    RPNCalc calc;
    calc.pushTrue();

    calc.boolSwitch();
    stringstream ss;
    calc.print(ss);
    assert(ss.str() == "#f\n");
    ss.str("");

    calc.boolSwitch();
    calc.print(ss);
    assert(ss.str() == "#t\n");
    ss.clear();
}

// tests that error thrown when boolSwitch called on non-bool
void RPNCalc_test_boolSwitch_nonbool() {
    RPNCalc calc;
    calc.pushInt(5);
    
    ostringstream cerr_stream;
    auto old_cerr = cerr.rdbuf(cerr_stream.rdbuf());

    calc.boolSwitch();

    cerr.rdbuf(old_cerr);
    assert(cerr_stream.str() == "Error: top of stack not boolean\n");
}

// tests that error thrown when boolSwitch called on empty stack
void RPNCalc_test_boolSwitch_empty() {
    RPNCalc calc;

    ostringstream cerr_stream;
    auto old_cerr = cerr.rdbuf(cerr_stream.rdbuf());

    calc.boolSwitch();

    cerr.rdbuf(old_cerr);
    assert(cerr_stream.str() == "Error: empty_stack\n");
}

// tests that dup duplicates datum on top of stack
void RPNCalc_test_dup() {
    RPNCalc calc;
    calc.pushFalse();
    calc.dup();
    stringstream ss;
    calc.print(ss);
    assert(ss.str() == "#f\n");
    ss.str("");

    calc.drop();
    calc.print(ss);
    assert(ss.str() == "#f\n");
}

// test that dup throws error if stack is empty
void RPNCalc_test_dup_empty() {
    RPNCalc calc;
    
    ostringstream cerr_stream;
    auto old_cerr = cerr.rdbuf(cerr_stream.rdbuf());

    calc.dup();

    cerr.rdbuf(old_cerr);
    assert(cerr_stream.str() == "Error: empty_stack\n");
}

// tests swap 
void RPNCalc_test_swap() {
    RPNCalc calc;
    calc.pushInt(5);
    calc.pushInt(4);
    
    stringstream ss;
    calc.print(ss);
    assert(ss.str() == "4\n");

    calc.swap();

    ss.str("");
    calc.print(ss);
    assert(ss.str() == "5\n");
}

// test that swap throws error if stack is < 2
void RPNCalc_test_swap_error() {
    RPNCalc calc;
    calc.pushFalse();
    
    ostringstream cerr_stream;
    auto old_cerr = cerr.rdbuf(cerr_stream.rdbuf());

    calc.swap();

    cerr.rdbuf(old_cerr);
    assert(cerr_stream.str() == "Error: empty_stack\n");
}

// tests plus
void RPNCalc_test_plus() {
    RPNCalc calc;
    calc.pushInt(4);
    calc.pushInt(6);
    calc.plus();
    stringstream ss;
    calc.print(ss);
    assert(ss.str() == "10\n");
}

// tests minus
void RPNCalc_test_minus() {
    RPNCalc calc;
    calc.pushInt(10);
    calc.pushInt(6);
    calc.minus();
    stringstream ss;
    calc.print(ss);
    assert(ss.str() == "4\n");
}

// tests times
void RPNCalc_test_times() {
    RPNCalc calc;
    calc.pushInt(10);
    calc.pushInt(10);
    calc.times();
    stringstream ss;
    calc.print(ss);
    assert(ss.str() == "100\n");
}

// tests divide
void RPNCalc_test_divide() {
    RPNCalc calc;
    calc.pushInt(25);
    calc.pushInt(5);
    calc.divide();
    stringstream ss;
    calc.print(ss);
    assert(ss.str() == "5\n");
}

// tests mod
void RPNCalc_test_mod() {
    RPNCalc calc;
    calc.pushInt(22);
    calc.pushInt(7);
    calc.mod();
    stringstream ss;
    calc.print(ss);
    assert(ss.str() == "1\n");
}

// tests less for true and false cases
void RPNCalc_test_less() {
    RPNCalc calc;
    calc.pushInt(1);
    calc.pushInt(7);
    calc.less();
    stringstream ss;
    calc.print(ss);
    assert(ss.str() == "#t\n");

    ss.str("");
    calc.pushInt(10);
    calc.pushInt(7);
    calc.less();
    calc.print(ss);
    assert(ss.str() == "#f\n");
}

// tests more for true and false cases
void RPNCalc_test_more() {
    RPNCalc calc;
    calc.pushInt(7);
    calc.pushInt(1);
    calc.more();
    stringstream ss;
    calc.print(ss);
    assert(ss.str() == "#t\n");

    ss.str("");
    calc.pushInt(1);
    calc.pushInt(7);
    calc.more();
    calc.print(ss);
    assert(ss.str() == "#f\n");
}

// tests lessEq for true and false cases
void RPNCalc_test_lessEq() {
    RPNCalc calc;
    calc.pushInt(7);
    calc.pushInt(7);
    calc.lessEq();
    stringstream ss;
    calc.print(ss);
    assert(ss.str() == "#t\n");

    ss.str("");
    calc.pushInt(10);
    calc.pushInt(7);
    calc.lessEq();
    calc.print(ss);
    assert(ss.str() == "#f\n");
}

// tests moreEq for true and false cases
void RPNCalc_test_moreEq() {
    RPNCalc calc;
    calc.pushInt(7);
    calc.pushInt(7);
    calc.moreEq();
    stringstream ss;
    calc.print(ss);
    assert(ss.str() == "#t\n");

    ss.str("");
    calc.pushInt(1);
    calc.pushInt(7);
    calc.moreEq();
    calc.print(ss);
    assert(ss.str() == "#f\n");
}

// tests equivalent for true and false cases
void RPNCalc_test_equivalent() {
    RPNCalc calc;
    calc.pushInt(7);
    calc.pushInt(7);
    calc.equivalent();
    stringstream ss;
    calc.print(ss);
    assert(ss.str() == "#t\n");

    ss.str("");
    calc.pushInt(1);
    calc.pushInt(7);
    calc.equivalent();
    calc.print(ss);
    assert(ss.str() == "#f\n");
}

// tests that return top throws empty for empty stack
void RPNCalc_test_returnTop_empty() {
    RPNCalc calc;

    bool runtime_error_thrown = false;
    std::string error_message = "";
    try
    {
        Datum d = calc.returnTop();
    }
    catch (const std::runtime_error &e)
    {
        runtime_error_thrown = true;
        error_message = e.what();
    }
    
    assert(runtime_error_thrown);
    assert(error_message == "empty_stack");
}


int main() {
    test_parser_valid();
    test_parser_no_closing_brace();
    test_parser_trailing_ints();

    test_datumStack_constructor();
    test_datumStack_array_constructor();
    test_datumStack_clear();
    test_datumStack_size();
    test_datumStack_top_nonempty();
    test_datumStack_top_empty();
    test_datumStack_pop_nonempty();
    test_datumStack_pop_empty();
    test_datumstack_push();

    RPNCalc_test_pushTrue();
    RPNCalc_test_pushFalse();
    RPNCalc_test_pushInt();
    RPNCalc_test_boolSwitch();
    RPNCalc_test_boolSwitch_nonbool();
    RPNCalc_test_boolSwitch_empty();
    RPNCalc_test_dup();
    RPNCalc_test_dup_empty();
    RPNCalc_test_swap();
    RPNCalc_test_swap_error();
    RPNCalc_test_plus();
    RPNCalc_test_minus();
    RPNCalc_test_times();
    RPNCalc_test_divide();
    RPNCalc_test_mod();
    RPNCalc_test_less();
    RPNCalc_test_more();
    RPNCalc_test_lessEq();
    RPNCalc_test_moreEq();
    RPNCalc_test_equivalent();
    RPNCalc_test_returnTop_empty();
    
    return 0;
}