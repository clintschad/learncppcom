# Learn C++ Tutorial Notes

## Bookmark
Continue with section 0.10

## Chapter 0
### Build process
* Compile - build a single source file into an object file. Does not invoke linker or generate executable.
* Build - compile all source files into object files and link them to generate executable
* Clean - remove cached object files and executable
* Rebuild - Clean and Build

### Compiler Setup
* To keep compliant with C++ standards, use the `-pedantic-errors` compiler flag and ensure a newline is at the bottom of every code file. If using VSCode, see instructions for that IDE.
* Can vary the warning level of the compiler by using certain compiler flags like `-Wall` or `Wextra`.
* To use C++ 17 compiler, edited `tasks.json` file
    - Called normal Mac `g++` by setting command to `/usr/bin/g++`
    - Added compiler flag to args: `-std=c++17`
    - Before adding this to VSCode, verified I could run `g++ /usr/bin/g++ -std=c++17 hello.cpp` from terminal successfully.
    - I was able to change the C++ version up to 23 using this method, and it worked fine.
    - So I didn't need to install gcc with homebrew to use C++ 17, even though I'd like to use gcc.

## Chapter 1
### Statements
There are various types of statements in C++:
* Declaration statements
* Jump statements
* Expression statements
* Compound statements
* Selection statements (conditionals)
* Iteration statements (loops)
* Try blocks

### Functions
* Name of a function is called its _identifier_
* Control character: usually not seen, but doesn something, like the escape character.

### Preprocessor Directives
* `#include <iostream>`

### Comments
* Double forward slash `//` for single line comments
* `/*` and `*/` for multi line comments. Also called a "C-style comment."
* Commenting levels:
    - At the library, program, or function level, use comments to describe what.
    - Inside the library, program, or function, use comments to describe how.
    - At the statement level, use comments to describe why.

### Data
* Characters, e.g. 'H'
* Text, e.g. "H" (not necessarily a string?)
* Values placed directly in code (not using variables) are called _literals_.

### Variables and memory
* _runtime_ - when a program is loaded into memory and ran
* _definition_ - e.g. `int x;` or `int x = 3;`
* _allocation_ - a variable is assigned or _allocated_ memory when it is defined.
* `int a, b;` is the same as `int a; int b;`
* `int a, int b;` is incorrect.
* Each variable has an identifier/name, type, and value.

### Variable Assignment
* `=` is the assignment operator
* `==` is the comparison operator

### Variable Initialization
There are a few ways to initialize variables in C++:

```
int a;         // default-initialization (no initializer)

// Traditional initialization forms:
int b = 5;     // copy-initialization (initial value after equals sign)
int c ( 6 );   // direct-initialization (initial value in parenthesis)

// Modern initialization forms (preferred):
int d { 7 };   // direct-list-initialization (initial value in braces)
int e {};      // value-initialization (empty braces)
```

* For default-initialization, such as `int a;`, a will have an indeterminate value, e.g. a garbage value.

* List-initialization is the preferred modern method of initialization: `int a {3};`. The advantage with this method is that it can be also used to initialize objects with a list of values.

* List-initialization prevents _narrowing conversions_. For example,

```
int w1 { 4.5 }; // compile error: list-init does not allow narrowing conversion
int w2 = 4.5;   // compiles: w2 copy-initialized to value 4
int w3 (4.5);   // compiles: w3 direct-initialized to value 4
```

* Default-initialization can be used to initialize the value to zero: `int a {}`. Here a = 0. For class types, this method can be used to initialize the object to predefined default values.

* Use direct-list-initialization with explicit value 0 `int a{0}` when immediately using 0 afterward. Use `int a{}` when `a` will be assigned another value later.

* _Instantiation_ means the variable has been create/allocated and initialized. Often used with objects.

* Avoid initializing variables on the same line. If needed, rememember that each variable needs it own initializer, e.g.

```
int a = 5, b = 6;          // copy-initialization
int c ( 7 ), d ( 8 );      // direct-initialization
int e { 9 }, f { 10 };     // direct-list-initialization
int i {}, j {};            // value-initialization
```
```
int a, b = 5;              // wrong: a is not initialized to 5!
int a = 5, b = 5;          // correct: a and b are initialized to 5
```

* Use [[maybe_unused]] to tell compiler variable might not be used so compiler doesn't generate warnings or errors.

### I/O Library
* _cout_ stands for _character output_
* `std::endl` is inefficient in that it flushes the buffer. When possible, use `\n`.
* It is possible to read multiple values with one `cin` statement:

```
std::cin >> x >> y; // get two numbers and store in variable x and y respectively
std::cout << "You entered " << x << " and " << y << '\n';
```

* `cin` uses an _input buffer_. Values entered are stored in here. For example, if the program is reading in input from the keyboard, and `5a 3` is entered in, the input buffer will contain `5a 3\n`. The `\n` is the enter from the keyboard. As the program parses through the input buffer, whitespace such as spaces, tabs, and newlines are discarded. If the input buffer is `5a 3\n` and the program is reading in input for two integers, such as `cin >> x >> y;`, `5` will be assigned to `x` and `5` removed from the input buffer. Now the input buffer is `a 3\n`. Next in the buffer is `a`, but since this cannot be assigned to integer `y`, `y` is instead assigned `0`. The input buffer remains at `a 3\n`.
* If `cin` is being used to assign an integer variable, and a number larger than it can hold is entered, the variable will be assigned the max value it can hold. Here, for a 32 bit integer, `2147483647` is the largest positive value is can hold.
* For an input buffer assigning a value to an integer, the `+` sign is valid. For example, if the input buffer is `+5` and it is to assign an integer variable the value, the variable will be assigned the value `5`. This is similar to how the negative sign `-` is also valid for integers.

### Variable Initialization
Three types of initialization:
* Initialized = The object is given a known value at the point of definition.
* Assignment = The object is given a known value beyond the point of definition.
* Uninitialized = The object has not been given a known value yet.

Misc
* Always initialize variables unless there's a specific reason not to.
* Undefined Behavior (UB). In the uninitialization example, this has undefined behavior because the language doesn't have clear rules on how this is handled and thus the behavior is actually undefined.
* Implementation-defined behavior - where the C++ language standard gives freedom to how something should be implemented and the compiler does this. Size of the integer type (2 vs 4 bytes) is an example.
* Avoid both UB and implementation-defined behavior.

### C++ Keywords
* Aka _reserved words_
* 92 keywords as of C++23
* C++ also has special identifiers: override, final, import, and module. They have a specific meaning in certain contexts, but are not reserved otherwise.
* _identifier_ is the name of a function, type, or other kind of item.

#### Identifier naming conventions
* Variable and function names begin with a lower letter
* User-defined types like structs, classes, enums begin with capital letter.
* For multiword identifiers/names, use _snake_case_ or _camelCase_.
* Avoid startning a name with an underscore. Though allowed, this is reserved for OS, library, and/or compiler use.
* Other variable naming guides:
    - An identifier that exists for only a few statements (e.g. in the body of a short function) can have a shorter name.
    - An identifier that is accessible from anywhere might benefit from a longer name.
    - An identifier that represents a non-specific number (e.g. anything the user provides) can have a shorter name.
    - An identifier that represents a specific value (e.g. the length of an inseam in millimeters) should have a longer name.

### Formatting
* Preprocessor directives must go on separate lines.
* C++ is a whitespace-independent language. It does not force restrictions on formatting.
* Consider keeping line lengths to 80 chars or less.

### Literals
* Values that are defined and can be assigned to variables are _literals_. `5` and `hello` are literals. Note they are not the variables themselves and they are constant. In other words, they are values inserted directly inot the source code.

### Operations, operators, and operands
* _Operation_ - process involving input values called _operands_ to produce an output value. The operation is defined by the symbol called the _operator_. In `3 + 2`, `3` and `2` are _operands_ and `+` is the _operator_. The output of an operation is called a _return value_.
* The following are also _operators_: `=`, `<<`, `>>`, `==`, `new`, `delete`, `throw`.
* _Arity_ - number of operands an operator can take as input.
    - _Unary_ - one operand, e.g. negative sign `-` like `-1`.
    - _Binary_ - two operands. For example, in `3 + 4`, the `+` operator is acting on two operands. Other examples are `<<` and `>>` that use `std:cout` or `std:cin` on one side and a string on the other.
    - _Ternary_ - three operands. The only one in C++ is the ternary conditional operator.
    - _Nullary_ - zero operands. The only one in C++ is the `throw` operator.
* Side effect - an effect from an operation that's not the direct output result, e.g. void functions.

### Expressions
* _Expression_ - Non-empty sequence of literals, variables, operators, and function calls that produce a single output value.
* _Evaluation_ is executing an _expression_.
* The _result_ of an _evaluation_ is sometimes called the _return value_.
* Expressions can't standalone and end in a semi-colon. Rather, they can be used in statements. These are called _expression statements_. For example, `int x{2+3};` is an expression statement and `2+3` is an expression.
* _Subexpression_ - expression used as an operand. For example, in `x = 4 + 5`, `x` and `4 + 5` are subexpressions.
* _Full expressions_ - expression that is not a subexpression. `x = 4 + 5` is a full expression.
* _Compound expression_ - expression that contains two or more operators. `x = 4 + 5` is a compound expression due to the `=` and `+` operators.

## Chapter 2
### Functions
* _DRY_ - Acronym for _Don't Repeat Yourself_
* _Function_ - a __reusable__ sequence of statements.
* _User-defined functions_ - functions in application, not defined by library.
* Structure of a function
```
returnType functionName() // This is the function header (tells the compiler about the existence of the function)
{
    // This is the function body (tells the compiler what the function does)
}
```
* Even if function has no input parameters, must include the empty parentheses when it is called, e.g. `doPrint();` not `doPrint;`.
* A function cannot be defined inside another function.
* _Function header_ - initial line of function, containing return type, name, and parameters. Does not end in semicolon (this is the prototype).
* _Return by value_ - return a copied value back to the caller
* Functions with a return type must return a value, otherwise this may result in undefined behavior.
* The only exception is main, which will implicitly return 0 if no return is defined.
* Functions can only return a single value, though there are workarounds to return more data.
* Functions can return status codes to indicate proper/improper operation, calculated values, or nothing. It is good practice to comment what the return is above the function header.
* Best practice is to give a function only one task. For example, rather than a function calculate a value from inputs and print the result, break this into two functions: one to calculate the value and another to print the value.
* _Forward declaration_ - a statement definition for a function's return type, name, and inputs, to allow the function to be used before the body is defined. The body is defined later. Same as _function prototype_.
* Declaration vs definition - declaration tells the compiler the existence of an identifier. Definition implements (for functions and types) or instantiates (for variables).
* You technically don't need the parameter names in the function declaration, just the parameter types. However, it is best practice to include the parameter names for readability and understanding.
* In C++, it is possible to have multiple functions of the same name, as long as the input parameter type list is different (different order or different number). This is [_function overloading_](https://en.wikipedia.org/wiki/Function_overloading).

#### Main
* Must return an `int`
* Program cannot call `main()`
* Main not necessarily the first function to execute. Global variables are initialized before main and can be initialized by a function, so these functions can execute before main.
* Usually returns 0 if program ran normally.
* C++ standard defines status codes `0`, `EXIT_SUCCESS`, and `EXIT_FAILURE`. `0`, `EXIT_SUCCESS` mean the program executed successfully, while `EXIT_FAILURE` means it didn't. These can be used to maximize portability.

#### Function Parameters
* _Argument_ - the actual value instances the caller uses when calling the function.
* _Pass by value_ - value of each arg is copied into the matching parameter.
* A unused function parameter can be softly removed by keeping the parameter type but removing the name, e.g. `void doSomething(int /*count*/)`. Note here the name is present but commented out; this is good practice. This keeps the function call the same, but tells the compiler the parameter is unused in the function. This is sometimes done if the function is changed, but you don't want or can't update all the function calls.

#### Scope and Local Variables
* Local variables are variables defined in a function body.
* Function parameters are also considered local variables.
* _Scope_ - where in the source code the identifier (func/variable) can be seen and used.
* _Local scope_ - also called _block scope_, means the identifier is defined within a set of braces and thus can only be seen between these braces.
* It's best practice to __define local variables as close to their first use__ as reasonable. The old way was to define them at the top of the function. However, it's more difficult to see when a variable is used this way.

### Programs With Multiple Files
* C++ is designed so each source is compiled independently, and thus order of file compilation doesn't matter.
* If identifiers conflict within the same file (e.g. two functions of the same name have different function bodies) a compiler issue will occur. If the functio bodies are within different files, a linker error will occur.

#### Scope and Namespace
* Can have same identifiers (function and variable names) if they're in different namespaces.
* Global scope is also called global namespace
    - okay to have functions in this namespace
    - discouraged to use variables (global variables) in this namespace
* `std` is a non-global namespace.
* In `std::cout`, `::` is called the _scope resolution_ operator. The identifier to the left of `::` identifies the namespace the identifier on the right is a part of. Another way of reading `std::cout` is the `cout` declared in the namespace `std`. Also in this example, `std::` is called the namespace prefix. `cout` is called the _qualified name_.
* The `using` directive allows use of identifiers within a namespace without having to use the namespace prefix. However, this is discouraged and using the namespace prefix is preferred.

### Preprocessor
* After the preprocessor has processed a code file, the result is called a _translation unit_.
* Each translation unit include a single .cpp file and all header files it includes (including recursively included include files since header files can include other header files.)
* _Preprocessor directives_ can also be just called _directives_.
* Macro preprocessor directives should be all uppercase with words separated by underscores.
* Avoid using "object-like macros with substitution text" (e.g. `#define MY_NAME "Clint"`).
* Conditional compilation directives like `#ifdef`, `#ifndef`, `#endif` are okay to use.
* Can use `#if 0` to funtionally comment out code and `#if 1` to re-enable it.
* Try to use #define identifiers outside of functions.
* Remember that directives in one file aren't used in another. For files to use a directive, they should include the same file that contains the directive to be shared.

### Header Files
* While .h is the preferred file extension for C++ header files, .hpp or no extension can be used.
* Header files usually contain related forward declarations.
* Header files are usually paired with the corresponding code file.
* For now, don't put function and variable definitions in header files. This causes the definitions to be defined everywhere the header is included, which will work for compilation but results in definitions in multiple places rather than one place.
* Later, will use inline function, inline variables, types, and templates in header files.
* The corresponding source file (.cpp) should include its paired header file, so errors are caught at compile time and not later at the linking stage.
* When including header files, angled brackets indicate system files located in the include directories as defined by the OS or compiler. Quotes indicate files we've written and indicate the current (or project?) folders.
* `#include` standard library header files without .h extension and user-defined header files with .h extension.
* Do not use relative paths when including header files. If path changes, path needs to be updated or compile won't work. Use IDE (or build system like CMake) build setting. So if folder structure of project ever changes, only a setting in IDE needs adjusting instead of all code files.
* Transitive / recursive header file - try to explicitly include the header files necessary for compilation rather than relying on the include from another header file. If the header file down the chain doesn't include the header file you need, you'll need to explicitly include it anyway.
* Order of including header files:
    - the paired header file for the .cpp file (e.g. include add.h in add.cpp)
    - headers from the same project (e.g. `#include "mymath.h"`)
    - 3rd party library headers (e.g. `#include <boost/tuple/tuple.hpp>`)
    - Standard library headers (.e.g. `#include <iostream>`)
* Best practices:
    - Always include header guards (we’ll cover these next lesson).
    - Do not define variables and functions in header files (for now).
    - Give a header file the same name as the source file it’s associated with (e.g. grades.h is paired with grades.cpp).
    - Each header file should have a specific job, and be as independent as possible. For example, you might put all your declarations related to functionality A in A.h and all your declarations related to functionality B in B.h. That way if you only care about A later, you can just include A.h and not get any of the stuff related to B.
    - Be mindful of which headers you need to explicitly include for the functionality that you are using in your code files, to avoid inadvertent transitive includes.
    - A header file should #include any other headers containing functionality it needs. Such a header should compile successfully when #included into a .cpp file by itself.
    - Only #include what you need (don’t include everything just because you can).
    - Do not #include .cpp files.
    - Prefer putting documentation on what something does or how to use it in the header. It’s more likely to be seen there. Documentation describing how something works should remain in the source files.

#### Header Guards
```
#ifndef SOME_UNIQUE_NAME
#define SOME_UNIQUE_NAME

// Declarations of certain definitions here

#endif
```
* How it works:
    - If `SOME_UNIQUE_NAME` exists, the compiler skips down to `#endif`, not including the file.
    - If `SOME_UNIQUE_NAME` doesn't exist, the compiler defines the name and includes the contents of the file.
* This is to prevent header files from being included multiple times by a cpp, which can result in identifier/naming conflicts. Note that this is per .cpp file. Once a .cpp file is done being compiled, the process is restarted for the next .cpp file.
* Another option to header guards is `#pragma once`.

### Designing the program
* When creating the outline (architecting) the program, functions that are not yet implemented can either be commented out or use empty function bodies (called _stubbing out_).

## Chapter 3 - Debugging
### Debug Print Statements
* [dbg-macro](https://github.com/sharkdp/dbg-macro/tree/master) - header only file that makes it easier to print out debug code and will not compile for release.
* Use `std:cerr` when printing debug code. This prints the buffer immediately, while `std::cout` may not.
* Don't indent debug print code to make it easier to see and revert when done debugging.
* Can enclose debug print statements with preprocessor directives so they can be enabled/disabled, e.g.
```
#ifdef ENABLE_DEBUG
std::cerr << "getUserInput() called\n";
#endif
```
* Using the example above, `#define ENABLE_DEBUG` could be placed in a header file that could be included in any/all source files. Then commenting/uncommenting that line in that header file would enable/disable all debug print statements throughout all the source files using this method.

### Debug Logger
* Places print statements with timestamps and line numbers in a log file.
* Can use C++ `std::clog`, but it is recommended to use a third party logging tool, such as [plog](https://github.com/SergiusTheBest/plog).
* Easy to enable/disable plog.
* Can use [spdlog](https://github.com/SergiusTheBest/plog) for larger or performance-sensitive projects.

### Debugger
* Step out - executes all remaining code in the function and returns to the caller.
* Step back - not many debuggers have this feature.
* Set next statement - also called _jump to cursor_ in VSCode. This is different from _run to cursor_ in that it skips running the code from the current line to the target line.
    - _set next statement_ can be useful in jumping over code you would normally comment out.
    - It can also be used to jump back to re-execute and watch certain code run again. Be aware that unlike a _step back_ where the program's state is rewound (variables revert back to their previous state before execution), this does not occur in _set next statement_ or _jump to cursor_, so results may become incorrect. __Use judicously__.
* Can inspect variables in a _variable_ window and also by hovering cursor over the variable. Can also use a _watch window_ of preselected variables to monitor these variables.
* Can break on variable in watch window changing.
* Can run small expressions (like x + 2) in the watch window
* Can highlight expressions in code and add to watch window which will evaluate and show the result
* _Call stack window_ - all active functions that have been called to get to the current point of execution.
    - contains each line of code that will be returned to when the function returns.
    - is useful to know which functions were called to get to the current place of execution.

### Catching issues early before they get worse
* This is making structural changes to the code without affecting its behavior.
* Functions that take up more than a vertical screen's worth of lines should be broken up to multiple shorter functions.
* Can use `assert` and `static assert` which will be discussed in more detail in section 9.6.
* Static analysis tools - analyze code without executing it.
    - compiler
    - linter
    - [Wikipedia list of C++ static analysis tools](https://en.wikipedia.org/wiki/List_of_tools_for_static_code_analysis#C,_C++)
    - some free ones are
        - [clang-tidy](https://clang.llvm.org/extra/clang-tidy/)
        - [cpplint](https://github.com/cpplint/cpplint)
        - [cppcheck](https://cppcheck.sourceforge.io/) (integrated into Code::Blocks)
        - [SonarLint](https://www.sonarsource.com/open-source-editions/)
*  Static analysis tools are highly recommended for larger complex programs. 

## Chapter 4 - Data Types
* Primitive types - default data types of the language. Also called _fundamental data types_ or _basic types_. Some examples are below:
    - wchar_t
    - chart_t, char16_t, char32_t
    - std::nullptr
* The `_t` suffix usually designates _type_, though this isn't always applied, such as the fundamental types, e.g. `int`.
* While permitted, avoid using void in function parameter list:
```
int getValue(void) // C way. Avoid in C++.
{
    // do stuff
}
int getValue()     // C++ way. Preferred.
{
    // do stuff
}
```
* Can use `static_assert` to check the minimum size of a data type, e.g. that `int` is at least 4 bytes. Compile will fail if not true.
* Can also use the `sizeof` operator on a data type directly, e.g. `sizeof(int)`, to check data type size on machine. However, `sizeof` does not work on `void` or dynamically allocated memory used by an object.
* `sizeof` also works on variables.
* Use `short` instead of `short int` and `long` instead of `long int`. Use shorthand types that don't use the `int` suffix or `signed` prefix.
* Range of signed data type is $-2^{n-1}$ to $2^{n-1}-1$.
* Range of unsigned data type is $0$ to $2^{n}-1$.
* Behavior is undefined if assigning a variable a value that is out of range, e.g. 258 to a uint8. This case specifically is called _overflow_.
* For integer division, the fractional part is dropped, e.g. 8/5 = 1.
* The result of unsigned integer overflow is the value % sizeof(data_type), e.g. 257 = 257 % 256 = 1. This can be thought of wrapping around from the greatest bound to the smallest bound.
* Wrap around can also occur the other way. For example, `uint8 x{-1};` results in x having the value -1.

### Issues using signed and unsigned values together
* When an unsigned and signed variable are in a operation (arithmetic or comparison), the signed variable is converted to unsigned and the result is unsigned.

### C++ Fixed width integers
* Since C++ only guarantees the minimum number of bytes a data type is (e.g. `int` is at least 2 bytes but could be 4), there are _fixed width_ integers that are part of the standard library that guarantee the number of bytes. Example: `std::int32_t` is always 4 bytes. Need to `#include <cstdint>`.
    - However and unfortunately, C++ treats `std:int8_t` and `std::uint8_t` like chars.
    - Not all architectures support these fixed-width integers.
* On some systems, sometimes smaller width types are slower to process (e.g. 16 bit) than a wider type (e.g. 32 bit). For this, C++ has _fast_ and _least_ data types, such as `std::int_least32_t` and `std::int_fast32_t`.
    - `std::int_least32_t` means it's guaranteed to be at least 32 bit, but might not be the fastest implementation
    - `std::int_fast32_t` means it's guaranteed to be the fastest data type that has at least 32 bits. For example, if the system can process 64 bit values faster, this might actually be a 64 bit value.
    - The downside to this is possibly more memory usage.
* In general, avoid _fast_ and _least_ integral types.
* The return type of the `sizeof` function is `std::size_t`. On most systems, this is the memory-address width, so 32 on 32 bit systems and 64 on 64 bit systems.

### Scientific notation
* For large numbers, scientific notation can be used. For example, the mass of Earth is $5.9722 \cdot 10^{24}$ kg. In code, this would be `5.9722e24` kg. Similarly, the mass of an electron is $9.1093837 \cdot 10^{-31}$ kg, and in code this is `9.1093837e-31` kg.
* The more digits in the significand, the more precise the value, e.g. `3.14159e0` is more precise than `3.14e0`. The first has 6 significant figures, while the latter has 3.

### Floating point numbers
* `float`, `double`, and `long double`.
* Avoid using `long double` since the number of bytes can vary between platforms.
* For nearly all processors, `float` uses the 4-byte IEEE 754 single-precision format, and `double` uses the 8-byte IEEE 754 double-precision format.
* `long double`, however, does [not follow a single standard convention](https://en.wikipedia.org/wiki/Long_double). For example, `long double` can use [x87 extended-precision](https://en.wikipedia.org/wiki/X87) (80 bit) or [IEEE 754 quadruple-precision](https://en.wikipedia.org/wiki/Quadruple-precision_floating-point_format#IEEE_754_quadruple-precision_binary_floating-point_format:_binary128) (128 bit).
* When using floating point literals, always include at least one decimal place, even if the decimal is 0 to inform the compiler that the number if floating point and not an integer.

```
int a { 5 };      // 5 means integer
double b { 5.0 }; // 5.0 is a floating point literal (no suffix means double type by default)
float c { 5.0f }; // 5.0 is a floating point literal, f suffix means float type

int d { 0 };      // 0 is an integer
double e { 0.0 }; // 0.0 is a double
```

* Floating point literals usually default to type `double`. Use the `f` suffix to denote type `float`. For example, `0.0` is type `double`, but `0.0f` is type `float`.

* Print floating values with `cout`:
    - By default, prints floating point literals as integers, e.g. `5.0` will print out as `5`. To print the decimal places, use the `f` suffix, e.g. `5.0f` will print out as `5.0`.
    - By default, prints with a precision of 6, i.e. shows 6 significant figures, e.g. `9.87654321f` when printed out is `9.87654`. Can use _output manipulators_ from `<iomanip>` such as `std::setprecision()` or `std::setw` to force `cout` to print the number of desired significant figures.
    - Use `double` when possible to avoid rounding errors with `float`.

* Rounding errors will occur when doing math operations with float and doubles since certain values can't be stored exactly and have a rounding error to begin with (e.g. 0.1 in binary). Need to be careful with doing comparisons as well.

* IEEE 754 has additional values: Inf, NaN, and signed 0 (+0.0 and -0.0).

### Boolean values
* `bool` by default initializes to false, e.g. `bool myFlag{};` will initialize `myFlag` to `false`.
* Boolean values print out as `0` or `1` instead of `true` or `false`.
    - Can use `std::boolalpha` to print boolean values as `true` or `false`.
* Can use `0` or `1` to initialized boolean variables, but should prefer to use `true` and `false`. Using a value greater than `1` may cause compiler errors.
* Assigning values greater than `1` to a boolean varaible is equivalent to assigning `true` though this is discouraged.
* Be careful assigning boolean variables using `std::cin`. For example, if user input is `3` and is assigned to a boolean, the boolean will be assigned `true` but `std::cin` will enter _failure mode_ (see section 9.5). If non-numeric values are entered, these will be interpreted as `false` and `std::cin` will enter _failure mode_ as well.
    - Can use `std:boolalpha` to enter `true` or `false` for `std:cin`. Can turn this off using `std:noboolalpha`.

### If statements
* While early returns in functions were historically frowned upon, this is more accepted in modern programming if this makes the function simpler. Discussed more in section 8.11.

### Chars
* While chars can be initialized with integer literals, e.g. `char myChar{97};` this should be avoided.
* When using `std::cin` to assign a value to a char, it will extract only one char from the input buffer. For example, if the user inputs `abcd` into the input buffer, the next call to `std::cin >> myChar` will extract `a` from  `abcd`, with `myChar` equal to `a` and the input buffer equal to `bcd`. If `std::cin >> myChar2` is called after this, the process would repeat, with `b` assigned to `myChar2` and the input buffer equal to `cd`.
    - Leading white space is skipped and not extracted. For example, if the input buffer is `a b` and there are 2 successive `std::cin << ` calls assigning values to `char` variables, the first call will extract and assign `a` and the next call will skip the space, extract, and assign `b` the the second char variable.
    - To also extract whitespace, use `std::cin.get()`
* If more than one character needs to be read at a time, use a `string` type of variable.
* There are various _escape sequence_ characters that assist in printing values, such as `\n` for a new line.
* While allowed, avoid the following
    - double quotes around single characters, e.g. `"\n"` `"\t"`
    - multicharacter literals, e.g. `'56'`
        - Easy to make this mistake. For example `std::cout << "The value of x is " << x << '!\n';` Here, `'!\n'` contains two literal characters, `!` and `\n` and this will cause the output to print out the incorrect numeric value. Can use double quotes here to fix the issue.

### Type conversion and static_cast
* An _okay_ implicit type conversion example: `print(5);` when the function prototype is `void print(double x);`. The integer literal `5` is implicitly converted to the float `5.0`. 
* An unsafe implicit type conversion example: `print(5.5);` when the function prototype is `void print(int x);`. The float literal `5.5` is implicitly converted to the integer `5`, dropping the fractional part. Compilers will usually warn about possible loss of data.
* To perform an _explicit type conversion_ or _type cast_, use the `static_cast` operator. An example of this expression is `static_cast<int>(x)`
* Angled brackets `< >` in C++ indicate something needs a parameterizable type.
* Most compilers treat `int8_t` and `uint8_t` as `char` and will `cout` them as ASCII characters. Use `static_cast` to force the compiler to treat and print as integer.
* Using `cin` for these types can also be problem. For example, if the input buffer is `35` and `cin` is used to assign value to an `int8_t` or `uint8_t` variable, it will only extract the `3` and assign this to the variable. `3` in ASCII is numerically `51`, so the variable will equal `51` instead of the expected `35`.

## Chapter 5 - Constants and Strings
### 5.1 — Constant variables (named constants)
* Declaring const variables
```
const double gravity { 9.8 };  // preferred use of const before type
int const sidesInSquare { 4 }; // "east const" style, okay but not preferred
```
* Variable type includes `const` qualifier, so `const double gravity` is of type `const double`.
* `const` variables must be initialized.
* `const` can be used as a function parameter to guarantee that the function doesn't change that variable being passed in as a parameter. However, this is not preferred in modern C++ since the value is copied in anyway. When passing in parameters by reference or address, however, `const` may be used.
* When returning objects by value, don't use `const`, e.g. don't use `const` in the return type of a function.
* When possible, make variables `const`. This reduces bugs, allows compiler to optimize the program, and helps in debugging.
* Prefer `const` over using preprocessor macros since macros don't follow scope rules and can't be seen in debugger.
* `const` and `volatile` are the only _type qualifiers_ in C++.

### 5.2 - Literals
* A `literal` is an actual value, e.g. `5`, `true`, `3.4`, `"Hello, world!"`, etc
* The literal `5` is interpreted as type `int`. If necessary to be interpreted as another type, can use a suffix like `f`, e.g `5f` will be interpreted as type `float` instead of `double`.
* Most suffixes are not case sensitive, though there are exceptions like `s` (string) and `sv` (string view).
* C-style string literals are const objects that are created at the start of the program and exist for the entirety of the program. However, `std::string` and `std::string_view` are temporary objects that can be created and destroyed while the program is running.

### 5.3 - Numeral systems (binary and hexadecimal)
* Use prefix `0b` for binary literals (C++14 and newer). Can also use `'` as binary separator to make reading easier.
* Use `std::hex` in conjunction with `std::cout` to print hex values.
* The `std::bitset` type for binary variables can be used to print binary values using `std::cout`. However, with C++20, `std::format` can be used; with C++23, `std:println` can be used. 

### 5.4 - The as-if rule and compile-time optimization
* Profiler - can be used to see how long parts of program take to run.
* Compile time evaluation (optimization here):
    - _constant folding_: replacing constant operands with the single equivalent constant operand
    - _constant propagation_: replace variables that are always constant with the constant value
    - _dead code elimination_: code that is executed but has no effect on the rest of the program
* Use `const` to help the optimizer to determine when to use constant propagation.
* Certain expressions must be able to be evaluated at compile time
    - `constexpr` initilization
    - non-type template argument
    - length of `std::array` or C-style array
* Fundamental _compile-time_ programming C++ features:
    - `constexpr` variables and functions
    - templates
    - static_assert

### 5.5 — Constant expressions
* Examples of _constant expressions_ that can be evaluated at compile-time:
    - literals (e.g. `5`, `1.2`)
    - operators with constant expression operands (e.g. `3+4`, `2*sizeof(int)`)
    - const integer variables with a constant expression initializer (e.g. `const int x{5}`)
    - constexpr variables
    - constexpr function calls with constant expression arguments
    - non-type template parameters (section 11.9)
    - enumerators (section 13.2)
    - type traits
    - constexpr lambda expressions (section 20.6)
* Examples of expressions that _cannot_ be used in constant expressions:
    - non-const variables
    - const non-integer variables, e.g. `const double d{1.2}`. Instead, define as a `constexpr` variable.
    - return values of non-constexpr functions (even if value inside function is const)
    - function parameters
    - operators with operands that are not constant expressions (e.g. anything using `std::cout` since `std::cout` is not a constant expression)
    - operators `new`, `delete`, `throw`, `typeid`, and `,` (comma operator)
* Compiler is only _required_ to evaluate constant expressions at compile-time in contexts that _require_ a constant expression.
* 
### 5.6 — Constexpr variables
* `constexpr` - like `const` but unlike `const`, can use it for decimal values, e.g. `constexpr double gravity{9.8};`. Not usually, but possible to use with function return values. See lesson _F.1 -- Constexpr functions_.
* `const` vs `constexpr`
    - once initialized, cannot be changed (applies to both types)
    - `const` can be initialized at compile-time or run-time
    - `constexpr` _must_ be initialized at compile-time
* `constexpr` functions evaluate at compile-time. This type of function can initialize `constexpr` and `const` objects. `constexpr` cannot be initialized by a non-`constexpr` type function, whereas `const` can since it can be initilized at run-time.
* Prefer using `constexpr` and `constexpr` functions over macros, with the exception of header guards, build configurations, etc.
* Avoid using `const` in pass-by-value function parameters and for function return values.

### 5.7: Introduction to std::string
* While C-style strings can be used in C++, `std::string` and `std::stringview` are preferred because they're safer and easier to work with.
* `std::string` can vary in size which makes it easier to work with (can dynamically assign strings of different lengths) but also makes its usage slower.
* When using `std::cin` with `std::string`, `cin` extracts characters up to the first white space. Use `std::getline()` to get multiple words separated by white space.
* Use `std::ws` to ignore leading white space in the in put buffer. This is useful if `std::cin` is reading '`n'` from a previous keyboard entry where the input buffer now begins with `\n`. Note that `std::ws` is not preserved across calls, so this needs to be called everywhere it's needed.
* The `>>` operator ignores leading whitespace but `std::getline` does not. Thus if `>>` is used before a `std::getline`, `std::ws` must be used with `std::getline` to force it to ignore the leading whitespace.
* Use the string object's _member function_ `length` to get the length of a `std::string` object. Note that the null character is not included. Note that `std::string::length()` returns an unsigned value, but `std::ssize()` returns signed. Use `static_cast<int>` with `std::string::length()` to cast its return value to `int` if needed.
* Initializing a `std::string` is expensive (HOW?)
* Do not pass `std::string` by value, since it makes a copy. Use `std::string_view` instead.
* A function should only return a `std::string` by value for a few reasons (since this makes an expensive copy); otherwise prefer `std::string_view` instead.
* Use the `s` suffix and `std::string_literals` namespace for `std::string` literals; otherwise C-style string literals are made.
```
    using namespace std::string_literals; // easy access to the s suffix

    std::cout << "foo\n";   // no suffix is a C-style string literal
    std::cout << "goo\n"s;  // s suffix is a std::string literal
```
* `constexpr` doesn't usually support `std::string`, especially in earlier C++ versions. Use `std::string_view` instead.

### 5.8 - std::string_view
* Initializing and copying strings are expensive, probably since they're ultimately char arrays. Passing a string by value to a function creates a copy of the string (or char array), which is expensive. If possible for any "read only" use of a string, use `std::string_view` since this prevents expensive string copying.
* C-style and `string` will implicitly convert to `string_view` if function parameter is `string_view`. For example, for a function with a `string_view` parameter, if the function is called with a C-style string as the parameter, it will implicitly convert to `string_view`.
* However, `string_view` will not implicitly convert to `string`. Can `static_cast` or initialize a `string` with a `string_view`.
* To create `string_view` literals, append the `sv` suffix:
```
std::cout << "foo\n";   // no suffix is a C-style string literal
std::cout << "goo\n"s;  // s suffix is a std::string literal
std::cout << "moo\n"sv; // sv suffix is a std::string_view literal
```
* It's not necessary to initialize `string_view` objects with `string_view` literals, though this is fine. Initializing `string_view` objects with C-style strings is fine. Since C-style strings exist for the entirety of the program, you typically don't have to worry about the object that `string_view` is "looking at" being destroyed and thus resulting in undefined behavior.
* Can use `constexpr` with `string_view` to create a true constant compile-time string.

### 5.9 - std::string_view part 2
* Be aware that the original object that `string_view` was initialized to can be changed and `string_view` won't be automatically updated. This invalidates the `string_view` object and _will_ result in undefined and unexpected behavior. This is why `string_view` is sometimes called a _dangling_ view.
* If the `string` that `string_view` was initialized to has changed, `string_view` can be revalidated by setting it to the string object again.
* Generally avoid using `string_view` as return type except if
    - function returns a C-style string, since C-style strings exist for the entirety of the program.
    - function is returning a `string_view` parameter that's being passed in.
* Can modify the view of a `string_view` object. Note that the `string` that `string_view` is viewing is not modified, just `string_view`.
    - `remove_prefix()` and `remove_suffix()` removes characters from the left side and from the right side respectively.
    - To undo these affects on the `string_view` object, it will need to reassign it to the original `string` object.
    - This is useful if just a substring of a string is needed.
    - Because a `string_view` can view a substring of a null-terminated `string`, a `string_view` may not be null terminated.
    - If for some reason a `string_view` that's not null-terminated needs to be null-terminated, convert it to a `string`.
* Many useful reference notes at the end of this section on when to use `string` vs `string_view`.

## Chapter 6 - Operators
### 6.1 - Operator Precedence and Associativity
* If multiple operators are of the same level and near each other, they are grouped left to right, e.g. `7-4-1 ` becomes `(7-4)-1`.
* See predecence/associativity chart in this section for reference when necessary.
* Order of evaluating function arguments depends on the compiler. For example for `myFunc(x, y, z)`, Clang will evaluate `x`, `y`, and `z`. However, GCC will evaluate `z`, `x`, and `y`. This isn't an issue in this example, but suppose x, y, and z were function calls; then this could be an issue. In this case, explicitly assign the function calls (x, y, and z) before the larger `myFunc` function call, and place `x, y`, and z` in `myFunc`. See another example below.
```
printCalculation(getValue(), getValue(), getValue()); // this line is ambiguous

int a{ getValue() }; // will execute first
    int b{ getValue() }; // will execute second
    int c{ getValue() }; // will execute third

    printCalculation(a, b, c); // this line is now unambiguous
```
* The result of dividing two integers results in itself an integer with no fractional part, e.g. `7/4 = 1`.
* To get a fractional division result, cast one or both operands as a floating type (`double` or `float`).

### 6.4 - Increment and Decrement Operators 
* prefix, e.g. `++x` or `--x`, are pretty straightforward: the `++` or `--` is evaluated.
* postfix, e.g. `x++` or `x--`, can be trickier. The original copy of x is evaluated (e.g. if used in a function or initialization, the original value is used). Then, after that line, x has the updated value.
* Prefix has better performance than postfix. Since prefix is simpler and more efficient, it is preferred to use prefix when possible.
* Avoid statements where the variable is used and its modified form, e.g. ` x+ ++x`. Exceptions are `x += y`.

### 6.5 - The Comma Operator
* Has the lowest precedence of all operators.
* Allows evaluation of multiple expressions where a single expression is allowed. The example below prints out `3`.
```
int x{ 1 };
int y{ 2 };

std::cout << (++x, ++y) << '\n'; // increment x and y, evaluates to the right operand
```
* However, due to how tricky and easy it is to make mistakes with this operator, it is preferred only to use the comma operator with `for` loops.

### 6.6 - The Ternary/Conditional Operator
* Can use the ternary operator to initialize constant expressions if the operands are constant.
* Be careful with the operator order precedence of the ternary operator and operator near it, as this could cause the code to not work as you expect. Wrap the ternary expression with parentheses if in doubt.
* The second and third operands of the ternary operator must match in type if it's not a fundamental type (okay to mix signed and unsigned values?). The compiler may try to do this for you, but it may have unexpected results.
* Can throw exceptions with the second or third operand of the ternary operator.
* If the first operand is a `constexpr`, use `if constexpr` instead of `(x ? y : z)`. `if constexpr` covered in section 8.4.
* Avoid the ternary operator in complicated expressions.

### 6.7 - Relational operators and floating point comparisons
* Since floating point operations have some residual error, avoid using `==` and `!=` for comparing floating point variables that have undergone some mathematical process.
* It is generally not safe to compare different types of float, e.g. `float` vs `double`.
* This section has a decent algorithm for compariing floating type value as "close enough" using relative and absolute epsilons.

### 6.8 - Logical Operators
* Short circuit evaluation (when only the left operand in a conditional expression is evaluated) may cause the right operand to not be evaluated.
    - Note that short circuit evaluation always occurs left to right and is an exception to the rule that operands may operate in any order.
    - Only the built-in versions of the logical operators perform short-circuit evaluation. If these operators are overloaded to work with your own type, your overloaded operator will not perform short-circuit evaluation.
* Be aware that logical operator AND has higher precedence than OR.
    - Due to this, to avoid confusion, use explicit parentheses around AND expressions next to ORs to be more clear.
* No logical exclusive or (XOR) in C++. Can use `!=` instead.
* There are alternative keyword names for certain logical operators, such as those listed below. HOWEVER, use of these is discouraged.
    - `and` for `&&`
    - `or` for `||`
    - `not` for `!`

## Optional Chapter - Bit Manipulation
### O.1 - Bit flags adn bit manipulation via std::bitset
* `std::bitset` is fast for bit manipulation at the cost of memory. The size of a `std::bitset` is usually 32 bits on 32 bit machines or 64 bits on 64 bit machines.
* Below are some useful member functions of std::bitset
    - size() - number of bits
    - count() - number of bits set
    - all() - boolean for all bits set
    - any() - boolean if any bits set
    - none() - boolean for no bits set

### O.2 - Bitwise operators
* Use unsigned integer types or `std::bitset` type when doing bit manipulation. Do not perform bit manipulation on signed integer types.
* Below is an example of operator loading of the bitshift `<<` operator:
```
std::cout << x << 1 << '\n'; // print value of x (0110), then 1
std::cout << (x << 1) << '\n'; // print x left shifted by 1 (1100)
```
* Type promotion (increasing from a smaller type to a large type, e.g. from uint8 to uint16). If operands of a bitwise operator (`>>`, `<<`, `&`, `|`, `^`) are `unsigned short`, the operands will be promoted to `int` or `unsigned int`, including the result.
* Be careful if using `std::bitset<x>` on `std::bitset<y>` when x and y are different sizes. Why would you even want to do this?

### O.3 - Bit manipulation with bitwise operators and bit masks
* Check if bit on/off using AND with appropriate bitmask.
* Set bit on/off using OR with appropriate bitmask.
* To clear a bit (set to 0), use AND and NOT together.
* Flip/toggle a bit using XOR with appropriate bitmask.
* To set, clear, or flip multiple bits, OR bitmasks together.
* Instead of passing a long list of boolean parameters into a function, can use a single variable, where each bit is one of the boolean parameters. Can then use OR'd bitmasks to pass in only the boolean valuables we want.
* Use `std::hex` to read in a input stream value as a hex value.

## Chapter 7 - Scope, Duration, and Linkage
### 7.2 - User-defined namespaces and the scope resolution operator
* Newer and preferred naming convention for namespaces is to start with a capital letter.
* `::` is the _scope resolution_ operator.
* If the scope resolution operator `::` is used with nothing in front of it, the global namespace is used. This is commonly used inside a namespace to refer to the global namespace outside.
* If an identifier (e.g. variable or function) is used without the scope resolution operator inside a namespace and no matching name is found, the compiler will search the containing (up one level) namespace. The compiler will keep going up each level until it finally searches the highest level, the global namespace.
* Remember that function declarations and definitions for a given namespace must be declared and defined in both. For example, if the function declaration is in a header file and the function definition is in a source file, then both files need to have the namespace encapsulate the declaration. In this case, the namespace would be in both header and source files.
    - This shows you can encapsulate variables and functions from different files in the same namespace as long as the same namespace name is used.
* Nested namespaces
    - Can have a namespace inside another namespace
    ```
    namespace Foo
    {
        namespace Goo // Goo is a namespace inside the Foo namespace
        {
            int add(int x, int y)
            {
                return x + y;
            }
        }
    }
    ```
     `Foo::Bar` is then used to access the `Bar` namespace.
    - Using C++17 and newer, nested namespaces can be declared this way:
    ```
    namespace Foo::Bar // Bar is a namespace inside the Foo namespace (C++17 style)
    {
        int add(int x, int y)
        {
            return x + y;
        }
    }
    ```
    This is equivalent to the example above.
    - To add declarations only to the `Foo` namespace, use the `Foo` namespace namespace only:
    ```
    namespace Foo::Goo // Goo is a namespace inside the Foo namespace (C++17 style)
    {
        int add(int x, int y)
        {
            return x + y;
        }
    }

    namespace Foo
    {
        void someFcn() {} // This function is in Foo only
    }
    ```
* Namespace aliases - useful for replacing a long nested namespace reference
```
namespace Active = Foo::Goo; // Active now refers to Foo::Goo
```
* Another use for namespace aliases is to change which namespace it is pointing to. For example, our namespace alias `Active` can be updated to point to `Bee::Gee` namespace. Using `Active` now refers to `Bee::Gee` instead of `Foo::Goo`.
* Use at least a top level namespace if distributing code.
* Below are some examples of how to organize namespaces if working with others
    - Project or library :: module (e.g. `Foologger::Lang`)
    - Project or library :: module (e.g. `Foologger::Lang`)Company or org :: project or library (e.g. `Foosoft::Foologger`)
    - Project or library :: module (e.g. `Foologger::Lang`)Company or org :: project or library :: module (e.g. `Foosoft::Foologger::Lang`)
* Use namespaces for reusable code like math and physics equations.
* My note: use namespaces for libraries. For example, at the top of the main code, you can use an alias (or `using namespace ___`) to select which versions of functions you want to use, and then the main code below doesn't need to change. For example, if I need to use a sensor, but the sensor option may change at runtime, I can set the namespace to the appropriate sensor, but I can keep the sensor function calls the same in the main code below.
* Avoid deeply nested namespaces (more than 3 levels).

### 7.3 — Local variables
* Limit the scope of variables as much as possible. If a variable is only needed in a nested block, declare it in that block so it can't be used outside the block.

### 7.4 - Introduction to global variables
* Variables defined outside a function are global variables.
* Global variables have _global scope_ or _file scope_ where they can be used up until the end of the file they were declared in.
    - My note: this is what my work would label and call a _module_ variable, i.e. its scope is the module or the file it's in.
* It's best practice to define global variables inside a namespace (even if the namespace is global) than directly to the global namespace.
* Variables declared in a namespace are global variables.
* Global variables are _static_ variables.
    - These variables have _static duration_: they're created before `main()` starts and destroyed when `main()` ends.
* Can use prefix `g` or `g_` for global variables to indicate they're global.
    - The use of `g` to indicate scope is not the usual application of _Hungarian_ notation where the prefix is the _type_, e.g. `u16Age`. The `g` prefix indicates _scope_ instead of _type_. Thus, use of the prefix to indicate scope is permissible and preferable.
* Variables with static duration (global and static variables) are initialized to 0 by default. As usual, these variables can be initialized to another value if desired.

### 7.5 — Variable shadowing (name hiding)
* Variable shadowing is when a variable inside a block has the same name of a variable outside the block.
* If the variable outside the block is global, the scope operator `::` with no prefix can be used to refer to that one, even from inside the block.
* Avoid variable shadowing in general.

### 7.6 — Internal linkage
* _module_ is equivalent to a _translation unit_ which is a source file and all its included header files.
* [ODR](https://en.wikipedia.org/wiki/One_Definition_Rule) - One Definition Rule
* Linkage:
    - No linkage: local variables
    - Internal linkage: variables can be used within that single translation unit, but not others. At work, this would be called a "module" level variable. For example, two source files could have module variables with the same name. `static` makes global variables into module level variables.
* Note: variables with internal linkage may not be visible to the linker at all. Alternatively, they may be visible to the linker but marked for use in a specific module only.
* Global variables (not `const` or `constexpr`) have external linkage by default and can be seen by other modules.
    - Using `static` makes these internal, i.e. can only be seen in that module.
* `static` also keeps function internal and only accessible within the module.
* `const` and `constexpr` global variables have _internal linkage_ by default and can only be seen within that module.
    - Since these are already internal variables, `static` has no effect.
    - Use in header files and include these in other source files so they have access.
* Internal linkage is used to
    - prevent a module's variable names from conflicting with other variable names in other modules.
    - force use of an internal variable or function though it has the same name as one in another module.
* Good habits:
    - Use internal variables by default and only use external variables as necessary (requires more discipline but is most effective).
    - However, if this is too strict, make the variables you don't want other files to access internal (requires less discipline but still effective).
    - For variables you don't want accessed from other files, use an unnamed namespace to keep them internal.

### 7.7 — External linkage and variable forward declarations
* Identifiers (variables and functions) with _external linkage_ are true global variables since they can be seen and used from any file for the program.
* Identifiers with external linkage are visible to the linker. This allows the linker to connect an identifier from one module to the appropriate definition in another module.
* Functions have external linkage by default, which is why functions from other files are accessible by default.
    - To use a function definition from another file, use _forward declaration_. In other words, the function can be defined and file A, and file B can use the function if it uses a function prototype/definition/forward-declaration.
* Use `extern` to make variables external and thus useable in other modules. Non `const/constexpr` variables are external by default so it doesn't make sense to use `extern` with these. However, since `const` and `constexpr` are _internal_ by default, `extern` with these will make these constants external and accessible to other modules.
* For `const`, `extern` needs to be used in both files, attached to the definition and declaration. For non-`const`, the declaration needs `extern` (the file you want to use the variable in) but the file with the definition doesn't need `extern`.
    - Do not define an uninitialized non-const global variable as `extern`, else the compiler will think you're trying to make a forward declaration for the variable.
    - `constexpr` cannot be forward declared with `extern`. See this section for more details.
* Forward declarations for functions don't need `extern`.

### 7.8 — Why (non-const) global variables are evil
* Use local variables instead of global variables when possible. Global variables can be accessed from anywhere and be changed by any part of code. Although passing variables is more of a pain, you just need to search up the function calls. If a global variable is an issue, you need to search the entire program for all instances of that global.
* Avoid initializing module variables (module global and module static variables) using other module variables, since you don't know which module's variables will be initialized first.
* To make constants accessible to multiple files:
    - Place constant in a namespace.
    - In the same file, use a _getter_ function to return the `<namespace>::const`.
    - Since functions have external linkage, any other file can use the constant by calling the getter function.

### 7.9 — Inline functions and variables
* `inline` functions are useful for small functions that are called frequently.
* `inline` functions increase program speed (no overhead from function jumping) at the cost of making the program larger (where there was a function call is now more code).
* The definition of an `inline` function must be in every module.
    - This is one of the few times where a function is defined in multiple files (breaking ODR). The compiler per translation unit needs the full function defintion to expand. To use an inline function in multiple files, place the function _definition_ in a header file and include the header in any source file that needs to use the inline function.
* _Header-only libraries_ (no .c or .cpp files) have the advantage that nothing needs to be linked.

### 7.10 - Sharing global constants across multiple files (using inline variables)
The following are pre-C++17 methods of sharing global constants, both with their advantages and disadvantages:
* Header method (preferred): unfortunately, this creates copies of the constants in every module that includes the header, which can lead to larger programs. Also, any time the header is modified, all modules that include the header need to be recompiled.
    1) Create a header
    2) Define a namespace
    3) Add constants to namespace
    4) Include header to any source file using these constants
    5) Source file access desired constant by using namespace name, `::`, and constant variable name.
* Extern/source method: this creates only one version of the constants throughout the program. However, modules that use these externed variables can't use them in a constexpr. constexpr needs the full definition when the module is being compiled, but it only has the forward declartion of the extern variable at compile time.
    1) Source file (.cpp) with namespace with extern constants and definitions inside.
    2) Header file with same namespace with extern constants and forward declarations inside.
    3) Source files using these constants include the header file and can now use them.
    
C++17 and later
    - Same as the header method above but `inline` is used for the const variables. This removes the duplicates so there is only one copy of the variable throughout the program.
    - There is still the downside that changing the header file at all means all files including the header need to be recompiled.
* constexpr functions are implictily inline, but constexpr variables are not. Thus, `inline` must be used with constexpr variables to make them inline.
* `inline` variables have external linkage by default.

### 7.11 — Static local variables
* Initialize `static` local variables.
* `s_` can be used as a variable prefix to denote it's `static`, similar to how `g_` denotes a variable is global.
* A benefit that a `static` local variable has over a global variable is its scope. While a global variable can be accessed from anywhere, the `static` variable can only be accessed within its local scope. It lives as long as a global variable, but its scope is smaller and thus more protected.
* Use static local variables when initializing the object every time the function is called is expensive (e.g. reading from database).
* const static local variables are generally okay to use.
* Non-const static local variables should generally be avoided. If used, ensure it never needs to be reset and doesn't alter program flow.
* Applying `static` to a global variable forces that variable to have internal linkage and therefore cannot be exported to other files.
* Applying `static` to a function forces it to have internal linkage (blocks access from other files) since functions have external linkage by default.

### 7.12 — Scope, duration, and linkage summary
* Contains overall good summary of scope, duration, and linkage (internal vs external).

### 7.13 — Using declarations and using directives
* Qualified scope names are names with namespace and scope resolution operator, e.g. `std::cout` and `::pi`. `cout` is qualified by `std` and `::pi` is qualified by the global namespace.
* Unqualified scope names are without namespace and scope resolution operator, e.g. `cout` and `pi,` and require a _using declaration_ or a _using directive_.
* A _using declaration_ allows use of a namespace name without the namespace and scope resolution operator.
```
    using std::cout; 
    cout << "Hello world!\n";
```
* A _using directive_ allows __all__ identifiers in a namespace to be used without namespace and scope resolution operator:
```
    using namespace std; 
    cout << "Hello world!\n";
```
* Both _using declaration_ and _using directive_ are limited to the scope it is used in. For example, if a _using declaration_ or _using directive_ is used in a function, it is only be active in that function.
* Prefer _using declarations_. Avoid _using directives_ since it gives access to all identifiers in the namespace and greatly increases risk of naming conflicts.
* Do not use _using_ statements in header files or before an `#include` directive.
* Once a _using_ statement is issued within a scope, it cannot be cancelled or undone within that scope.

### 7.14 — Unnamed and inline namespaces
* An unnamed namespace is accessible from the parent namespace, typically the global namespace of a file. This makes its objects inside accessible __and only accessible__ from within the file. This is equivalent to using `static` before a variable or function.
* Do not use unnamed namespaces in header files.
* Inline namespace - use an inline namespace so it is the default namespace used when a function or variable is used without the scope resolution operator. For example, there can be two namespaces with the same function name inside but one namespace has the `inline` identifier. When the function name is called in the code, if it's called without the scope resolution operator, the function from the `inline` namespace will be used. This is handy if a function is updated and you want that to be the default, but you still might want the old definition around, but only accessible by purposefully using the scope operator.

## Chapter 8 - Control Flow
### 8.2 — If statements and blocks
* Don't use `if-else` statements to determine the return value for a function. Instead, just use `if` for every return value condition. If the `if` condition is true, the function will return there and the rest of the `if` statements won't execute, as if they were `else if` statements.

### 8.3 — Common if statement problems
* Flatten nested if statements when possible, e.g. instead of
```
if(x)
{
    if(y)
}
```
do
```
if(x && y)
{

}
```
* A _null_ statement is a statement comprised of just `;` and does nothing. Perhaps it is useful for timing purposes, e.g. just to burn specified number of clock cycles for a certain length of time delay?
    - Python uses the `pass` keyword. For C++, a `PASS` preprocessor directive can be defined and used instead. The preprocessor directive here is `#define PASS`. Thus, when `PASS;` is used, `PASS` is stripped out, and only `;` is left, making this a null statement, behaving similarly to the Python `pass` keyword as described before.
* Be careful to use conditional `==` in `if` statements and not the assignment operator `=`.

### 8.4 — Constexpr if statements
* `if constexpr` is for C++17 and newer.
* The `if constexpr` is  a more efficient `if-else` method when `constexpr` is in a conditional. Since the constexpr is known at compile time and thus the branch is already predetermined, `if constexpr` will only keep and compile what makes sense to keep and remove the rest since it's not necessary.
```
constexpr double gravity{ 9.8 };

if constexpr (gravity == 9.8) // now using constexpr if
	std::cout << "Gravity is normal.\n";
else
	std::cout << "We are not on Earth.\n";
```
* Prefer using `if constexpr` when the conditional is a const expression.
* Compilers will often treat conditionals using `constexpr` as `if constexpr`, but compilers are not forced to do so.

### 8.5 — Switch statement basics
* Switch labels are not conventionally indented.

### 8.6 — Switch fallthrough and scoping
* _fallthrough_ - when execution from one case goes continues into another case, i.e. there is no `break` or `return` at the end of the case.
* Sometimes a fallthrough will trigger a warning from the compiler. The `[[fallthrough]]` attribute can be used to inform the compiler that this is intentional and not to throw a warning.
* A `switch` statement can be used to replace a sequence of OR conditions by using all these conditions in a `switch` statement.
```
return (c=='a' || c=='e' || c=='i' || c=='o' || c=='u' ||
        c=='A' || c=='E' || c=='I' || c=='O' || c=='U');
```
versus
```
switch (c)
{
case 'a': // if c is 'a'
case 'e': // or if c is 'e'
case 'i': // or if c is 'i'
case 'o': // or if c is 'o'
case 'u': // or if c is 'u'
case 'A': // or if c is 'A'
case 'E': // or if c is 'E'
case 'I': // or if c is 'I'
case 'O': // or if c is 'O'
case 'U': // or if c is 'U'
    return true;
default:
    return false;
}
```
* All statements, regardless of case, are in the same scope as the overall switch block, e.g. a variable defined in one case can be used in another.

### 8.7 — Goto statements
* Only use `goto` when using other conditional methods would create less readable code.
* Use `goto` to exit a nested loop but not the function. `break` only exits the inner loop but leaves you in the outer loop.

### 8.8 — Introduction to loops and while statements
* Use `while(true)` for intentional infinite loops.
* Use `iii`, `jjj`, or `kkk` for loop variables to make it easier to search for them, as just searching for `i` will catch all words containing `i`.

### 8.9 — Do while statements
* Prefer `while` loops over `do-while` loops.

### 8.10 — For statements
* Can put multiple counters in a `for` loop. Example:
```
for (int x{ 0 }, y{ 9 }; x < 10; ++x, --y)
    std::cout << x << ' ' << y << '\n';
```
* Note that this is one of the few places where multiple variables can be defined in a single statement. Using the comma `,` operator here is okay.
* `for` loops can loop over characters:
```
for (char c{ 'a' }; c <= 'e'; ++c)
{
    std::cout << c;
}
```
* For loop variables only used inside the loop, define them inside the loop. This includes the `for` loop counter variables. For example, for the loop counter, use `for(int i{0}...)` instead of
```
int i{};
for(i = 0...)
```
This keeps the scope of `i` inside the loop and not larger than necessary.

### 8.11 — Break and continue 
* `continue` is a control statement like `break` except it skips to the bottom of the loop and the loop continues.

### 8.12 — Halts (exiting your program early) 
* `std::exit` terminates the program immediately and hands control over back to the OS that called it. However, it does not clean up local variables in the current function or in the call stack. It does no "cleanup."
* `std::atexit` can be used to register a function that will be called once `std::exit` is called. For example, a "cleanup" function (clean up variables, shut off connections, save files and databases, etc) can be called after `std::exit` is called but before the program terminates and hands control to the OS.
* Multiple functions can be registered with `std::atexit`. They will be called in reverse order, with the last registered function being called first.
* `std::exit` can cause multi-threaded programs to crash. Look into using `std::quick_exit` and `std::at_quick_exit` instead.
* `std::abort` causes program to terminate abnormally. It does not do any cleanup. `std::terminate()` calls `std::abort()` by default.
* Almost never use halts, as listed above. Use exceptions instead.

## Chapter 9 - Error Detection and Handling
### 9.1 — Introduction to testing your code
* unit test - unit being a function or class
* integration test - after unit has been tested, test system after integrating unit into main program

### 9.2 — Code coverage
* Statement coverage - what percentage of the total number of statements do the tests cover?
* Branch coverage - for `if` and `switch` statements, how many of the possible branches do the tests cover?
    - Aim for 100% branch coverage.
* `for` loop coverage - check for `k` = 0, 1, and 2. My note: check for last case too.
* Function input parameter testing:
    - Integer inputs: test with a normal value, then 0, and a negative number. Can also check for overflow if relevant (operations the increase number, such as add and multiply). Can check for underflow with operations that decrease number, such as subtraction and division.
    - Floating point inputs: verify function can handle precision issues. For `double`, test with values from 0.1 to -0.1 to test values that are slightly larger than expected. Also test with 0.7 to -0.7 to test numbers that are slightly smaller than expected. _Why these numbers?_
    - String inputs: test for empty, alphanumeric, whitespace, and strings that are all whitespace.
    - Pointer input: include test for `nullptr` (hasn't been covered yet)

### 9.3 — Common semantic errors in C++

* For floating types, verify the type has enough precision (decimal places) for accepting values with that precision or being able to hold results from operations that affect precision. The number of arithmetic operations on a float increases its rounding error.
* Be aware that integer division leads to a rounded integer result. Cast one of the operands to get the result in a float if desired.
* Be careful to use  `==` instead of `=` in `if` statements. Most compilers should throw a warning when `=` is an `if` statement.
* Be careful to include the parentheses for function calls, e.g. use `myfunc()` instead of `myfunc`. Using only the function's name causes the function's address to be used instead.

### 9.4 — Detecting and handling errors
* Use the `halt` statement or `std::exit()` for fatal errors, e.g. program cannot or should not continue running.
* When to use `std::cout` vs `std::err`:
    - `cout` for text the user will see during and after normal program operation. Use `err` for writing to a logfile for status or diagnostic information.

### 9.5 — std::cin and handling invalid input
* EOF (End Of File) can also be generated by `std::cin`. This can be triggered by the user via special key commands that vary by OS.

### 9.6 — Assert and static_assert
* The `assert` function is triggered when the condition inside is false. An error message will be displayed via `std::abort`. Message usually contains the expression that failed, name of code file, and line number.
    - A string can be added to `assert` parameter to give more description, e.g. `assert(found && "Car could not be found in database");`
* `assert` is checked at run time.
* The `static_assert` is checked at compile time.
* Prefer `static_assert` over `assert`.
* Asserts should only be in debug builds, not production builds.
    - The `NDEBUG` preprocessor directive typically disables asserts when defined. This will typically be defined for production builds.

## Chapter 10 - Type Conversion, Type Aliases, and Type Deduction
### 10.1 — Implicit type conversion
* Narrowing conversion - data type conversion resulting in loss of information, e.g. `int myNum{3.2}`.
* Narrowing conversions are not allowed with brace initializations.

### 10.2 — Floating-point and integral promotion
* Numeric promotion: "widening" of the type, e.g.
    - integer promotion, e.g. `uint8` to `int`
    - floating point promotion, e.g. `float` to `double`
* For integer promotion, the value is guaranteed to be the same, but the sign may not be.

### 10.3 — Numeric conversions
* `double` supports 9 significant figures while `float` supports about 7.

### 10.4 — Narrowing conversions, list initialization, and constexpr initializers
* Narrowing conversion is going from a larger to smaller data type, e.g. `int` to `short` or `double` to `float`.
* Avoid narrowing conversions whenever possible.
* If necessary (e.g. using smaller data type for a function call of larger type) use a `static_cast`. This will document that the narrowing conversion is intentional and prevent compiler warnings.
* Brace initialization does not allow narrowing conversion. If this is needed, `static_cast` can be used inside the brace.
* Narrowing conversions are allowed **for integer types** if
    * value being converted is also `constexpr`
    * value can be converted without changing original value 
* Narrowing conversions for floating types (e.g. `float`, `double`, `long double`) are allowed if value is in the range of the destination type, even if precision is lost. Compiler may still warn if `-Wconversion` is used.

### 10.5 — Arithmetic conversions
* There is an arithmetic rank list (from `int` to `long double`) that if two operands are of different types in an operation like addition, the operand of lower rank (e.g `int`) is promoted to the rank of the other operand with higher rank, (e.g. `float`).
* Using two operands of type `short` results in an `int`, since `short` is not on the rank list (see this section for the rank list).
* Using signed and unsigned integers in an operation follows different rules. See this section for those rules.

### 10.6 — Explicit type conversion (casting) and static_cast
* _Type casting_ is also called _explicit type conversion_ to distinguish it from _implicit type conversion_.
* There are five types of casts in C++: `static_cast`, `dynamic_cast`, `const_cast`, and `reinterpret_cast`.
    - Avoid `const_cast` and `reinterpret_cast` unless for a very good and specific reason since they can be harmful if used incorrectly.
* C-style cast can be done like in C, e.g. `(double)x`. It can also be done in another form called _**function-style cast**_ e.g. `double(x)`.* With a few exceptions, C-style casts should be avoided due to the following:
    - may perform `const_cast`, `static_cast`, and `reinterpret_cast` and it may not be clear which is being performed.
    - may perform more than one cast.
    - is more difficult to search for and see in code.
* Prefer to use `static_cast`.
* Prefer `static_cast` over direct-list initialization of a temporary, e.g. `int x{10}; double{x};`.

### 10.7 — Typedefs and type aliases
* The keyword `using` can be used to create alias types, e.g.
```
using Distance = double;
Distance milesToDestination{38.3};
```
* Type aliases sometimes use the `_t` suffix, as in `size_t` or `nullptr_t`. This is common in C, C++ standard library, and POSIX.
* However, just using a capital first letter for the type alias is enough and preferred in modern C++, as in the `Distance` example above.
* Type aliases are not safe. For example,
```
using Miles = long;
using Speed = long;
Miles distance{5};
Speed mhz{3200};
distance = mhz; // No type warning since they're both technically the same long type.
```
* `using` has scope like any variable. Place in a header file and include as necessary if needed in more than one source file.
* `typedef` is an older way of creating an alias for a type. Prefer to use type aliase over `typedef`.
* A type alias may be useful to make more obvious what a return type is. For example,
```
int gradeTest();
```
versus
```
using TestScore = int;
TestScore gradeTest();
```
* Type aliases means another developer needs to look up what the alias is. This is the cost of using the alias. Therefore, only use aliases when advantageous and its beneficial, even with the cost. For example, it might be worth using an alias for a function or data type used a lot throughout the code that is much shorter than original type.

### 10.8 — Type deduction for objects using the auto keyword
* The `auto` keyword can be used to _deduce_ or _infer_ the variable's type based on the data type of the literal or variable that is initializing it, e.g. `auto d{5.0}` will make `d` a `double` since `5.0` is a `double` literal. Also, if `auto x {d}` were to occur later, this will make `x` type `double` since `d` is `double`.
* `auto` can also be used to set the type of a variable that is returned from a function since the function's return type is known.
* `const` is not carried over when `auto` gets the type from a `const` variable. `const` must be applied to the new `auto` variable, e.g. `const auto myvar {othervar};`. This also applies to `constexpr`.
* `auto` for `string` literals makes the type of `char*` instead of `std::string`. If using a `string` literal and want `auto` to deduce `string`, use `<string_view>` header, `std::literals` namespace, and `-s` and `-sv` suffixes in the `string` literals, e.g. `auto mystr{"hola"s};` or `auto mystr2{"amigo"sv};`.
* Use `auto` for variables when type doesn't matter.
* Use explicit type when variable type needs to be different from initializer type or in the context where explicit is more obvious and useful.

### 10.9 — Type deduction for functions
* `auto` can replace the return type of a function. It will infer what the return type is based on the type of the value being returned. However, it is not possible to use conditional logic to choose between different return types in run time; all return values and variables must be of the same type.
* For functions with the `auto` return type, the full definition must occur before calling it; using only a function prototype before the call is not sufficient.
* Because it's not as obvious what the return type for a function is when using auto (would have to inspect the actual function definition if IDE doesn't show), it is recommended to prefer explicit function return type over auto return type. For variables with type `auto`, it is obvious what the type of the variable is given the initializer's type is usually (implicitly) in the same statement.
* `auto` is used when a _trailing return type_ is used, e.g.
```
auto add(int x, int y) -> int;
auto divide(double x, double y) -> double;
auto printSomething() -> void;
auto generateSubstring(const std::string &s, int start, int len) -> std::string;
```
* _trailing return types_ are beneficial when the return type is long and complex. Placing the return type at the end of the line cleans up the code a bit, is easier to find the function name and parameters, and we can skip reading the return type if we don't need to.
* However, it is preferred to use the standard return type unless one is required.
* Function parameters cannot be of type `auto` prior to C++20. Newer versions allow this, but they are used in _function templates_ which are covered in sections 11.6 and 11.8.

## Chapter 11 —  Function Overloading and Function Templates
### 11.1 — Introduction to function overloading
* Function overloading - when two functions (in the same scope) have the same name but different parameter (signature).

### 11.2 — Function overload differentiation
* A function's type signature does not include return type. Also, for a function to have a different type signature, typedefs, type aliases, and const qualifiers don't count. This does not apply to member functions.
* _name mangling_ is when the compiler assigns unique names to functions, especially for differentiating between overloaded functions of the same name in source code.

### 11.3 — Function overload resolution and ambiguous matches
* Overload resolution - when a function call's types don't exactly match any of the overloaded functions, it will attempt conversions that don't change the value. The compiler tries promotion (e.g. from `short` to `int`) and if that doesn't work, it tries conversion (e.g. from `short` to `double`). If neither of these works, the compiler will issue an error about not finding a matching function.
* Another compiler error is _ambiguous match_ where the function could match multiple function signatures depending on the type conversion.
* For functions with multiple parameters, the conversion rules are applied one argument at a time. Going through the conversion process, the function with the closest signature is chosen first. If this isn't reached, the compiler issues an error.

### 11.4 — Deleting functions
* Function calls with certain types can be _deleted_ so when this occurs, a compile error occurs. Below, function calls to `printInt` when the parameter type is `char` or `bool` will result in a compilation error.
```
void printInt(char) = delete; // calls to this function will halt compilation
void printInt(bool) = delete; // calls to this function will halt compilation
```
* Rather than explicilty listing all the function calls that are invalid, you can do the opposite and only allow certain function calls with the a certain type using _function templates_.
```
// This function takes precedence for arguments of type int
void printInt(int x)
{
    std::cout << x << '\n';
}

// This function template takes precedence for arguments of other types
// Since this function template is deleted, calls to it will halt compilation
template <typename T>
void printInt(T x) = delete;
```

### 11.5 — Default arguments
* Default argument - sometimes called _optional parameter_ is an optional function parameter assigned with a default value. If a function call does not specify this parameter, its default value is used. For example,
```
void print(int x, int y=10) // 10 is the default argument
{
    std::cout << "x: " << x << '\n';
    std::cout << "y: " << y << '\n';
}

print(1, 2); // y will use user-supplied argument 2
print(3); // y will use default argument 4, as if we had called print(3, 4)
```
The program prints out
```
x: 1
y: 2
x: 3
y: 4
```
* Good for function calls where the user doesn't need to specify a value but can override if they want. For example,
```
int rollDie(int sides=6);
void openLogFile(std::string filename="default.log");
```
* Default arguments are useful for adding a parameter to an existing function. Old function calls without the new parameter will automatically use the default value, while new function calls can specify the new parameter is desired.
* Multiple default arguments can be used. However, optional arguments must be dropped from right to left, e.g.
```
void print(std::string_view sv="Hello", double d=10.0);

int main()
{
    print();           // okay: both arguments defaulted
    print("Macaroni"); // okay: d defaults to 10.0
    print(20.0);       // error: does not match above function (cannot skip argument for sv)

    return 0;
}
```
* Default arguments in the function definition/declaration must be most-right: a default argument cannot be to the left of a regular required argument. See the incorrect example below.
```
void print(int x=10, int y); // not allowed
```
* Default argument must be in forward declaration or definition, but not both. 
```
void print(int x, int y=4);  // forward declaration

void print(int x, int y=4) // compile error: redefinition of default argument
{
    std::cout << "x: " << x << '\n';
    std::cout << "y: " << y << '\n';
}
```
* Place default argument in forward declaration if header file is used; otherwise place in function definition.
* Default arguments work with function overloading, though this can lead to ambiguity problems if care is not taken.

### 11.6 — Function templates 
* A _function template_ is the template for a function where placeholder types are used. The compiler will then generate all the necessary overloaded functions of the necessary types. 

    * Normal function with explicit types:
    ```
    int max(int x, int y)
    {
        return (x < y) ? y : x;
    }
    ```
    * Function template version:
    ```
    template <typename T> // this is the template parameter declaration defining T as a type template parameter
    T max(T x, T y) // this is the function template definition for max<T>
    {
        return (x < y) ? y : x;
    }
    ```
* Functions generated from a function template are _instantiated functions_.
* Use capital single letters like `T`, `U`, `V`, etc. for trivial obvious template parameters. Use names starting with a capital letter (e.g. `Allocator` or `TAllocator`) when a more descriptive name is necessary.

### 11.7 — Function template instantiation
* A function call can be explicitly instantiated from a template using angle brackets and the actual desired type:
```
template <typename T>
T max(T x, T y)
{
    return (x < y) ? y : x;
}

max<int>(1, 2); // instantiates and calls function max<int>(int, int)
```
* A function can also be implicitly instantiated via _template argument deduction_ by leaving out the angle brackets and type and having the compiler infer the type from the function argument type:
```
template <typename T>
T max(T x, T y)
{
    return (x < y) ? y : x;
}

max(1, 2); // infers max<int>(int, int), instatiates, and calls
```
* Favor implicit function instantiation (looks like normal function call) over explicit, unless the template version is needed over a equivalent non-template version.
* Function templates can have a mix of template parameters and actual types, e.g.
```
template <typename T>
int someFcn(T, double)
{
    return 5;
}
```
* Sometimes a function template, e.g. a math function template, should not use certain types at all, such as as `string`. Use _function template specialization_ with ` = delete` to throw an error when the template attempts to use the wrong type.
* Function templates can have default arguments for actual type arguments, e.g. `void print(T val, int times=1)`
* Beware of function templates with modifiable static local variables. The different instantiated functions with different types will each have their own static function, e.g. the `int` function instance will have its own static variable, and the `double` function instance will have its own static variable. This can cause issues if the caller inadvertently calls the "wrong" function by using the wrong parameter type, expecting the other static variable.
* The argument _types_ in a function template are called _template types_ as well as _generic types_.

### 11.8 — Function templates with multiple template types
* A function template with multiple argument types may need either `auto` and/or `std::common_type_t` to determine the return type.
* C++20 introduced _abbreviated function templates_ where `auto` can be used instead of the usual `template` declaration (see this section for more detail). This code looks much cleaner. This works well when the function only has one parameter or multiple parameters that are all different types. However, it will not work if multiple parameters are of the same type.
* Function templates can also use _overloading_.

### 11.9 — Non-type template parameters
* A _non-type template parameter_ is a template parameter of a certain constexpr type that's "passed" into a function. For example:
```
#include <iostream>

template <int N> // declare a non-type template parameter of type int named N
void print()
{
    std::cout << N << '\n'; // use value of N here
}

int main()
{
    print<5>(); // 5 is our non-type template argument

    return 0;
}
```
* This is commonly used for passing `constexpr` values to functions to be used in contexts requiring a constant expression, such as `static_assert`.
* Certain non-type template parameters can be implicitly converted (type casted). For example:
```
#include <iostream>

template <int N> // int non-type template parameter
void print()
{
    std::cout << N << '\n';
}

int main()
{
    print<5>();   // no conversion necessary
    print<'c'>(); // 'c' converted to type int, prints 99

    return 0;
}
```
* As of C++17, `auto` can be used for non-type template parameters for the compiler to deduce the type:
```
#include <iostream>

template <auto N> // deduce non-type template parameter from template argument
void print()
{
    std::cout << N << '\n';
}

int main()
{
    print<5>();   // N deduced as int `5`
    print<'c'>(); // N deduced as char `c`

    return 0;
}
```
* Quiz question 1 - I wrote my own factorial loop, but the author's is better.

### 11.10 — Using function templates in multiple files
* Templates are similar to inline functions where the compiler needs to see the full definition before it can be "called." Place template definition in header file and include in source files that call the template.

## Chapter F — Constexpr functions
### F.1 — Constexpr functions
* `constexpr` functions are functions that can be evaluated at compile time. These functions can be used in constant expressions, such as initializing a `constexpr` variable (variable evaluated at compile time). For example,
```
#include <iostream>

constexpr double calcCircumference(double radius)
{
    constexpr double pi { 3.14159265359 };
    return 2.0 * pi * radius;
}

int main()
{
    constexpr double circumference { calcCircumference(3.0) };

    std::cout << "Our circle has circumference " << circumference << "\n";

    return 0;
}
```
* Since `constexpr` functions are evaluated at compile time, the function is replaced with the computed result. In the example above, `calcCircumference(3.0)` is replaced with `18.8496`.
* Since a `constexpr` function must be evaluated at run time, its arguments must be known at compile time, e.g. must be constant expressions. All expressions within the function also must be evaluatable at compile time.
* `constexpr` functions can also be evaulated at runtime; however, they may return non-constexpr results. When used like this, the `constexpr` function runs like a normal function, and the `constexpr` has no effect.
    * A `constexpr` function can be called using only a forward declaration when it's acting as a normal run time function and `constexpr` has no effect.

### F.2 — Constexpr functions (part 2)
* `constexpr` functions are only guaranteed to evaluate at runtime when the expression they're used in is also `constexpr`. Otherwise, the compiler decides to evaluate at either run or compile time.
* Since `constexpr` functions may be evaluated at either compile or run time, verify the `constexpr` function actually evaluates at compile time by forcing it to be evaluated at compile time, e.g. by using the function in a `constexpr` initialization.
* Parameters for `constexpr` functions are not `constexpr` themselves. They can be of type `const` but they will be treated as runtime constants.
* `constexpr` functions are implicitly inline, so the full definition must appear before called, similar to inline functions and function templates. Because of this, if using in multiple files, place `constexpr` definition in a header file and include in source files that call the function. If only calling from one source file, just place definition in the same source file before the call.

### F.3 — Constexpr functions (part 3) and consteval
* Starting with C++20, `consteval` functions are guaranteed to evaluate during compile-time; otherwise, a compilation will fail.
* However, unlike `constexpr`, `consteval`, cannot also run like a normal run-time function.
* Recall that `constexpr` functions are not guaranteed to be evaluated at compile time unless it's used in a constant expression. This is where `consteval` is beneficial.
* Can use `std::is_constant_evaluated()` or `if consteval` (C++20) to check if the context is a compile time or run time. For example, this could be used in an `if/else` check and can execute different statements depending on if it's being evaluated during compile time or during runtime. See this section for two examples of executing different code depending on whether code evaluation is during compile time or during runtime.

### F.4 — Constexpr functions (part 4)
* Local variables inside a `constexpr` or `consteval` can be modified.
* `constexpr` and `consteval` functions can use function parameters and local variables as arguments in `constexpr` calls.
* `constexpr` functions can call non-constexpr function only in a non-constant context. This is not recommended and should be avoided when possible.
* A **_pure_** function always returns the same result when given the same arguments and also has no side effects (e.g. doesn't change the value of a static local or global variable, doesn't do input or output, etc.). These functions in general should be made `constexpr`.
* In general, make `constexpr` functions for those that can be evaluated as part of a constant expression.
* A downside of `constexpr` though is they are harder to debug since you can't breakpoint or step through them.
* It's okay to `constexpr` a function that may not always be evaluated at compile-time because the compiler may try to still optimize the function. Also, even if the function isn't currently called in a compile-time context, it might be later, which would then reap the compile-time benefits.

### F.X — Chapter F summary and quiz

## Chapter 12 - Compound Types: References and Pointers

### 12.2 — Value categories (lvalues and rvalues)
* Expression _type_ must be known at compile time. Expression _value_ can be known at either compile or run time.
* An _lvalue_ (_left_ or _locator_ value) evaluates to an object with an identifier, usually a variable.
* An _rvalue_ (_right_ value) evaluates to a value (usually a literal, e.g. `5` or `3.8`).

### 12.3 — Lvalue references
* reference - alias for an existing object.
* lvalue reference variable - reference variable to an lvalue (usually another variable). So a variable that's a reference to another variable.
* The variable's value can be changed by either the reference or the actual variable.
* References must be initialized (unlike pointers).
* When a reference is initialized, it is _bound_ to the referenced variable or function (called the _referent_). This process is also called _reference binding_.
* Non-const references can only be bound to modifiable variables (non-const). They cannot be bound to `const` type variables or rvalues (e.g. literals).
* Usually, the reference type (e.g. `int&`, `float&`) must match the variable type (e.g. `int x`, `float f`).
* A reference cannot be reassigned to another variable (unlike pointers).
* A _dangling reference_ is when the _referent_ has been destroyed but the _reference_ is still alive.
* References are _not_ objects: 
    - Depending on the code and the compiler, a reference "variable" may not use any space if the compiler simply replaces instances of the reference with the referent (unlike pointer).
    - Reference to another reference is not possible (unlike pointer).
    - `std::reference_wrapper` may be used for an "object-like" reference.

### 12.4 — Lvalue references to const
* Must use `const` references to refer to `const` values, e.g.
```
    const int x { 5 };      // x is a non-modifiable (const) lvalue
    
    int& ref { x };         // error: ref can not bind to non-modifiable lvalue
    const int& ref { x };   // okay: ref is a an lvalue reference to a const value
```
* `const` reference can only read and not change the referent value.
* `const` reference can also be used for variables. However, the reference can only read the referenced variable. The reference cannot be used to change the referenced variable's value.
* Prefer using `const` references over non-const references, unless the referent needs to be modified.
* `const` references can be initialized to rvalues, e.g. literals. For example `const int& myRef{5};`
* A reference can be bound to a different type, e.g. `const int& intRef {'a'}`.
    - HOWEVER, when this is done, a temporary copy of the referent is made and is what the reference is attached to. So if the **original** object is modified, the reference won't reflect this since it's attached to the **copy** and not the original.

### 12.5 — Pass by lvalue reference
* For function arguments, _pass by reference_ is similar to _pass by pointer_ in that the original object is being used instead of a copy. _Pass by reference_ doesn't need dereferencing or null pointer checking, but unlike a pointer, a reference/alias can't be reseated. Below is an example of _pass by reference_:
```
    #include <iostream>
    #include <string>
    
    void printValue(std::string& y) // type changed to std::string&
    {
        std::cout << y << '\n';
    } // y is destroyed here
    
    int main()
    {
        std::string x { "Hello, world!" };
    
        printValue(x); // x is now passed by reference into reference parameter y (inexpensive)
    
        return 0;
    }
```
* Using a non-const reference for a function definition's argument allows function calls to only use non-const variables for that parameter, e.g. a literal or a const variable can't be passed into that argument. For example:
```
    #include <iostream>
    
    void printValue(int& y) // y only accepts modifiable lvalues
    {
        std::cout << y << '\n';
    }
    
    int main()
    {
        int x { 5 };
        printValue(x); // ok: x is a modifiable lvalue
    
        const int z { 5 };
        printValue(z); // error: z is a non-modifiable lvalue
    
        printValue(5); // error: 5 is an rvalue
    
        return 0;
    }
```

### 12.6 — Pass by const lvalue reference
* Passing a value by a const reference (in the function definition) allows function calls to use non-const, const, or literal values. Inside the function, the referenced value cannot be modified, which may be desireable. For example:
```
    #include <iostream>
    
    void printRef(const int& y) // y is a const reference
    {
        std::cout << y << '\n';
    }
    
    int main()
    {
        int x { 5 };
        printRef(x);   // ok: x is a modifiable lvalue, y binds to x
    
        const int z { 5 };
        printRef(z);   // ok: z is a non-modifiable lvalue, y binds to z
    
        printRef(5);   // ok: 5 is rvalue literal, y binds to temporary int object
    
        return 0;
    }
```
* Prefer passing by const reference instead of by non-const reference unless there's a specific reason, e.g. the referenced value needs to be modified.
* For pass by reference arguments, if the passed in argument type does not match the type of reference in the function definition, a conversion may occur, producing a copy, and the reference will be tied to this copy rather than the original referenced value. This is not optimal because
    - a copy has been made
    - the original referenced object is not being referenced
* Pass fundamental types by value and class types by reference. See this section for more details.
* Prefer `std::string_view` over `const std::string&`. See this section for more details as to why this is preferred.

### 12.7 — Introduction to pointers
* Pointers aren't required to be initialized upon creation, but it is best practice to do so. See below:
```
    int main()
    {
        int x{ 5 };
    
        int* ptr;        // an uninitialized pointer (holds a garbage address)
        int* ptr2{};     // a null pointer (we'll discuss these in the next lesson)
        int* ptr3{ &x }; // a pointer initialized with the address of variable x
    
        return 0;
    }
```
* With one exception, pointers cannot be initialized with a literal value.
* The address operator `&` doesn't return a literal; it returns a pointer:
```
    #include <iostream>
    #include <typeinfo>
    
    int main()
    {
    	int x{ 4 };
    	std::cout << typeid(x).name() << '\n';  // print the type of x
    	std::cout << typeid(&x).name() << '\n'; // print the type of &x
    
    	return 0;
    }
```
This prints out:
```
    int
    int *
```
* _Dangling pointer_ - a pointer holding the address of an object that is no longer valid, e.g. the object was destroyed.

### 12.8 — Null pointers
* _null pointer_ - a pointer not pointing to anything:
```
    int* ptr {}; // ptr is a null pointer and is not holding an address
```
* `nullptr` - keyword for null pointer literal:
```
    int* ptr { nullptr }; // can use nullptr to initialize a pointer to be a null pointer
    int value { 5 };
    int* ptr2 { &value }; // ptr2 is a valid pointer
    ptr2 = nullptr; // Can assign nullptr to make the pointer a null pointer
    someFunction(nullptr); // we can also pass nullptr to a function that has a pointer parameter
```
* Use `nullptr` literal for initialization, assignment, passing a null pointer to a function, or in `if` cases to check if a pointer is null.
* While `nullptr` can be used to check if a pointer is null, can also just use the fact that a null pointer converts to Boolean false and a pointer with an address converts to Boolean true:
```
    int x { 5 };
    int* ptr { &x };

    // pointers convert to Boolean false if they are null, and Boolean true if they are non-null
    if (ptr) // implicit conversion to Boolean
        std::cout << "ptr is non-null\n";
    else
        std::cout << "ptr is null\n";

    int* nullPtr {};
    std::cout << "nullPtr is " << (nullPtr ? "non-null\n" : "null\n"); // implicit conversion to Boolean
```
* No easy way to detect if a pointer holds a valid address or is dangling. Therefore, whenever the object a pointer is pointing to is destroyed, set it to null. Thus, all pointers with an address are valid and the rest are null, and then you only need to check if a pointer is null or not. However, this requires the programmer to actively set pointers to null when objects are destroyed.
* Favor reference over pointer unless the additional capability of a pointer is needed.

### 12.9 — Pointers and const
* _Normal_ pointers cannot point to a const variable:
```
    const int x { 5 }; // x is now const
    int* ptr { &x };   // compile error: cannot convert from const int* to int*
```
* _pointer to const_ allows a pointer to point to a const value:
```
    const int x{ 5 };
    const int* ptr { &x }; // okay: ptr is pointing to a "const int"
    *ptr = 6; // not allowed: we can't change a const value
```
* A _pointer to const_ can point to both const and non-const values. However, in both cases, the pointer can't be used to modify the dereferenced value. The _pointer to const_ basically acts like a _read only_ for a variable. It doesn't matter if the variable is const or not.
* A _const pointer_ is a pointer whose address cannot be changed after initialization. Note that the `const` keyword is used after the asterisk:
```
    int x{ 5 };
    int y{ 6 };

    int* const ptr { &x }; // okay: the const pointer is initialized to the address of x
    ptr = &y; // error: once initialized, a const pointer can not be changed.
```
* However, if the value being pointed to is non-const, the _const pointer_ can still modify the dereferenced value.
```
    int x{ 5 };
    int* const ptr { &x }; // ptr will always point to x

    *ptr = 6; // okay: the value being pointed to is non-const
```
* It is possible to have both a const pointer pointing to a const value, meaning a pointer whose address cannot be changed and whose dereferenced value cannot be changed:
```
    int value { 5 };
    const int* const ptr { &value }; // a const pointer to a const value
```
* Summary:
```
    int v{ 5 };

    int* ptr0 { &v };             // points to an "int" but is not const itself.  We can modify the value or the address.
    const int* ptr1 { &v };       // points to a "const int" but is not const itself.  We can only modify the address.
    int* const ptr2 { &v };       // points to an "int" and is const itself.   We can only modify the value.
    const int* const ptr3 { &v }; // points to a "const int" and is const itself.  We can't modify the value nor the address.

    // if the const is on the left side of the *, the const belongs to the value
    // if the const is on the right side of the *, the const belongs to the pointer
```

### 12.10 — Pass by address
* _pass by address_ - passing the address of a variable to a function. In the function definition, the argument is a pointer, so either a pointer variable or a variable's address must be passed into this argument.
* Below is an example of 3 ways of passing a `string` into a function: by value, by reference, and by address:
```
    #include <iostream>
    #include <string>
    
    void printByValue(std::string val) // The function parameter is a copy of str
    {
        std::cout << val << '\n'; // print the value via the copy
    }
    
    void printByReference(const std::string& ref) // The function parameter is a reference that binds to str
    {
        std::cout << ref << '\n'; // print the value via the reference
    }
    
    void printByAddress(const std::string* ptr) // The function parameter is a pointer that holds the address of str
    {
        std::cout << *ptr << '\n'; // print the value via the dereferenced pointer
    }
    
    int main()
    {
        std::string str{ "Hello, world!" };
    
        printByValue(str); // pass str by value, makes a copy of str
        printByReference(str); // pass str by reference, does not make a copy of str
        printByAddress(&str); // pass str by address, does not make a copy of str
    
        return 0;
    }
```
* If a _pass-by-address_ function is only using the value and not modifying it, use a _pointer-to-const_:
```
    void changeValue(const int* ptr) // note: ptr is now a pointer to a const
    {
        *ptr = 6; // error: can not change const value
    }
```
* Do not use `const` pointers (pointer can't change after initialization) for function parameters unless for a specific reason.
* If the program should stop execution if a null pointer is passed into a function, an `assert` testing for null can be placed in the beginning of the function.
* If the program should continue running, a check for null and an early return can be placed at the start of the function.
* Prefer pass by `const` reference. `const` allows passing in literals.
* Pass by reference when you can. Pass by address when you must.

### 12.11 — Pass by address (part 2)
* For a function to change the address a pointer is pointing to (is holding), a reference to the pointer can be passed into a function. The function changing this value will be changing the actual pointer address the reference is referencing. I assume a pointer to a pointer would also work.
```
    #include <iostream>
    
    void nullify(int*& refptr) // refptr is now a reference to a pointer
    {
        refptr = nullptr; // Make the function parameter a null pointer
    }
    
    int main()
    {
        int x{ 5 };
        int* ptr{ &x }; // ptr points to x
    
        std::cout << "ptr is " << (ptr ? "non-null\n" : "null\n");
    
        nullify(ptr);
    
        std::cout << "ptr is " << (ptr ? "non-null\n" : "null\n");
        return 0;
    }
```
* Since functions can be overloaded in C++, depending on how `NULL` is defined by the compiler, this might lead to undesired results. For example, assume there are two functions of the same name, with one taking an integer argument, and the other taking an integer pointer argument. If `NULL` is used, which function will be called? If `NULL` is defined as `0`, then the integer function will be called, which is not the desired one. `nullptr` removes this ambiguity; therefore, use `nullptr`.

### 12.12 — Return by reference and return by address
* For functions returning by reference, the reference must live beyond the scope of the function, or a dangling reference will occur. Do not return (non-static) local variables by reference. Below is a good, working example:
```
    #include <iostream>
    #include <string>
    
    const std::string& getProgramName() // returns a const reference
    {
        static const std::string s_programName { "Calculator" }; // has static duration, destroyed at end of program
    
        return s_programName;
    }
    
    int main()
    {
        std::cout << "This program is named " << getProgramName();
    
        return 0;
    }
```
* Reference lifetime extension doesn't work across function boundaries:
```
    #include <iostream>
    
    const int& returnByConstReference(const int& ref)
    {
        return ref;
    }
    
    int main()
    {
        // case 1: direct binding
        const int& ref1 { 5 }; // extends lifetime
        std::cout << ref1 << '\n'; // okay
    
        // case 2: indirect binding
        const int& ref2 { returnByConstReference(5) }; // binds to dangling reference
        std::cout << ref2 << '\n'; // undefined behavior
    
        return 0;
    }
```
* Don't return non-static local variables by reference.
* Avoid returning references to (non-const) local static variables.
* Assigning/initializing a normal variable with a returned reference makes a copy:
```
    #include <iostream>
    #include <string>
    
    const int& getNextId()
    {
        static int s_x{ 0 };
        ++s_x;
        return s_x;
    }
    
    int main()
    {
        const int id1 { getNextId() }; // id1 is a normal variable now and receives a copy of the value returned by reference from getNextId()
        const int id2 { getNextId() }; // id2 is a normal variable now and receives a copy of the value returned by reference from getNextId()
    
        std::cout << id1 << id2 << '\n';
    
        return 0;
    }
```
* It is okay to return a reference argument by reference
```
    #include <iostream>
    #include <string>
    
    // Takes two std::string objects, returns the one that comes first alphabetically
    const std::string& firstAlphabetical(const std::string& a, const std::string& b)
    {
    	return (a < b) ? a : b; // We can use operator< on std::string to determine which comes first alphabetically
    }
    
    int main()
    {
    	std::string hello { "Hello" };
    	std::string world { "World" };
    
    	std::cout << firstAlphabetical(hello, world) << '\n';
    
    	return 0;
    }
```
* It’s okay for an rvalue passed by const reference to be returned by const reference:
```
    #include <iostream>
    #include <string>
    
    const std::string& foo(const std::string& s)
    {
        return s;
    }
    
    std::string getHello()
    {
        return "Hello"; // implicit conversion to std::string
    }
    
    int main()
    {
        const std::string s{ foo(getHello()) };
    
        std::cout << s;
    
        return 0;
    }
```
* Caller can modify values through the reference:
```
    #include <iostream>
    
    // takes two integers by non-const reference, and returns the greater by reference
    int& max(int& x, int& y)
    {
        return (x > y) ? x : y;
    }
    
    int main()
    {
        int a{ 5 };
        int b{ 6 };
    
        max(a, b) = 7; // sets the greater of a or b to 7
    
        std::cout << a << b << '\n';
    
        return 0;
    }
```
    - This prints out `57`.
    - The expression `max(a, b) = 7` effectively resolves to `b = 7`.
* Prefer return by reference over return by address unless the ability to return “no object” (using nullptr) is important.

### 12.13 — In and out parameters
* Input parameter - parameter _only_ used for receiving input from the caller
* Output parameter - parameter _only_ used for returning information back to the caller. By convention, output parameters are typically the rightmost parameters.
    - Avoid out-parameters, except in cases where there is no better option.
    - Prefer pass-by-reference over pass-by-address for non-optional output-parameters.
* In/out parameter - parameter used as both an input from the caller and as output data to be returned to the caller.
* When using pass-by-reference, prefer pass by const reference.

### 12.14  — Type deduction with pointers, references, and const
* Remember from section 10.8 that variables of type `auto` will drop `const` if deducing type from another `const` variable.
* Type deduction also drops references.
* Top-level and low-level const
    - _top-level const_ refers to `const` being applied to the object itself, e.g. a `const` pointer whose address cannot be changed once initialized.
    - _low-level const_ refers to `const` being applied to the object pointed to or referenced.
* A pointer can have both top and low level const, e.g.
```
    const int* const ptr; // the left const is low-level, the right const is top-level
```
* If the initializer is a reference to const, the reference is droped first (and then reapplied if applicable), and then any top level const is dropped from the result. See example below:
```
    #include <string>
    
    const std::string& getConstRef(); // some function that returns a reference to const
    
    int main()
    {
        auto ref1{ getConstRef() }; // std::string (reference dropped, then top-level const dropped from result)
    
        return 0;
    }
```
* In the example above, since `getConstRef()` returns a `const std::string&`, the reference is dropped first, leaving `const std::string`. This const is now a top-level const, so it is also dropped, leaving the deduced type as `std::string`.
* Below is another example of type const and type deduction:
```
    #include <string>
    
    const std::string& getConstRef(); // some function that returns a const reference
    
    int main()
    {
        auto ref1{ getConstRef() };        // std::string (reference and top-level const dropped)
        const auto ref2{ getConstRef() };  // const std::string (reference dropped, const dropped, const reapplied)
    
        auto& ref3{ getConstRef() };       // const std::string& (reference dropped and reapplied, low-level const not dropped)
        const auto& ref4{ getConstRef() }; // const std::string& (reference dropped and reapplied, low-level const not dropped)
    
        return 0;
    }
```
* As seen in the example above, the last 2 examples produce the same result. However, prefer the style of the last example (adding explicit `const`) because even though it's unnecessary, it's more explicit.
* `constexpr` is not part of an expression's type, so it is not deduced by `auto`. See this section for an example.
* Unlike references, type deduction does not drop pointers. See example below:
```
    #include <string>
    
    std::string* getPtr(); // some function that returns a pointer
    
    int main()
    {
        auto ptr1{ getPtr() }; // std::string*
    
        return 0;
    }
```
* `auto*` can be used to make it clearer that the deduced type is a pointer:
```
    #include <string>
    
    std::string* getPtr(); // some function that returns a pointer
    
    int main()
    {
        auto ptr1{ getPtr() };  // std::string*
        auto* ptr2{ getPtr() }; // std::string*
    
        return 0;
    }
```
* `auto` vs `auto*`. See this section for more details.
* Summary of top vs low-level const, and type deduction with references and pointers:
Top-level vs low-level const:

A top-level const applies to the object itself (e.g. const int x or int* const ptr).
A low-level const applies to the object accessed through a reference or pointer (e.g. const int& ref, const int* ptr).
What type deduction deduces:

Type deduction first drops any references (unless the deduced type is defined as a reference). For a const reference, dropping the reference will cause the (low-level) const to become a top-level const.
Type deduction then drops any top-level const (unless the deduced type is defined as const or constexpr).
Constexpr is not part of the type system, so is never deduced. It must always be explicitly applied to the deduced type.
Type deduction does not drop pointers.
Always explicitly define the deduced type as a reference, const, or constexpr (as applicable), and even if these qualifiers are redundant because they would be deduced. This helps prevent errors and makes it clear what your intent is.
Type deduction and pointers:

When using auto, the deduced type will be a pointer only if the initializer is a pointer. When using auto*, the deduced type is always a pointer, even if the initializer is not a pointer.
auto const and const auto both make the deduced pointer a const pointer. There is no way to explicitly specify a low-level const (pointer-to-const) using auto.
auto* const also makes the deduced pointer a const pointer. const auto* makes the deduced pointer a pointer-to-const. If these are hard to remember, int* const is a const pointer (to int), so auto* const must be a const pointer. const int* is a pointer-to-const (int), so const auto* must be a pointer-to-const)
Consider using auto* over auto when deducing a pointer type, as it allows you to explicitly reapply both the top-level and low-level const, and will error if a pointer type is not deduced.

### 12.15 — std::optional
`std::optional` - can use this to have an optional return value. It's similar to how a pointer can have a value or be NULL. `std:optional` can be handy for math functions that can output any numerical value but an error value status is also needed, e.g. the divisor argument into a division function is 0. See example below:
```
#include <iostream>
#include <optional> // for std::optional (C++17)

// Our function now optionally returns an int value
std::optional<int> doIntDivision(int x, int y)
{
    if (y == 0)
        return {}; // or return std::nullopt
    return x / y;
}

int main()
{
    std::optional<int> result1 { doIntDivision(20, 5) };
    if (result1) // if the function returned a value
        std::cout << "Result 1: " << *result1 << '\n'; // get the value
    else
        std::cout << "Result 1: failed\n";

    std::optional<int> result2 { doIntDivision(5, 0) };

    if (result2)
        std::cout << "Result 2: " << *result2 << '\n';
    else
        std::cout << "Result 2: failed\n";

    return 0;
}
```
* Pros and cons of returning `std::optional`
    - Pros:
        - effectively documents that a function may or may not return a value.
        - don't need to remember which value is being returned as sentinel.
    - Cons:
        - Must verify `std::optional` contains a value before dereferencing. Dereferncing `std::optional` with no value results in undefined behavior.
        - `std::optional` does not provide a way to pass back info about why the function failed.
* Best practice: return a `std::optional` for functions that may fail unless it needs to return additional information about why it failed.
* RELATED: lookup `std::expected`
* `std::optional` can be used as an optional function parameter. Instead of:
```
    #include <iostream>
    
    void printIDNumber(const int *id=nullptr)
    {
        if (id)
            std::cout << "Your ID number is " << *id << ".\n";
        else
            std::cout << "Your ID number is not known.\n";
    }
    
    int main()
    {
        printIDNumber(); // we don't know the user's ID yet
    
        int userid { 34 };
        printIDNumber(&userid); // we know the user's ID now
    
        return 0;
    }
```
This can be done:
```
    #include <iostream>
    #include <optional>
    
    void printIDNumber(std::optional<const int> id = std::nullopt)
    {
        if (id)
            std::cout << "Your ID number is " << *id << ".\n";
        else
            std::cout << "Your ID number is not known.\n";
    }
    
    int main()
    {
        printIDNumber(); // we don't know the user's ID yet
    
        int userid { 34 };
        printIDNumber(userid); // we know the user's ID now
    
        printIDNumber(62); // we can also pass an rvalue
    
        return 0;
    }
```
* However, `std::optional` makes a copy of its argument, so only use this when a parameter would normally be passed by value.
* Best practice: prefer `std::optional` for optional return types. Prefer function overloading for optional function parameters (when possible). Otherwise, use `std::optional<T>` for optional arguments when `T` would normally be passed by value. Favor `const T*` when `T` is expensive to copy.

## Chapter 13 — Compound Types: Enums and Structs
### 13.1 — Introduction to program-defined (user-defined) types
* C++ has two categories of compound types for program-defined types:
    - Enumerated types (unscoped and scoped enumeration)
    - Class types (structs, classes, and unions)
* Defining an object, e.g. a struct definition, does not take up any memory. It's just telling the compiler what that struct looks like. Instantiating a struct takes memory. Our struct definition is a _program-defined_ type.
* Type definitions must end with a semicolon.
* Start program-defined type names with a capital letter.
* A program-defined type used in only one source file should be defined in that file as close to its first use as possible.
* A program-defined type used in multiple source files should be defined in a header file with the same name as the program-defined type and then #included in each source file as needed.
* _User-defined types_ include types created by the user (e.g. custom structs or classes) but they also include the standard library (e.g. `std::string` is considered a _user-defined_ type).
* _Program-defined types_ include _only_ types created by the user, i.e. the standard library is not included.

### 13.2 — Unscoped enumerations
* Use the `enum` keyword to define an _unscoped_ enumeration. For example,
```
    // Define a new unscoped enumeration named Color
    enum Color
    {
        // Here are the enumerators
        // These symbolic constants define all the possible values this type can hold
        // Each enumerator is separated by a comma, not a semicolon
        red,
        green,
        blue, // trailing comma optional but recommended
    }; // the enum definition must end with a semicolon
    
    int main()
    {
        // Define a few variables of enumerated type Color
        Color apple { red };   // my apple is red
        Color shirt { green }; // my shirt is green
        Color cup { blue };    // my cup is blue
    
        Color socks { white }; // error: white is not an enumerator of Color
        Color hat { 2 };       // error: 2 is not an enumerator of Color
    
        return 0;
    }
```
* In an enum definition, the trailing comma (after the last enum value) is not necessary but is recommended for consistency.
* Enums are implicitly constexpr.
* _enumeration_ or _enumerated type_ is the program-defined type itself (e.g. `Color`). Prefer naming these starting with a capital letter.
* _enumerator_ is a specific named value belonging to the enumeration (e.g. `red`). Prefer naming these starting with a lower case letter.
* Can use enumerators to set certain bits, which can be useful for bit flags. For example,
```
    #include <bitset>
    #include <iostream>
    
    namespace Flags
    {
        enum State
        {
            isHungry,
            isSad,
            isMad,
            isHappy,
            isLaughing,
            isAsleep,
            isDead,
            isCrying,
        };
    }
    
    int main()
    {
        std::bitset<8> me{};
        me.set(Flags::isHappy);
        me.set(Flags::isLaughing);
    
        std::cout << std::boolalpha; // print bool as true/false
    
        // Query a few states (we use the any() function to see if any bits remain set)
        std::cout << "I am happy? " << me.test(Flags::isHappy) << '\n';
        std::cout << "I am laughing? " << me.test(Flags::isLaughing) << '\n';
    
        return 0;
    }
```
* Enumerated types within the same namespace can't have the same enumerators, e.g.
```
enum Color
{
    red,
    green,
    blue, // blue is put into the global namespace
};

enum Feeling
{
    happy,
    tired,
    blue, // error: naming collision with the above blue
};

int main()
{
    Color apple { red }; // my apple is red
    Feeling me { happy }; // I'm happy right now (even though my program doesn't compile)

    return 0;
}
```
* Unscoped enumerations provide a scope region for their enumerators, e.g.
```
    enum Color
    {
        red,
        green,
        blue, // blue is put into the global namespace
    };
    
    int main()
    {
        Color apple { red }; // okay, accessing enumerator from global namespace
        Color raspberry { Color::red }; // also okay, accessing enumerator from scope of Color
    
        return 0;
    }
```
* However, most often, unscoped enumerators are accessed without using the scope resolution operator.
* To prevent conflicts with enumerators from other enumerations, namespaces can be used. For example,
```
    namespace Color
    {
        // The names Color, red, blue, and green are defined inside namespace Color
        enum Color
        {
            red,
            green,
            blue,
        };
    }
    
    namespace Feeling
    {
        enum Feeling
        {
            happy,
            tired,
            blue, // Feeling::blue doesn't collide with Color::blue
        };
    }
    
    int main()
    {
        Color::Color paint{ Color::blue };
        Feeling::Feeling me{ Feeling::blue };
    
        return 0;
    }
```

### 13.3 — Unscoped enumerator integral conversions
* Enumerators are usually assigned an integer value from 0 to n, but values can be explicitly assigned, including negative integers. For example,
```
    enum Animal
    {
        cat = -3,    // values can be negative
        dog,         // -2
        pig,         // -1
        horse = 5,
        giraffe = 5, // shares same value as horse
        chicken,     // 6
    };
```
* Enumerators can have the same value, meaning they are interchangeable, though this should be avoided.
* Enumerations, if not explicitly initialized, are initialized to a default value of 0, even if 0 is not an enumerator. Therefore, make 0 the best default for the enumeration. If no good default exists, consider using an “invalid” or “unknown” enumerator for 0, so that the state is explicitly documented and can be explicitly handled where appropriate.
* C++ does not specify the _underlying type_ or _base_ of an enumeration type. This is up to the compiler. The underlying type can, however, be explicitly set. For example,
```
    #include <cstdint>  // for std::int8_t
    #include <iostream>
    
    // Use an 8-bit integer as the enum underlying type
    enum Color : std::int8_t
    {
        black,
        red,
        blue,
    };
    
    int main()
    {
        Color c{ black };
        std::cout << sizeof(c) << '\n'; // prints 1 (byte)
    
        return 0;
    }
```
* Specify the base type of an enumeration only when necessary.
* Warning: since `std::int8_t` and `std::uint8_t` are usually type aliases for `char` types, using either of these types as the enum base will most likely cause the enumerators to print as `char` values rather than `int` values.
* Only C++17 allows list-initialization of an enumeration variable directly with an integer, e.g. `Pet pet1 { 2 };`. However, `static_cast` can always be used to first cast the initialization integer to the enumeration type, e.g. `Pet pet1 { static_cast<Pet>(2) };`

### 13.4 — Converting an enumeration to and from a string
* Can use a function that uses a switch statement using the enumerators. For example:
```
    #include <iostream>
    #include <string_view>
    
    enum Color
    {
        black,
        red,
        blue,
    };
    
    constexpr std::string_view getColorName(Color color)
    {
        switch (color)
        {
        case black: return "black";
        case red:   return "red";
        case blue:  return "blue";
        default:    return "???";
        }
    }
    
    int main()
    {
        constexpr Color shirt{ blue };
    
        std::cout << "Your shirt is " << getColorName(shirt) << '\n';
    
        return 0;
    }
```
* One way an enumerated variable can be set from user input is by having the user input a corresponding enumerator integer and casting it. For example,
```
    #include <iostream>
    #include <string_view>
    
    enum Pet
    {
        cat,   // 0
        dog,   // 1
        pig,   // 2
        whale, // 3
    };
    
    constexpr std::string_view getPetName(Pet pet)
    {
        switch (pet)
        {
        case cat:   return "cat";
        case dog:   return "dog";
        case pig:   return "pig";
        case whale: return "whale";
        default:    return "???";
        }
    }
    
    int main()
    {
        std::cout << "Enter a pet (0=cat, 1=dog, 2=pig, 3=whale): ";
    
        int input{};
        std::cin >> input; // input an integer
    
        if (input < 0 || input > 3)
            std::cout << "You entered an invalid pet\n";
        else
        {
            Pet pet{ static_cast<Pet>(input) }; // static_cast our integer to a Pet
            std::cout << "You entered: " << getPetName(pet) << '\n';
        }
    
        return 0;
    }
```
* Another way to set an enumerated variable with user input is by comparing string input from the user. For example:
```
    #include <iostream>
    #include <optional> // for std::optional
    #include <string>
    #include <string_view>
    
    enum Pet
    {
        cat,   // 0
        dog,   // 1
        pig,   // 2
        whale, // 3
    };
    
    constexpr std::string_view getPetName(Pet pet)
    {
        switch (pet)
        {
        case cat:   return "cat";
        case dog:   return "dog";
        case pig:   return "pig";
        case whale: return "whale";
        default:    return "???";
        }
    }
    
    constexpr std::optional<Pet> getPetFromString(std::string_view sv)
    {
        // We can only switch on an integral value (or enum), not a string
        // so we have to use if-statements here
        if (sv == "cat")   return cat;
        if (sv == "dog")   return dog;
        if (sv == "pig")   return pig;
        if (sv == "whale") return whale;
    
        return {};
    }
    
    int main()
    {
        std::cout << "Enter a pet: cat, dog, pig, or whale: ";
        std::string s{};
        std::cin >> s;
    
        std::optional<Pet> pet { getPetFromString(s) };
    
        if (!pet)
            std::cout << "You entered an invalid pet\n";
        else
            std::cout << "You entered: " << getPetName(*pet) << '\n';
    
        return 0;
    }
```

### 13.5 — Introduction to overloading the I/O operators
* See this section for more examples.
* Overloading the `<<` operator to print an enumerator:
```
    #include <iostream>
    #include <string_view>
    
    enum Color
    {
    	black,
    	red,
    	blue,
    };
    
    constexpr std::string_view getColorName(Color color)
    {
        switch (color)
        {
        case black: return "black";
        case red:   return "red";
        case blue:  return "blue";
        default:    return "???";
        }
    }
    
    // Teach operator<< how to print a Color
    // std::ostream is the type of std::cout, std::cerr, etc...
    // The return type and parameter type are references (to prevent copies from being made)
    std::ostream& operator<<(std::ostream& out, Color color)
    {
        out << getColorName(color); // print our color's name to whatever output stream out
        return out;                 // operator<< conventionally returns its left operand
    
        // The above can be condensed to the following single line:
        // return out << getColorName(color)
    }
    
    int main()
    {
    	Color shirt{ blue };
    	std::cout << "Your shirt is " << shirt << '\n'; // it works!
    
    	return 0;
    }
```
* Overloading the `>>` operator to input an enumerator:
```
    #include <iostream>
    #include <limits>
    #include <optional>
    #include <string>
    #include <string_view>
    
    enum Pet
    {
        cat,   // 0
        dog,   // 1
        pig,   // 2
        whale, // 3
    };
    
    constexpr std::string_view getPetName(Pet pet)
    {
        switch (pet)
        {
        case cat:   return "cat";
        case dog:   return "dog";
        case pig:   return "pig";
        case whale: return "whale";
        default:    return "???";
        }
    }
    
    constexpr std::optional<Pet> getPetFromString(std::string_view sv)
    {
        if (sv == "cat")   return cat;
        if (sv == "dog")   return dog;
        if (sv == "pig")   return pig;
        if (sv == "whale") return whale;
    
        return {};
    }
    
    // pet is an in/out parameter
    std::istream& operator>>(std::istream& in, Pet& pet)
    {
        std::string s{};
        in >> s; // get input string from user
    
        std::optional<Pet> match { getPetFromString(s) };
        if (match) // if we found a match
        {
            pet = *match; // dereference std::optional to get matching enumerator
            return in;
        }
    
        // We didn't find a match, so input must have been invalid
        // so we will set input stream to fail state
        in.setstate(std::ios_base::failbit);
    
        // On an extraction failure, operator>> zero-initializes fundamental types
        // Uncomment the following line to make this operator do the same thing
        // pet = {};
    
        return in;
    }
    
    int main()
    {
        std::cout << "Enter a pet: cat, dog, pig, or whale: ";
        Pet pet{};
        std::cin >> pet;
    
        if (std::cin) // if we found a match
            std::cout << "You chose: " << getPetName(pet) << '\n';
        else
        {
            std::cin.clear(); // reset the input stream to good
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Your pet was not valid\n";
        }
    
        return 0;
    }
```

### 13.6 — Scoped enumerations (enum classes)
* _Unscoped_ enumerations are not type safe. For example:
```
    #include <iostream>
    
    int main()
    {
        enum Color
        {
            red,
            blue,
        };
    
        enum Fruit
        {
            banana,
            apple,
        };
    
        Color color { red };
        Fruit fruit { banana };
    
        if (color == fruit) // The compiler will compare color and fruit as integers
            std::cout << "color and fruit are equal\n"; // and find they are equal!
        else
            std::cout << "color and fruit are not equal\n";
    
        return 0;
    }
```
* _Scoped enumerations_, also called _scoped enums_ or _enum classes_, differ from _unscoped enumerations_ in that their enumerators don't implicitly convert to integers and that their scope is inside the enumeration instead of where the enumeration was defined. For example:
```
    #include <iostream>
    int main()
    {
        enum class Color // "enum class" defines this as a scoped enumeration rather than an unscoped enumeration
        {
            red, // red is considered part of Color's scope region
            blue,
        };
    
        enum class Fruit
        {
            banana, // banana is considered part of Fruit's scope region
            apple,
        };
    
        Color color { Color::red }; // note: red is not directly accessible, we have to use Color::red
        Fruit fruit { Fruit::banana }; // note: banana is not directly accessible, we have to use Fruit::banana
    
        if (color == fruit) // compile error: the compiler doesn't know how to compare different types Color and Fruit
            std::cout << "color and fruit are equal\n";
        else
            std::cout << "color and fruit are not equal\n";
    
        return 0;
    }
```
* The `class` keyword (along with the `static` keyword), is one of the most overloaded keywords in the C++ language, and can have different meanings depending on context. Although scoped enumerations use the `class` keyword, they aren’t considered to be a “class type” (which is reserved for structs, classes, and unions).
* `enum struct` also works in this context, and behaves identically to `enum class`. However, use of `enum struct` is non-idiomatic, so avoid its use.
* Since scoped enums don't implicitly convert to integers, `static_cast` or `std::to_underlying` (C++23) need to be used. For example:
```
    #include <iostream>
    #include <utility> // for std::to_underlying() (C++23)
    
    int main()
    {
        enum class Color
        {
            red,
            blue,
        };
    
        Color color { Color::blue };
    
        std::cout << color << '\n'; // won't work, because there's no implicit conversion to int
        std::cout << static_cast<int>(color) << '\n';   // explicit conversion to int, will print 1
        std::cout << std::to_underlying(color) << '\n'; // convert to underlying type, will print 1 (C++23)
    
        return 0;
    }
```
* Favor scoped enumerations over unscoped enumerations unless there’s a compelling reason to do otherwise.
* (C++20) Can use `using enum` to import all the enumerators from an enumeration into the current scope so the scope operator doesn't need to be used. For example:
```
    #include <iostream>
    #include <string_view>
    
    enum class Color
    {
        black,
        red,
        blue,
    };
    
    constexpr std::string_view getColor(Color color)
    {
        using enum Color; // bring all Color enumerators into current scope (C++20)
        // We can now access the enumerators of Color without using a Color:: prefix
    
        switch (color)
        {
        case black: return "black"; // note: black instead of Color::black
        case red:   return "red";
        case blue:  return "blue";
        default:    return "???";
        }
    }
    
    int main()
    {
        Color shirt{ Color::blue };
    
        std::cout << "Your shirt is " << getColor(shirt) << '\n';
    
        return 0;
    }
```

### 13.7 — Introduction to structs, members, and member selection
* A struct is a class type (as are classes and unions). As such, anything that applies to class types applies to structs.
* A member is a variable, function, or type that belongs to a struct (or class). All members must be declared within the struct (or class) definition.
* To access a specific member variable, use the member selection operator (`operator.`)

### 13.8 — Struct aggregate initialization
* An aggregate in C++ is either a C-style array, or a class type (struct, class, or union) that has:
    - No user-declared constructors
    - No private or protected non-static data members
    - No virtual functions
* To initialize a struct, which is an aggregate, can use _copy-list initialization_ or _list initialization_. _List initialization_ is the preffered way. For example,
```
    struct Employee
    {
        int id {};
        int age {};
        double wage {};
    };
    
    int main()
    {
        Employee frank = { 1, 32, 60000.0 }; // copy-list initialization using braced list
        Employee joe { 2, 28, 45000.0 };     // list initialization using braced list (preferred)
    
        return 0;
    }
```
* Some aggregate forms can use direct initialization (as of C++20) but this is not preferred. For example,
```
    Employee robert ( 3, 45, 62500.0 );  // direct initialization using parenthesized list (C++20)
```
* If the number of initialization values if less than the number of struct member, then the following occurs:
    - If member has default value, that is used.
    - Otherwise, member is copy-initialized from an empty initializer list. In most cases, this performs value-initialization on those members (on class types, this invokes default constructor even if list constructor exists).
    - Example:
```
struct Employee
    {
        int id {};
        int age {};
        double wage { 76000.0 };
        double whatever;
    };
    
    int main()
    {
        Employee joe { 2, 28 }; // joe.whatever will be value-initialized to 0.0
    
        return 0;
    }
```
* In above example, `joe.id` is set to `2`, `joe.age` is set to `28`, `joe.wage` is set to `76000.0`, and `joe.whatever` is set to `0`.
* Can overload `<<` to print struct more easily. For example,
```
    #include <iostream>
    
    struct Employee
    {
        int id {};
        int age {};
        double wage {};
    };
    
    std::ostream& operator<<(std::ostream& out, const Employee& e)
    {
        out << "id: " << e.id << " age: " << e.age << " wage: " << e.wage;
        return out;
    }
    
    int main()
    {
        Employee joe { 2, 28 }; // joe.wage will be value-initialized to 0.0
        std::cout << joe << '\n';
    
        return 0;
    }
```
* Structs can be const or constexpr, e.g.
```
    struct Rectangle
    {
        double length {};
        double width {};
    };
    
    int main()
    {
        const Rectangle unit { 1.0, 1.0 };
        const Rectangle zero { }; // value-initialize all members
    
        return 0;
    }
```
* _Designated initializers_ can be used (C++20) to explicitly define which members to initialize. This can be helpful if a member is added to a struct later so that the old member initializations aren't shifted. For example,
```
    struct Foo
    {
        int a{ };
        int b{ };
        int c{ };
    };
    
    int main()
    {
        Foo f1{ .a{ 1 }, .c{ 3 } }; // ok: f1.a = 1, f1.b = 0 (value initialized), f1.c = 3
        Foo f2{ .a = 1, .c = 3 };   // ok: f2.a = 1, f2.b = 0 (value initialized), f2.c = 3
        Foo f3{ .b{ 2 }, .a{ 1 } }; // error: initialization order does not match order of declaration in struct
    
        return 0;
    }
```
* However, this makes struct initialization more cluttered, so avoid this method. Add new struct members to bottom of struct to avoid member initialization shifting.
* Can assign all member values to a struct in one statement using an initialization list. For example,
```
    struct Employee
    {
        int id {};
        int age {};
        double wage {};
    };
    
    int main()
    {
        Employee joe { 1, 32, 60000.0 };
        joe = { joe.id, 33, 66000.0 }; // Joe had a birthday and got a raise
    
        return 0;
    }
```
* Note in the above example, though, that `joe.id` had to be re-used to maintain its value.
* Designated initializers (C++20) can also be used to assign all struct members values. For example,
```
    struct Employee
    {
        int id {};
        int age {};
        double wage {};
    };
    
    int main()
    {
        Employee joe { 1, 32, 60000.0 };
        joe = { .id = joe.id, .age = 33, .wage = 66000.0 }; // Joe had a birthday and got a raise
    
        return 0;
    }
```
* In above example, if `.id` wasn't specified, `joe.id` would have been assigned default value of 0.
* A struct can be assigned the value of another struct. This can be done with copy, direct, or direct-list-initialization methods. For example,
```
    #include <iostream>
    
    struct Foo
    {
        int a{};
        int b{};
        int c{};
    };
    
    std::ostream& operator<<(std::ostream& out, const Foo& f)
    {
        out << f.a << ' ' << f.b << ' ' << f.c;
        return out;
    }
    
    int main()
    {
        Foo foo { 1, 2, 3 };
    
        Foo x = foo; // copy-initialization
        Foo y(foo);  // direct-initialization
        Foo z {foo}; // direct-list-initialization
    
        std::cout << x << '\n';
        std::cout << y << '\n';
        std::cout << z << '\n';
    
        return 0;
    }
```

### 13.9 — Default member initialization
* For initial values in a struct definition, the following will occur to the members when the struct is instantiated but not initialized.
    - if member has no initialization, e.g. `int x;`, value is garbage.
    - if member has value-initialization, e.g. `int y {};`, value is 0. Recall that brace initialization with no value, e.g. empty braces, results in _value-initialization_ which  results in 0 for types like `int` or `0.0f` for floats, etc.
    - if member has explicit default value, e.g. `int z {2};`, value has default value (here `2`).
* Explicit initialization values take precedence over default values, e.g.
```
    struct Something
    {
        int x;       // no default initialization value (bad)
        int y {};    // value-initialized by default
        int z { 2 }; // explicit default value
    };
    
    int main()
    {
        Something s2 { 5, 6, 7 }; // use explicit initializers for s2.x, s2.y, and s2.z (no default values are used)
    
        return 0;
    }
```
* In the example above, struct members x, y, and z are 5, 6, and 7, instead of garbage, 0, and 2.
* If struct (or any aggregate variable) is list initialized with fewer entries than members, the remaining members are _value-initialized_. For example,
```
    struct Something
    {
        int x;       // no default initialization value (bad)
        int y {};    // value-initialized by default
        int z { 2 }; // explicit default value
    };
    
    int main()
    {
        Something s2 { 5, 6, 7 }; // use explicit initializers for s2.x, s2.y, and s2.z (no default values are used)
    
        return 0;
    }
```
* In the above example, since the initialization list is empty, a default initial value will be used if provided; else value-initialization will occur. `x` has no default value, so it is value-initialized to `0`. `y` is value-initialized to `0`. `z` is initialized to its provided default value of `2`.
* Struct member initialization summary:
```
    struct Something
    {
        int x;       // no default initialization value (bad)
        int y {};    // value-initialized by default
        int z { 2 }; // explicit default value
    };
    
    int main()
    {
        Something s1;             // No initializer list: s1.x is uninitialized, s1.y and s1.z use defaults
        Something s2 { 5, 6, 7 }; // Explicit initializers: s2.x, s2.y, and s2.z use explicit values (no default values are used)
        Something s3 {};          // Missing initializers: s3.x is value initialized, s3.y and s3.z use defaults
    
        return 0;
    }
```
* In the above example summary, take care to avoid cases like `s1.x`, where a value has no initial value whatsoever, resulting in a garbage value if used. Prefer to use explicit value initialization (e.g. `int x{0};` or `float y{0.0f};`) over value-initialization (e.g. `int x{};` or `float y{};`).
* For aggregates (e.g. structs and objects), prefer value initialization (with an empty braces initializer) over default initialization (with no braces). For example,
```
Fraction f1;
Fraction f2 {};       // prefer
```

### 13.10 — Passing and returning structs
* Passing struct by reference:
```
    #include <iostream>
    
    struct Employee
    {
        int id {};
        int age {};
        double wage {};
    };
    
    void printEmployee(const Employee& employee) // note pass by reference here
    {
        std::cout << "ID:   " << employee.id << '\n';
        std::cout << "Age:  " << employee.age << '\n';
        std::cout << "Wage: " << employee.wage << '\n';
    }
    
    int main()
    {
        Employee joe { 14, 32, 24.15 };
        Employee frank { 15, 28, 18.27 };
    
        // Print Joe's information
        printEmployee(joe);
    
        std::cout << '\n';
    
        // Print Frank's information
        printEmployee(frank);
    
        return 0;
    }
```
* Passing temporary struct example:
```
    #include <iostream>
    
    struct Employee
    {
        int id {};
        int age {};
        double wage {};
    };
    
    void printEmployee(const Employee& employee) // note pass by reference here
    {
        std::cout << "ID:   " << employee.id << '\n';
        std::cout << "Age:  " << employee.age << '\n';
        std::cout << "Wage: " << employee.wage << '\n';
    }
    
    int main()
    {
        // Print Joe's information
        printEmployee(Employee { 14, 32, 24.15 }); // construct a temporary Employee to pass to function (type explicitly specified) (preferred)
    
        std::cout << '\n';
    
        // Print Frank's information
        printEmployee({ 15, 28, 18.27 }); // construct a temporary Employee to pass to function (type deduced from parameter)
    
        return 0;
    }
```
* Returning struct example:
```
    #include <iostream>
    
    struct Point3d
    {
        double x { 0.0 };
        double y { 0.0 };
        double z { 0.0 };
    };
    
    Point3d getZeroPoint()
    {
        // return an unnamed Point3d
        return Point3d { 0.0, 0.0, 0.0 }; 
    }
    
    int main()
    {
        Point3d zero{ getZeroPoint() };
    
        if (zero.x == 0.0 && zero.y == 0.0 && zero.z == 0.0)
            std::cout << "The point is zero\n";
        else
            std::cout << "The point is not zero\n";
    
        return 0;
    }
```
* In above example's `getZeroPoint()` function, can replace return statement with
```
    Point3d getZeroPoint()
    {
        // We already specified the type at the function declaration
        // so we don't need to do so here again
        return { 0.0, 0.0, 0.0 }; // return an unnamed Point3d
    }
```
or
```
    Point3d getZeroPoint()
    {
        // We can use empty curly braces to value-initialize all members
        return {};
    }
```
* Note that the `struct` keyword isn't necessary (can still be used for compatibility) when instantiating a struct in C++ but is necessary in C. For example
```
    #include <iostream>
    
    struct Point3d
    {
        double x { 0.0 };
        double y { 0.0 };
        double z { 0.0 };
    };
    
    int main()
    {
        Point3d zero1;        // C++ way. struct keyword is not mandatory
        struct Point3d zero2; // C way.   struct keyword is mandatory
    }
```

### 13.11 — Struct miscellany
* A struct can be a member of another struct. Below are two examples.
* Struct within a struct, example 1: both definitions in the same namespace.
```
    #include <iostream>
    
    struct Employee
    {
        int id {};
        int age {};
        double wage {};
    };
    
    struct Company
    {
        int numberOfEmployees {};
        Employee CEO {}; // Employee is a struct within the Company struct
    };
    
    int main()
    {
        Company myCompany{ 7, { 1, 32, 55000.0 } }; // Nested initialization list to initialize Employee
        std::cout << myCompany.CEO.wage << '\n'; // print the CEO's wage
    
        return 0;
    }
```
* Struct within a struct, example 2: struct definition inside another struct definition.
```
    #include <iostream>
    
    struct Company
    {
        struct Employee // accessed via Company::Employee
        {
            int id{};
            int age{};
            double wage{};
        };
    
        int numberOfEmployees{};
        Employee CEO{}; // Employee is a struct within the Company struct
    };
    
    int main()
    {
        Company myCompany{ 7, { 1, 32, 55000.0 } }; // Nested initialization list to initialize Employee
        std::cout << myCompany.CEO.wage << '\n'; // print the CEO's wage
    
        return 0;
    }
```
* Ensure struct members are all owners, and not viewers, so that struct members cannot be dangling references. See example:
```
    #include <iostream>
    #include <string>
    #include <string_view>
    
    struct Owner
    {
        std::string name{}; // std::string is an owner
    };
    
    struct Viewer
    {
        std::string_view name {}; // std::string_view is a viewer
    };
    
    // getName() returns the user-entered string as a temporary std::string
    // This temporary std::string will be destroyed at the end of the full expression
    // containing the function call.
    std::string getName()
    {
        std::cout << "Enter a name: ";
        std::string name{};
        std::cin >> name;
        return name;
    }
    
    int main()
    {
        Owner o { getName() };  // The return value of getName() is destroyed just after initialization
        std::cout << "The owners name is " << o.name << '\n';  // ok
    
        Viewer v { getName() }; // The return value of getName() is destroyed just after initialization
        std::cout << "The viewers name is " << v.name << '\n'; // undefined behavior
    
        return 0;
    }
```
* The size of a struct is not always exactly the sum of the bytes of the members due to padding and [byte alignment](https://en.wikipedia.org/wiki/Data_structure_alignment). See example below:
    - Byte padding can increase space used by each struct instance. Padding can be reduced by defining struct members from larger to smaller.
```
    #include <iostream>
    
    struct Foo1
    {
        short a{}; // will have 2 bytes of padding after a
        int b{};
        short c{}; // will have 2 bytes of padding after c
    };
    
    struct Foo2
    {
        int b{};
        short a{};
        short c{};
    };
    
    int main()
    {
        std::cout << sizeof(Foo1) << '\n'; // prints 12
        std::cout << sizeof(Foo2) << '\n'; // prints 8
    
        return 0;
    }
```

### 13.12 — Member selection with pointers and references
* Struct member example using pointer:
```
    #include <iostream>
    
    struct Employee
    {
        int id{};
        int age{};
        double wage{};
    };
    
    int main()
    {
        Employee joe{ 1, 34, 65000.0 };
    
        ++joe.age;
        joe.wage = 68000.0;
    
        Employee* ptr{ &joe };
        std::cout << ptr->id << '\n'; // Better: use -> to select member from pointer to object
    
        return 0;
    }
```
* Dereferencing struct pointers inside a struct pointer (pointer to a pointer):
```
    #include <iostream>
    
    struct Point
    {
        double x {};
        double y {};
    };
    
    struct Triangle
    {
        Point* a {};
        Point* b {};
        Point* c {};
    };
    
    int main()
    {
        Point a {1,2};
        Point b {3,7};
        Point c {10,2};
    
        Triangle tr { &a, &b, &c };
        Triangle* ptr {&tr};
    
        // ptr is a pointer to a Triangle, which contains members that are pointers to a Point
        // To access member y of Point c of the Triangle pointed to by ptr, the following are equivalent:
    
        // access via operator.
        std::cout << (*(*ptr).c).y << '\n'; // ugly!
    
        // access via operator->
        std::cout << ptr -> c -> y << '\n'; // much nicer
    }
```
* `.` operator and `->` can be mixed:
```
    #include <iostream>
    #include <string>
    
    struct Paw
    {
        int claws{};
    };
    
    struct Animal
    {
        std::string name{};
        Paw paw{};
    };
    
    int main()
    {
        Animal puma{ "Puma", { 5 } };
    
        Animal* ptr{ &puma };
    
        // ptr is a pointer, use ->
        // paw is not a pointer, use .
    
        std::cout << (ptr->paw).claws << '\n'; // Parentheses not required but helpful
        std::cout << ptr->paw.claws << '\n';
        return 0;
    }
```

### 13.13 — Class templates
* Class template example for a struct:
```
    #include <iostream>
    
    template <typename T>
    struct Pair
    {
        T first{};
        T second{};
    };
    
    int main()
    {
        Pair<int> p1{ 5, 6 };        // instantiates Pair<int> and creates object p1
        std::cout << p1.first << ' ' << p1.second << '\n';
    
        Pair<double> p2{ 1.2, 3.4 }; // instantiates Pair<double> and creates object p2
        std::cout << p2.first << ' ' << p2.second << '\n';
    
        Pair<double> p3{ 7.8, 9.0 }; // creates object p3 using prior definition for Pair<double>
        std::cout << p3.first << ' ' << p3.second << '\n';
    
        return 0;
    }
```
* For above example, this is the result after compiler make template instantiations:
```
    #include <iostream>
    
    // A declaration for our Pair class template
    // (we don't need the definition any more since it's not used)
    template <typename T>
    struct Pair;
    
    // Explicitly define what Pair<int> looks like
    template <> // tells the compiler this is a template type with no template parameters
    struct Pair<int>
    {
        int first{};
        int second{};
    };
    
    // Explicitly define what Pair<double> looks like
    template <> // tells the compiler this is a template type with no template parameters
    struct Pair<double>
    {
        double first{};
        double second{};
    };
    
    int main()
    {
        Pair<int> p1{ 5, 6 };        // instantiates Pair<int> and creates object p1
        std::cout << p1.first << ' ' << p1.second << '\n';
    
        Pair<double> p2{ 1.2, 3.4 }; // instantiates Pair<double> and creates object p2
        std::cout << p2.first << ' ' << p2.second << '\n';
    
        Pair<double> p3{ 7.8, 9.0 }; // creates object p3 using prior definition for Pair<double>
        std::cout << p3.first << ' ' << p3.second << '\n';
    
        return 0;
    }
```
* Using the class template above in a function template:
```
    #include <iostream>
    
    template <typename T>
    struct Pair
    {
        T first{};
        T second{};
    };
    
    template <typename T>
    constexpr T max(Pair<T> p)
    {
        return (p.first < p.second ? p.second : p.first);
    }
    
    int main()
    {
        Pair<int> p1{ 5, 6 };
        std::cout << max<int>(p1) << " is larger\n"; // explicit call to max<int>
    
        Pair<double> p2{ 1.2, 3.4 };
        std::cout << max(p2) << " is larger\n"; // call to max<double> using template argument deduction (prefer this)
    
        return 0;
    }
```
* In example above, when `max()` function is called with `Pair<int>`, the compiler will instantiate the `int max<int>(Pair<int>)' function.
* In example above, `max<int>(p1)` is an explicit call, whereas `max(p2)` is an implicit template call, using _template argument deduction_ for determining the template type.
* Class templates can have multiple template types, e.g.
```
    #include <iostream>
    
    template <typename T, typename U>
    struct Pair
    {
        T first{};
        U second{};
    };
    
    template <typename T, typename U>
    void print(Pair<T, U> p)
    {
        std::cout << '[' << p.first << ", " << p.second << ']';
    }
    
    int main()
    {
        Pair<int, double> p1{ 1, 2.3 }; // a pair holding an int and a double
        Pair<double, int> p2{ 4.5, 6 }; // a pair holding a double and an int
        Pair<int, int> p3{ 7, 8 };      // a pair holding two ints
    
        print(p2);
    
        return 0;
    }
```
* Can make a function work with any class with certain members. In example below, will work with any class/struct that has members _first_ and _second_:
```
    #include <iostream>
    
    template <typename T, typename U>
    struct Pair
    {
        T first{};
        U second{};
    };
    
    struct Point
    {
        int first{};
        int second{};
    };
    
    template <typename T>
    void print(T p) // type template parameter will match anything
    {
        std::cout << '[' << p.first << ", " << p.second << ']'; // will only compile if type has first and second members
    }
    
    int main()
    {
        Pair<double, int> p1{ 4.5, 6 };
        print(p1); // matches print(Pair<double, int>)
    
        std::cout << '\n';
    
        Point p2 { 7, 8 };
        print(p2); // matches print(Point)
    
        std::cout << '\n';
    
        return 0;
    }
```
* The standard library already has a `pair` class. Prefer this over a custom one.
* Place template and type definitions in header file and include in necessary source files.

### 13.14 — Class template argument deduction (CTAD) and deduction guides
* In the previous section, a template argument was used to explicitly specify the types to use in the template, e.g. `std::pair<int, int> p1{ 1, 2 };`. Starting in C++17, CTAD can be used to implicitly set the types by deducing them from the initialization values, e.g. `std::pair p2{ 1, 2 };`. Note with CTAD that the template arguments are not used.
* With CTAD, may need to use suffixes to specify type, e.g. `std::pair p1 { 3.4f, 5.6f };` is necessary to specify floats instead of doubles or `std::pair p2 { 1u, 2u };` to specify unsigned instead of signed.
* For aggregate types (like `struct`) in C++17 a _deduction guide_ is needed for CTAD. See example below:
```
    template <typename T, typename U>
    struct Pair
    {
        T first{};
        U second{};
    };
    
    // Here's a deduction guide for our Pair (needed in C++17 only)
    // Pair objects initialized with arguments of type T and U should deduce to Pair<T, U>
    template <typename T, typename U>
    Pair(T, U) -> Pair<T, U>;
    
    int main()
    {
        Pair<int, int> p1{ 1, 2 }; // explicitly specify class template Pair<int, int> (C++11 onward)
        Pair p2{ 1, 2 };           // CTAD used to deduce Pair<int, int> from the initializers (C++17)
    
        return 0;
    }
```
* Can have default types for template structs which will be used if not specified. See example below:
```
    template <typename T=int, typename U=int> // default T and U to type int
    struct Pair
    {
        T first{};
        U second{};
    };
    
    template <typename T, typename U>
    Pair(T, U) -> Pair<T, U>;
    
    int main()
    {
        Pair<int, int> p1{ 1, 2 }; // explicitly specify class template Pair<int, int> (C++11 onward)
        Pair p2{ 1, 2 };           // CTAD used to deduce Pair<int, int> from the initializers (C++17)
    
        Pair p3;                   // uses default Pair<int, int>
    
        return 0;
    }
```
* CTAD can't be used in struct definitions:
```
    #include <utility> // for std::pair
    
    struct Foo
    {
        std::pair<int, int> p1{ 1, 2 }; // ok, template arguments explicitly specified
        std::pair p2{ 1, 2 };           // compile error, CTAD can't be used in this context
    };
    
    int main()
    {
        std::pair p3{ 1, 2 };           // ok, CTAD can be used here
        return 0;
    }
```
* CTAD can't be used in function parameters:
```
    #include <iostream>
    #include <utility>
    
    void print(std::pair p) // compile error, CTAD can't be used here
    {
        std::cout << p.first << ' ' << p.second << '\n';
    }
    
    int main()
    {
        std::pair p { 1, 2 }; // p deduced to std::pair<int, int>
        print(p);
    
        return 0;
    }
```
* Use a function template instead:
```
    #include <iostream>
    #include <utility>
    
    template <typename T, typename U>
    void print(std::pair<T, U> p)
    {
        std::cout << p.first << ' ' << p.second << '\n';
    }
    
    int main()
    {
        std::pair p { 1, 2 }; // p deduced to std::pair<int, int>
        print(p);
    
        return 0;
    }
```

### 13.15 — Alias templates
* Can use type aliases for class templates:
```
    #include <iostream>
    
    template <typename T>
    struct Pair
    {
        T first{};
        T second{};
    };
    
    template <typename T>
    void print(const Pair<T>& p)
    {
        std::cout << p.first << ' ' << p.second << '\n';
    }
    
    int main()
    {
        using Point = Pair<int>; // create normal type alias
        Point p { 1, 2 };        // compiler replaces this with Pair<int>
    
        print(p);
    
        return 0;
    }
```
* Can use an alias for a class template. In example below, `Coord` is a template alias for `Pair<T>`:
```
    #include <iostream>
    
    template <typename T>
    struct Pair
    {
        T first{};
        T second{};
    };
    
    // Here's our alias template
    // Alias templates must be defined in global scope
    template <typename T>
    using Coord = Pair<T>; // Coord is an alias for Pair<T>
    
    // Our print function template needs to know that Coord's template parameter T is a type template parameter
    template <typename T>
    void print(const Coord<T>& c)
    {
        std::cout << c.first << ' ' << c.second << '\n';
    }
    
    int main()
    {
        Coord<int> p1 { 1, 2 }; // Pre C++-20: We must explicitly specify all type template argument
        Coord p2 { 1, 2 };      // In C++20, we can use alias template deduction to deduce the template arguments in cases where CTAD works
    
        std::cout << p1.first << ' ' << p1.second << '\n';
        print(p2);
    
        return 0;
    }
```
* Since CTAD doesn't work for function parameters, template arguments must still be explicitly defined. For example, this would not work:
```
    void print(const Coord& c) // won't work, missing template arguments
    {
        std::cout << c.first << ' ' << c.second << '\n';
    }
```

## Chapter 14 — Introduction to Classes
### 14.1 — Introduction to object-oriented programming
* Procedural programming has properties (data) and behaviors (functions) separated.
* Object-oriented programming has properties and behaviors combined.
* Important OOP concepts:
    - Inheritance
    - Encapsulation
    - Abstraction
    - Polymorphism

### 14.2 — Introduction to classes
* _class invariant_ - an object condition that must be true for it to be in a valid state.

### 14.3 — Member functions
* Class types (classes, structs, unions) can have _member functions_ in addition to member variables.
* Member functions must be _declared_ inside a class definition and can be _defined_ inside or outside the class definition.
* When calling a member function, e.g. `today.print()`, `today` is the _implicit object_ passed to the `print()` member function.
* Member functions have _implicit_ access to member variables.
* Order of member variables or function in a class doesn't matter in C++. For example, can use a member function before it's defined:
```
    struct Foo
    {
        int z() { return m_data; } // We can access data members before they are defined
        int x() { return y(); }    // We can access member functions before they are defined
    
        int m_data { y() };        // This even works in default member initializers (see warning below)
        int y() { return 5; }
    };
```
* This is how the compiler accomplishes this. For example, it turns this:
```
struct Foo
    {
        int z() { return m_data; } // m_data not declared yet
        int x() { return y(); }    // y not declared yet
        int y() { return 5; }
    
        int m_data{};
    };
```
into this:
```
    struct Foo
    {
        int z(); // forward declaration of Foo::z()
        int x(); // forward declaration of Foo::x()
        int y(); // forward declaration of Foo::y()
    
        int m_data{};
    };
    
    int Foo::z() { return m_data; } // m_data already declared above
    int Foo::x() { return y(); }    // y already declared above
    int Foo::y() { return 5; }
```
* However, member variables are initialized in order of declaration, so avoid using other members inside default member initializations:
```
    struct Bad
    {
        int m_bad1 { m_data }; // undefined behavior: m_bad1 initialized before m_data
        int m_bad2 { fcn() };  // undefined behavior: m_bad2 initialized before m_data (accessed through fcn())
    
        int m_data { 5 };
        int fcn() { return m_data; }
    };
```
* Member functions can be overloaded:
```
    #include <iostream>
    #include <string_view>
    
    struct Date
    {
        int year {};
        int month {};
        int day {};
    
        void print()
        {
            std::cout << year << '/' << month << '/' << day;
        }
    
        void print(std::string_view prefix)
        {
            std::cout << prefix << year << '/' << month << '/' << day;
        }
    };
    
    int main()
    {
        Date today { 2020, 10, 14 };
    
        today.print(); // calls Date::print()
        std::cout << '\n';
    
        today.print("The date is: "); // calls Date::print(std::string_view)
        std::cout << '\n';
    
        return 0;
    }
```
* In C++, struct can have member functions. However, avoid using constructors in structs.
* While a class can have only member functions, it's better to use a namespace. For example, while this is possible...
```
    #include <iostream>
    
    struct Foo
    {
        void printHi() { std::cout << "Hi!\n"; }
    };
    
    int main()
    {
        Foo f{};
        f.printHi(); // requires object to call
    
        return 0;
    }
```
* ... this is better:
```
    #include <iostream>
    
    namespace Foo
    {
        void printHi() { std::cout << "Hi!\n"; }
    };
    
    int main()
    {
        Foo::printHi(); // no object needed
    
        return 0;
    }
```

### 14.4 — Const class objects and const member functions
* Like how `const` variables must be initialized at creation, similarly `const` class types must be initialized at creation. For example,
```
    struct Date
    {
        int year {};
        int month {};
        int day {};
    };
    
    int main()
    {
        const Date today { 2020, 10, 14 }; // const class type object
    
        return 0;
    }
```
* `const` class object cannot call normal member functions, even if the function doesn't modify any member variables. To allow for this, a member function can be made `const`, e.g.
```
    #include <iostream>
    
    struct Date
    {
        int year {};
        int month {};
        int day {};
    
        // Now a const member function.
        // Without const, the call to this function in main will cause
        // a compilation error.
        void print() const
        {
            std::cout << year << '/' << month << '/' << day;
        }
    };
    
    int main()
    {
        const Date today { 2020, 10, 14 }; // const
    
        today.print();  // ok: const object can call const member function
    
        return 0;
    }
```
* A const member function cannot modify a member variable, or compilation will fail.
* Const member function can be called even if object is not const. For this reason, member functions that do not modify member variables should be made const.
* Remember that adding `const` to a function argument causes the function to treat that parameter as `const` even if the object passed to it isn't.
* Member functions can be overloaded by one being const and other non-const. However, this is rare.

### 14.5 — Public and private members and access specifiers
* Each class member has one of three access levels: public, private, and protected. This is also _informally_ known as _access controls_.
* Members with _public_ access level are called _public members_. These members can be accessed by other members of the same class or by code outside the class.
* Members of a struct are public by default. For example:
```
    #include <iostream>
    
    struct Date
    {
        // struct members are public by default, can be accessed by anyone
        int year {};       // public by default
        int month {};      // public by default
        int day {};        // public by default
    
        void print() const // public by default
        {
            // public members can be accessed in member functions of the class type
            std::cout << year << '/' << month << '/' << day;
        }
    };
    
    // non-member function main is part of "the public"
    int main()
    {
        Date today { 2020, 10, 14 }; // aggregate initialize our struct
    
        // public members can be accessed by the public
        today.day = 16; // okay: the day member is public
        today.print();  // okay: the print() member function is public
    
        return 0;
    }
```
* Members with _private_ access level are called _private members_. These members can only be accessed by other members of the same class. Members of a class are private by default. For example:
```
    #include <iostream>
    
    class Date // now a class instead of a struct
    {
        // class members are private by default, can only be accessed by other members
        int m_year {};     // private by default
        int m_month {};    // private by default
        int m_day {};      // private by default
    
        void print() const // private by default
        {
            // private members can be accessed in member functions
            std::cout << m_year << '/' << m_month << '/' << m_day;
        }
    };
    
    int main()
    {
        Date today { 2020, 10, 14 }; // compile error: can no longer use aggregate initialization
    
        // private members can not be accessed by the public
        today.m_day = 16; // compile error: the m_day member is private
        today.print();    // compile error: the print() member function is private
    
        return 0;
    }
```
* A class with private members is not an _aggregate_ and therefore cannot be aggregate initialized.
* Consider naming class members with an "_m" prefix to distinguish them from local variables, function parameters, and member functions.
* In addition to the default access level a class provides (private) or a struct provides (pbulic) _access specifiers_ can be used to explicitly set access levels for members. There are three access specifiers: `public`, `private`, and `protected`. For example:
```
    class Date
    {
    // Any members defined here would default to private
    
    public: // here's our public access specifier
    
        void print() const // public due to above public: specifier
        {
            // members can access other private members
            std::cout << m_year << '/' << m_month << '/' << m_day;
        }
    
    private: // here's our private access specifier
    
        int m_year { 2020 };  // private due to above private: specifier
        int m_month { 14 }; // private due to above private: specifier
        int m_day { 10 };   // private due to above private: specifier
    };
    
    int main()
    {
        Date d{};   // cannot aggregate init. Using default member init as temp workaround
        d.print();  // okay, main() allowed to access public members
    
        return 0;
    }
```
* Since classes are private by default, leading `private` access specifiers are redundant. However, since classes and structs have different default access level, it is preferred to by explicit and keep the leading `private` access level if it's used.
* Any number of access specifiers in any order is allowed. Repeated is allowed.
* Generally avoid using access specifiers for structs since they're intended to be aggregates and aggregates only have public members.
* In general, class member variables should be made private and member functions should be made public.
* Objects of the same class can access each other's private members, e.g.
```
    #include <iostream>
    #include <string>
    #include <string_view>
    
    class Person
    {
    private:
        std::string m_name{};
    
    public:
        void kisses(const Person& p) const
        {
            std::cout << m_name << " kisses " << p.m_name << '\n';
        }
    
        void setName(std::string_view name)
        {
            m_name = name;
        }
    };
    
    int main()
    {
        Person joe;
        joe.setName("Joe");
    
        Person kate;
        kate.setName("Kate");
    
        joe.kisses(kate);
    
        return 0;
    }
```
* Rules of thumb when to prefer using a struct over a class:
    - You have a simple collection of data that doesn’t benefit from restricting access.
    - Aggregate initialization is sufficient.
    - You have no class invariants, setup needs, or cleanup needs.

### 14.6 — Access functions
* Since class member variables are private by default, _getter_ and _setter_ functions are public functions for getting and setting these variables from outside code. For example:
```
    #include <iostream>
    
    class Date
    {
    private:
        int m_year { 2020 };
        int m_month { 10 };
        int m_day { 14 };
    
    public:
        void print()
        {
            std::cout << m_year << '/' << m_month << '/' << m_day << '\n';
        }
    
        int getYear() const { return m_year; }        // getter for year
        void setYear(int year) { m_year = year; }     // setter for year
    
        int getMonth() const  { return m_month; }     // getter for month
        void setMonth(int month) { m_month = month; } // setter for month
    
        int getDay() const { return m_day; }          // getter for day
        void setDay(int day) { m_day = day; }         // setter for day
    };
    
    int main()
    {
        Date d{};
        d.setYear(2021);
        std::cout << "The year is: " << d.getYear() << '\n';
    
        return 0;
    }
```
* Getter functions should usually be made const since they shouldn't change member variables and so both non-const and const objects can use it. Setter functions should not be const since their goal is to modify.
* Prefer to name set and get functions with _set_ and _get_ prefixes.

### 14.7 — Member functions returning references to data members
* Member functions can return member variables by reference. This is preferable when returning by value is expensive. Below is an example:
```
    #include <iostream>
    #include <string>
    
    class Employee
    {
    	std::string m_name{};
    
    public:
    	void setName(std::string_view name) { m_name = name; }
    	const std::string& getName() const { return m_name; } //  getter returns by const reference
    };
    
    int main()
    {
    	Employee joe{}; // joe exists until end of function
    	joe.setName("Joe");
    
    	std::cout << joe.getName(); // returns joe.m_name by reference
    
    	return 0;
    }
```
* Need to keep in mind lifespan of object when returning by reference. For example,
```
    #include <iostream>
    #include <string>
    #include <string_view>
    
    class Employee
    {
    	std::string m_name{};
    
    public:
    	void setName(std::string_view name) { m_name = name; }
    	const std::string& getName() const { return m_name; } //  getter returns by const reference
    };
    
    // createEmployee() returns an Employee by value (which means the returned value is an rvalue)
    Employee createEmployee(std::string_view name)
    {
    	Employee e;
    	e.setName(name);
    	return e;
    }
    
    int main()
    {
    	// Case 1: okay: use returned reference to member of rvalue class object in same expression
    	std::cout << createEmployee("Frank").getName();
    
    	// Case 2: bad: save returned reference to member of rvalue class object for use later
    	const std::string& ref { createEmployee("Garbo").getName() }; // reference becomes dangling when return value of createEmployee() is destroyed
    	std::cout << ref; // undefined behavior
    
    	// Case 3: okay: copy referenced value to local variable for use later
    	std::string val { createEmployee("Hans").getName() }; // makes copy of referenced member
    	std::cout << val; // okay: val is independent of referenced member
    
    	return 0;
    }
```
* Prefer to use the return value of a member function that returns by reference immediately, to avoid issues with dangling references when the implicit object is an rvalue.
* Do not return non-const references to private data members. This will allow direct manipulation of member variables which defeats the point of public and private access. For example,
```
    #include <iostream>
    
    class Foo
    {
    private:
        int m_value{ 4 }; // private member
    
    public:
        int& value() { return m_value; } // returns a non-const reference (don't do this)
    };
    
    int main()
    {
        Foo f{};                // f.m_value is initialized to default value 4
        f.value() = 5;          // The equivalent of m_value = 5
        std::cout << f.value(); // prints 5
    
        return 0;
    }
```
* Const member functions can only return const references to member variables.

### 14.8 — The benefits of data hiding (encapsulation)
* Goal is to hide or abstract away details of the inner workings of the class and expose a simple interface for users of the class through the public functions and variables.
* The public member functions of a class are the _public interface_ for a class. This should be as stable as possible so code that uses it doesn't break.
* Data hiding makes it possible to change implementation details without breaking existing programs. For example, if this is our program...
```
    #include <iostream>
    
    class Something
    {
    private:
        int m_value1 {};
        int m_value2 {};
        int m_value3 {};
    
    public:
        void setValue1(int value) { m_value1 = value; }
        int getValue1() const { return m_value1; }
    };
    
    int main()
    {
        Something something;
        something.setValue1(5);
        std::cout << something.getValue1() << '\n';
    }
```
* ...class implementation can be changed without changing code in main:
```
    #include <iostream>
    
    class Something
    {
    private:
        int m_value[3]; // note: we changed the implementation of this class!
    
    public:
        // We have to update any member functions to reflect the new implementation
        void setValue1(int value) { m_value[0] = value; }
        int getValue1() const { return m_value[0]; }
    };
    
    int main()
    {
        // But our programs that use the class do not need to be updated!
        Something something;
        something.setValue1(5);
        std::cout << something.getValue1() << '\n';
    }
```
* Since a member variable can only be changed by a member function, it's easier to find why a member variable has an incorrect value by debugging the member function that changes it. If other code was changing the member variable, all these instances would need to be inspected.
* Prefer implementing functions as non-members when possible, especially functions that contain application specific data or logic.
* More tips on when to prefer making a function a member vs non-member:
    - Use a member function when you have to. C++ requires that certain kinds of functions be defined as members. We’ll see one example in the next lesson, when we talk about constructors. Others include destructors, virtual functions, and certain operators.
    - Prefer a member function when the function needs access to private (or protected) data that should not be exposed.
    - Prefer a non-member function otherwise (especially for functions that do not modify the state of the object).
    - Adding access functions means creating one or two new member functions (getter and possibly setter), increasing the size and complexity of the classes interface. This may not be worth it unless you can use these new access functions in multiple places.
    - Do not add access functions to data that should not be directly accessible (e.g. because it’s internal state) or that would allow the user to violate a class invariant.
* When declaring the members in a class, declare public members first, protected members next, and private members last. This spotlights the public interface and de-emphasizes implementation details.

### 14.9 — Introduction to constructors
* When a class type (e.g. class or struct) has private data, it is no longer an aggregate type. This means aggregate initialization (e.g. `Foo foo{3,28};`) cannot be used.
* Aggregates are not allowed to have constructors. Adding a constructor to an aggregates makes it no longer an aggregate.
* A _constructor_ is a special member function of a class that is automatically called when an object of that class is instantiated. This function typically initializes member variables and other setup functionality (error checking, file/database opening, etc).
* Constructors:
    * have same name as class,
    * have no return type, not even `void`,
    * cannot be `const`, since they need to initialize the object,
    * and are usually public.
* Example of a simple constructor function ...
```
    #include <iostream>
    
    class Foo
    {
    private:
        int m_x {};
        int m_y {};
    
    public:
        Foo(int x, int y) // here's our constructor function that takes two initializers
        {
            std::cout << "Foo(" << x << ", " << y << ") constructed\n";
        }
    
        void print() const
        {
            std::cout << "Foo(" << m_x << ", " << m_y << ")\n";
        }
    };
    
    int main()
    {
        Foo foo{ 6, 7 }; // calls Foo(int, int) constructor
        foo.print();
    
        return 0;
    }
```
* ... with the example above printing 
```
    Foo(6, 7) constructed
    Foo(0, 0)
```

### 14.10 — Constructor member initializer lists
* Below is an example of a `member initialization list`. Braces or parentheses can be used, but equal sign cannot be used ...
```
    #include <iostream>
    
    class Foo
    {
    private:
        int m_x {};
        int m_y {};
    
    public:
        Foo(int x, int y)
            : m_x { x }, m_y { y } // member initialization list
        {
            std::cout << "Foo(" << x << ", " << y << ") constructed\n";
        }
    
        void print() const
        {
            std::cout << "Foo(" << m_x << ", " << m_y << ")\n";
        }
    };
    
    int main()
    {
        Foo foo{ 6, 7 };
        foo.print();
    
        return 0;
    }
```
* ... which prints out ...
```
    Foo(6, 7) constructed
    Foo(6, 7)
```
* Ensure member initialization list matches the order that the members are defined in the class.
* If possible, avoid initializing a member using another member's value.
* Member initialization precedence: member initialization used if present, then default member initialization used if present. For example ...
```
    #include <iostream>
    
    class Foo
    {
    private:
        int m_x {};    // default member initializer (will be ignored)
        int m_y { 2 }; // default member initializer (will be used)
        int m_z;      // no initializer
    
    public:
        Foo(int x)
            : m_x { x } // member initializer list
        {
            std::cout << "Foo constructed\n";
        }
    
        void print() const
        {
            std::cout << "Foo(" << m_x << ", " << m_y << ", " << m_z << ")\n";
        }
    };
    
    int main()
    {
        Foo foo { 6 };
        foo.print();
    
        return 0;
    }
```
* ... prints out ...
```
    Foo constructed
    Foo(6, 2, -858993460)
```
* Prefer using member initializer list to initialize members over assigning values in the body of the constructor.
* Constructor function bodies can be empty.

### 14.11 — Default constructors and default arguments
* _Default constructor_ - constructor with no arguements.
* The default constructor is called for both value initialization and default initialization:
```
    Foo foo{}; // value initialization, calls Foo() default constructor
    Foo foo2;  // default initialization, calls Foo() default constructor
```
* Prefer value initialization for all class types (classes and structs).
* Constructors like other functions can have default arguments. If all arguments for a constructor are default arguments, then it is possible to call the constructor without any arguments and thus the constructor is a default constructor. For example ...
```
    #include <iostream>
    
    class Foo
    {
    private:
        int m_x { };
        int m_y { };
    
    public:
        Foo(int x=0, int y=0) // has default arguments
            : m_x { x }
            , m_y { y }
        {
            std::cout << "Foo(" << m_x << ", " << m_y << ") constructed\n";
        }
    };
    
    int main()
    {
        Foo foo1{};     // calls Foo(int, int) constructor using default arguments
        Foo foo2{6, 7}; // calls Foo(int, int) constructor
    
        return 0;
    }
```
* ... outputs
```
    Foo(0, 0) constructed
    Foo(6, 7) constructed
```
* Classes can have overloaded constructors. This allows the object to be constructed differently depending on the initialization arguments:
```
    #include <iostream>
    
    class Foo
    {
    private:
        int m_x {};
        int m_y {};
    
    public:
        Foo() // default constructor
        {
            std::cout << "Foo constructed\n";
        }
    
        Foo(int x, int y) // non-default constructor
            : m_x { x }, m_y { y }
        {
            std::cout << "Foo(" << m_x << ", " << m_y << ") constructed\n";
        }
    };
    
    int main()
    {
        Foo foo1{};     // Calls Foo() constructor
        Foo foo2{6, 7}; // Calls Foo(int, int) constructor
    
        return 0;
    }
```
* However, a class should only have one _default_ constructor because the compiler will not know which default constructor to use. This includes constructors using only default arguments since they are also default constructors.
* Classes with no user-supplied constructor will be given an _implicit default constructor_ by the compiler.
* `= default` can be used to generate an explicit default constructor:
```
    #include <iostream>
    
    class Foo
    {
    private:
        int m_x {};
        int m_y {};
    
    public:
        Foo() = default; // generates an explicitly defaulted default constructor
    
        Foo(int x, int y)
            : m_x { x }, m_y { y }
        {
            std::cout << "Foo(" << m_x << ", " << m_y << ") constructed\n";
        }
    };
    
    int main()
    {
        Foo foo{}; // calls Foo() default constructor
    
        return 0;
    }
    ```
    * Prefer an explicitly defaulted default constructor (= default) over a default constructor with an empty body.
```
* Only use a default constructor when it makes sense. For example, it may make sense to have a default constructor for a `Fraction` class, so the user can create a `Fraction` object with no user-defined values. However, it may not make sense to have an `Employee` class with a default constructor since the employee name should always be defined by the user. In this case, the compiler will error if the user tries to instantiate an `Employee` object with no name:
```
    Employee e1 { "Joe", 1 };
    e1.print();

    Employee e2 {}; // compile error: no matching constructor
    e2.print();
```

### 14.12 — Delegating constructors
* Constructors can call other member functions.
* However, do not call a constructor from another member function.
* A constructor can delegate to another constructor. This is useful when a constructor with fewer arguments is called, which can then pass additional default values to another constructor that takes more arguments. For example,
```
    #include <iostream>
    #include <string>
    #include <string_view>
    
    class Employee
    {
    private:
        std::string m_name { "???" };
        int m_id { 0 };
    
    public:
        Employee(std::string_view name)
            : Employee{ name, 0 } // delegate initialization to Employee(std::string_view, int) constructor
        {
        }
    
        Employee(std::string_view name, int id)
            : m_name{ name }, m_id { id } // actually initializes the members
        {
            std::cout << "Employee " << m_name << " created\n";
        }
    
    };
    
    int main()
    {
        Employee e1{ "James" };
        Employee e2{ "Dave", 42 };
    }
```
* In the code above, after the "delegated" constructor (one with more arguments) is called, control is returned to the body of delegating constructor that "called" it. Here, the body is empty.
* Prefer to use more default arguments to reduce the number of constructors in the class.

### 14.13 — Temporary class objects
* Below is an example where _lvalue_ works but _rvalue_ doesn't:
```
#include <iostream>

void addOne(int& value) // pass by non-const references requires lvalue
{
    ++value;
}

int main()
{
    int sum { 5 + 3 };
    addOne(sum);   // okay, sum is an lvalue

    addOne(5 + 3); // compile error: not an lvalue

    return 0;
}
```
* A _temporary_ object has no name and exists only for the duration of the expression. Also called _anonymous_ or _unnamed_ object.
* A temporary object can be created explicitly or implicitly. See example below:
```
    #include <iostream>
    
    class IntPair
    {
    private:
        int m_x{};
        int m_y{};
    
    public:
        IntPair(int x, int y)
            : m_x { x }, m_y { y }
        {}
    
        int x() const { return m_x; }
        int y() const{ return m_y; }
    };
    
    void print(IntPair p)
    {
        std::cout << "(" << p.x() << ", " << p.y() << ")\n";
    }
    
    int main()
    {
        // Case 1: Pass variable
        IntPair p { 3, 4 };
        print(p);
    
        // Case 2: Explicitly construct temporary IntPair and pass to function
        print(IntPair { 5, 6 } );
    
        // Case 3: Implicitly convert { 7, 8 } to a temporary Intpair and pass to function
        print( { 7, 8 } );
    
        return 0;
    }
```
* Below is another example of temporary objects being created. In this case, they're being used as return values:
```
    #include <iostream>
    
    class IntPair
    {
    private:
        int m_x{};
        int m_y{};
    
    public:
        IntPair(int x, int y)
            : m_x { x }, m_y { y }
        {}
    
        int x() const { return m_x; }
        int y() const { return m_y; }
    };
    
    void print(IntPair p)
    {
        std::cout << "(" << p.x() << ", " << p.y() << ")\n";
    }
    
    // Case 1: Create named variable and return
    IntPair ret1()
    {
        IntPair p { 3, 4 };
        return p; // returns temporary object (initialized using p)
    }
    
    // Case 2: Create temporary IntPair and return
    IntPair ret2()
    {
        return IntPair { 5, 6 }; // returns temporary object (initialized using another temporary object)
    }
    
    // Case 3: implicitly convert { 7, 8 } to IntPair and return
    IntPair ret3()
    {
        return { 7, 8 }; // returns temporary object (initialized using another temporary object)
    }
    
    int main()
    {
        print(ret1());
        print(ret2());
        print(ret3());
    
        return 0;
    }
```
* When casting an object, prefer in the following order (most to least)
    - `static_cast`
    - list-initialized
    - c-style cast (avoid in general)
* For example,
```
    #include "printString.h"
    #include <iostream>
    #include <string>
    #include <string_view>
    
    void printString(const std::string &s)
    {
        std::cout << s << '\n';
    }
    
    int main()
    {
        std::string_view sv { "Hello" };
    
        // We want to print sv using the printString() function
    
    //    printString(sv); // compile error: a std::string_view won't implicitly convert to a std::string
    
        printString( static_cast<std::string>(sv) ); // Case 1: static_cast returns a temporary std::string direct-initialized with sv
        printString( std::string { sv } );           // Case 2: explicitly creates a temporary std::string list-initialized with sv
        printString( std::string ( sv ) );           // Case 3: C-style cast returns temporary std::string direct-initialized with sv (avoid this one!)
    
        return 0;
    }
```

### 14.14 — Introduction to the copy constructor
* _copy constructor_ - constructor that initializes an object using another object (of the same type).
* An _implicit_ copy constructor is supplied if no copy constructor function is defined in the class. By default, an implicit copy constructor does memberwise initialization. Below is an example ...
```
    #include <iostream>
    
    class Fraction
    {
    private:
        int m_numerator{ 0 };
        int m_denominator{ 1 };
    
    public:
        // Default constructor
        Fraction(int numerator=0, int denominator=1)
            : m_numerator{numerator}, m_denominator{denominator}
        {
        }
    
        void print() const
        {
            std::cout << "Fraction(" << m_numerator << ", " << m_denominator << ")\n";
        }
    };
    
    int main()
    {
        Fraction f { 5, 3 };  // Calls Fraction(int, int) constructor
        Fraction fCopy { f }; // What constructor is used here?
    
        f.print();
        fCopy.print();
    
        return 0;
    }
```
* which prints out ...
```
    Fraction(5, 3)
    Fraction(5, 3)
```
* An _explicit_ copy constructor is a copy constructor function that is defined in the class. Below is an example ...
```
    #include <iostream>
    
    class Fraction
    {
    private:
        int m_numerator{ 0 };
        int m_denominator{ 1 };
    
    public:
        // Default constructor
        Fraction(int numerator=0, int denominator=1)
            : m_numerator{numerator}, m_denominator{denominator}
        {
        }
    
        // Copy constructor
        Fraction(const Fraction& fraction)
            // Initialize our members using the corresponding member of the parameter
            : m_numerator{ fraction.m_numerator }
            , m_denominator{ fraction.m_denominator }
        {
            std::cout << "Copy constructor called\n"; // just to prove it works
        }
    
        void print() const
        {
            std::cout << "Fraction(" << m_numerator << ", " << m_denominator << ")\n";
        }
    };
    
    int main()
    {
        Fraction f { 5, 3 };  // Calls Fraction(int, int) constructor
        Fraction fCopy { f }; // Calls Fraction(const Fraction&) copy constructor
    
        f.print();
        fCopy.print();
    
        return 0;
    }
```
* ... which prints out ...
```
    Copy constructor called
    Fraction(5, 3)
    Fraction(5, 3)
```
* Copy constructors should not do anything else besides copying.
* Prefer using the implicit constructor unless there's a specific feature needed when copying an object.
    - If using your own copy constructor, parameter should be const lvalue reference (see above example).
* A class's copy constructor is invoked whenever an object of that class is passed by value, since a copy is made. For example, ...
```
    #include <iostream>
    
    class Fraction
    {
    private:
        int m_numerator{ 0 };
        int m_denominator{ 1 };
    
    public:
        // Default constructor
        Fraction(int numerator = 0, int denominator = 1)
            : m_numerator{ numerator }, m_denominator{ denominator }
        {
        }
    
        // Copy constructor
        Fraction(const Fraction& fraction)
            : m_numerator{ fraction.m_numerator }
            , m_denominator{ fraction.m_denominator }
        {
            std::cout << "Copy constructor called\n";
        }
    
        void print() const
        {
            std::cout << "Fraction(" << m_numerator << ", " << m_denominator << ")\n";
        }
    };
    
    void printFraction(Fraction f) // f is pass by value
    {
        f.print();
    }
    
    int main()
    {
        Fraction f{ 5, 3 };
    
        printFraction(f); // f is copied into the function parameter using copy constructor
    
        return 0;
    }
```
* prints out ...
```
    Copy constructor called
    Fraction(5, 3)
```
* A function returning an object by value will also invoke its copy constructor since return by value creates a copy.
* Even though a class with no defined copy constructor has an implicit one, a _default_ copy constructor can be requested using `= default`:
```
    #include <iostream>
    
    class Fraction
    {
    private:
        int m_numerator{ 0 };
        int m_denominator{ 1 };
    
    public:
        // Default constructor
        Fraction(int numerator=0, int denominator=1)
            : m_numerator{numerator}, m_denominator{denominator}
        {
        }
    
        // Explicitly request default copy constructor
        Fraction(const Fraction& fraction) = default;
    
        void print() const
        {
            std::cout << "Fraction(" << m_numerator << ", " << m_denominator << ")\n";
        }
    };
    
    int main()
    {
        Fraction f { 5, 3 };
        Fraction fCopy { f };
    
        f.print();
        fCopy.print();
    
        return 0;
    }
```
* It is possible to **not** allow copies of an object to be made, in which case, the compiler will prevent copies being made.
* The C++ rule of three(pre C++11): if a class requires a user-defined copy constructor, destructor, or copy assignment operator, then it probably requires all three.
* The C++ rule of five (as of C++11) adds the move constructor and move assignment operator.
* These rules to be explained in more detail when covering dynamic memory allocation.

### 14.15 — Class initialization and copy elision
* _Copy elison_ is when the compiler optimizes out an object copy. For example ...
```
#include <iostream>

class Something
{
    int m_x{};

public:
    Something(int x)
        : m_x{ x }
    {
        std::cout << "Normal constructor\n";
    }

    Something(const Something& s)
        : m_x { s.m_x }
    {
        std::cout << "Copy constructor\n";
    }

    void print() const { std::cout << "Something(" << m_x << ")\n"; }
};

int main()
{
    Something s { Something { 5 } }; // focus on this line
    s.print();

    return 0;
}
```
* ... the line `Something s { Something { 5 } };` is close to `Something s { 5 };`. The compiler might do this replacement, which would be a _copy elison_ (_elison_ means _omission_). In doing so, the copy constructor would not be called. If the copy constructor only copies member data, this is fine. But if it does anything else, this would produce different behavior which is undesirable. For example, the above program prints ...
```
Normal constructor
Copy constructor
Something(5)
```
* ... but the program with the copy elision which uses `Something s { 5 };` instead would print ...
```
Normal constructor
Something(5)
```
* If copy constructor is expected to be called but isn't, it could be copy elison.
* Prior to C++17, copy elison was optional. In C++17 and newer, copy elison is mandatory in some cases.

### 14.16 — Converting constructors and the explicit keyword
* Type conversion example, that converts a fundamental type to another:
```
#include <iostream>

void printDouble(double d) // has a double parameter
{
    std::cout << d;
}

int main()
{
    printDouble(5); // we're supplying an int argument

    return 0;
}
```
* User-defined conversion example, which converts a fundamental type to a user-defined type ...
```
    #include <iostream>
    
    class Foo
    {
    private:
        int m_x{};
    public:
        Foo(int x)
            : m_x{ x }
        {
        }
    
        int getX() const { return m_x; }
    };
    
    void printFoo(Foo f) // has a Foo parameter
    {
        std::cout << f.getX();
    }
    
    int main()
    {
        printFoo(5); // we're supplying an int argument
    
        return 0;
    }
```
* ... in `printFoo(5)`, it's given an integer but it needs to be type `Foo`. The `Foo` constructor does exactly this (take an `int` and return a `Foo`) so this is called. Thus, the the `int` 5 gets converted to temporary `Foo` object whose member is initialized to `5` per the constructor and the `printFoo` argument is satisfied.
* Only a single user-defined conversion can happen at a time. For example, ...
```
    #include <iostream>
    #include <string>
    #include <string_view>
    
    class Employee
    {
    private:
        std::string m_name{};
    
    public:
        Employee(std::string_view name)
            : m_name{ name }
        {
        }
    
        const std::string& getName() const { return m_name; }
    };
    
    void printEmployee(Employee e) // has an Employee parameter
    {
        std::cout << e.getName();
    }
    
    int main()
    {
        printEmployee("Joe"); // we're supplying an string literal argument
    
        return 0;
    }
```
* will not compile because `string` "Joe" must be converted to `string_view` and then to `Employee`. To fix, can replace `"Joe"` with `"Joe"sv` to remove one conversion, leaving only the `string_view` to `Employee` conversion. Could also fix by using `printEmployee(Employee{ "Joe" });` as the function call, where the only conversion is `string` Joe to `string_view` (`string_view` to `Employee` is removed).
* Below is an example of a constructor being used for implicit conversion, here `5` ...
```
    #include <iostream>
    
    class Dollars
    {
    private:
        int m_dollars{};
    
    public:
        Dollars(int d)
            : m_dollars{ d }
        {
        }
    
        int getDollars() const { return m_dollars; }
    };
    
    void print(Dollars d)
    {
        std::cout << "$" << d.getDollars();
    }
    
    int main()
    {
        print(5);
    
        return 0;
    }
```
* ... which prints out `$5`. This could be desireable, but the programmer may also find this undesireable. To prevent a constructor from implicit conversion, the `explicit` keyword can be used in front of it ...
```
    #include <iostream>
    
    class Dollars
    {
    private:
        int m_dollars{};
    
    public:
        explicit Dollars(int d) // now explicit
            : m_dollars{ d }
        {
        }
    
        int getDollars() const { return m_dollars; }
    };
    
    void print(Dollars d)
    {
        std::cout << "$" << d.getDollars();
    }
    
    int main()
    {
        print(5); // compilation error because Dollars(int) is explicit
    
        return 0;
    }
```
* `explicit` also prevents a constructor from doing copy initialization or copy-list initialization.
* For constructors declared in a class but defined outside, `explicit` is only used on the declaration in the class.
* From the above example, the following would be okay given the `explicit Dollars` constructor:
```
    Dollars d1(5);                  // Direct initialization, okay
    Dollars d2{5};                  // Direct list initialization, okay
    
    print(5);                       // Implicit object conversion, NOT okay
    print(Dollars{5});              // Explicit object creation, okay
    print(static_cast<Dollars>(5)); // static_cast, okay
```
* Note that return by value also won't work when an implicit conversion is needed but the object constructor is explicit. For example, if the return value of a function is a class object, but the function is trying to return an integer, an implicit conversion is being invoked, but `explicit` prevents this.
* Best practices: 
    - Make any constructor that accepts a single argument explicit by default. If an implicit conversion between types is both semantically equivalent and performant, you can consider making the constructor non-explicit.
    - Do not make copy or move constructors explicit, as these do not perform conversions.

### 14.17 — Constexpr aggregates and classes
* A class function must be `constexpr` to be used in a `constexpr` statement. The function being `const` is not enough. For example, with `const`, the program below will not compile (NOTE this is a struct):
```
    #include <iostream>
    
    struct Pair
    {
        int m_x {};
        int m_y {};
    
        int greater() const
        {
            return (m_x > m_y  ? m_x : m_y);
        }
    };
    
    int main()
    {
        Pair p { 5, 6 };                  // inputs are constexpr values
        std::cout << p.greater() << '\n'; // p.greater() evaluates at runtime
    
        constexpr int g { p.greater() };  // compile error: greater() not constexpr
        std::cout << g << '\n';
    
        return 0;
    }
```
* This is the same program but with `constexpr` and it does compile (NOTE this is a struct).
```
    #include <iostream>
    
    struct Pair // Pair is an aggregate
    {
        int m_x {};
        int m_y {};
    
        constexpr int greater() const
        {
            return (m_x > m_y  ? m_x : m_y);
        }
    };
    
    int main()
    {
        constexpr Pair p { 5, 6 };        // now constexpr
        std::cout << p.greater() << '\n'; // p.greater() evaluates at runtime or compile-time
    
        constexpr int g { p.greater() };  // p.greater() must evaluate at compile-time
        std::cout << g << '\n';
    
        return 0;
    }
```
* Changing the `Pair` from `struct` to `class` causes the code to not compile. This is because the constructor function of the class must also be `constexpr`. Making the constructor `constexpr` fixes the issue and the code compiles.
```
    #include <iostream>
    
    class Pair
    {
    private:
        int m_x {};
        int m_y {};
    
    public:
        constexpr Pair(int x, int y): m_x { x }, m_y { y } {} // now constexpr
    
        constexpr int greater() const
        {
            return (m_x > m_y  ? m_x : m_y);
        }
    };
    
    int main()
    {
        constexpr Pair p { 5, 6 };
        std::cout << p.greater() << '\n';
    
        constexpr int g { p.greater() };
        std::cout << g << '\n';
    
        return 0;
    }
```
* If class needs to be able to be evaluated at compile-time, constructor constexpr, as well as functions that need to be evaluated at compile time.
* For C++11, (non-static) constexpr member functions are implicitly const (except constructors). However, as of C++14, member functions are not implicitly const and must be marked as such if this is desired.
* Other notes:
    - A non-const member function can modify members of non-const objects.
    - A constexpr member function can be called in either runtime contexts or compile-time contexts.
    - See example below ...
```
    #include <iostream>
    
    class Pair
    {
    private:
        int m_x {};
        int m_y {};
    
    public:
        constexpr Pair(int x, int y): m_x { x }, m_y { y } {}
    
        constexpr int greater() const // constexpr and const
        {
            return (m_x > m_y  ? m_x : m_y);
        }
    
        constexpr void reset() // constexpr but non-const
        {
            m_x = m_y = 0; // non-const member function can change members
        }
    
        constexpr const int& getX() const { return m_x; }
    };
    
    // This function is constexpr
    constexpr Pair zero()
    {
        Pair p { 1, 2 }; // p is non-const
        p.reset();       // okay to call non-const member function on non-const object
        return p;
    }
    
    int main()
    {
        Pair p1 { 3, 4 };
        p1.reset();                     // okay to call non-const member function on non-const object
        std::cout << p1.getX() << '\n'; // prints 0
    
        Pair p2 { zero() };             // zero() will be evaluated at runtime
        p2.reset();                     // okay to call non-const member function on non-const object
        std::cout << p2.getX() << '\n'; // prints 0
    
        constexpr Pair p3 { zero() };   // zero() will be evaluated at compile-time
    //    p3.reset();                   // Compile error: can't call non-const member function on const object
        std::cout << p3.getX() << '\n'; // prints 0
    
        return 0;
    }
```
* For the example below, `constexpr` indicates that the member function can be evaluated at compile-time. The `const int&` is the return type of the function. The rightmost `const` means the member-function itself is const so it can be called on const objects.
```
    constexpr const int& getX() const { return m_x; }
```

## Chapter 15 — More on Classes

### 15.1 — The hidden “this” pointer and member function chaining
* All (non-static) member functions in a class have a `this` pointer that holds the address of the implicit object. Take, for example, the program below...
```
    #include <iostream>
    
    class Simple
    {
    private:
        int m_id{};
    
    public:
        Simple(int id)
            : m_id{ id }
        {
        }
    
        int getID() const { return m_id; }
        void setID(int id) { m_id = id; }
    
        void print() const { std::cout << this->m_id; } // use `this` pointer to access the implicit object and operator-> to select member m_id
    };
    
    int main()
    {
        Simple simple{ 1 };
        simple.setID(2);
    
        simple.print();
    
        return 0;
    }
```
* To demonstrate what `this` is:
    - in main above, the compiler converts `simple.setID(2);` to `Simple::setID(&simple, 2);`
    - in the `Simple` class above, the compiler converts `void setID(int id) { m_id = id; }` to `static void setID(Simple* const this, int id) { this->m_id = id; }`.
* Example of using this to distinguish between a local parameter and member variable:
```
    struct Something
    {
        int data{}; // not using m_ prefix because this is a struct
    
        void setData(int data)
        {
            this->data = data; // this->data is the member, data is the local parameter
        }
    };
```
* It may be useful for a member function to return `*this` (address of the object), in particular for _function chaining_. Take the following program for example ...
```
    #include <iostream>
    
    class Calc
    {
    private:
        int m_value{};
    
    public:
    
        void add(int value) { m_value += value; }
        void sub(int value) { m_value -= value; }
        void mult(int value) { m_value *= value; }
    
        int getValue() const { return m_value; }
    };
    
    int main()
    {
        Calc calc{};
        calc.add(5); // returns void
        calc.sub(3); // returns void
        calc.mult(4); // returns void
    
        std::cout << calc.getValue() << '\n';
    
        return 0;
    }
```
* .... Multiple lines are needed to perform the add, sub, and mult calculations. However, these could be chained together onto one line ...
```
    #include <iostream>
    
    class Calc
    {
    private:
        int m_value{};
    
    public:
        Calc& add(int value) { m_value += value; return *this; }
        Calc& sub(int value) { m_value -= value; return *this; }
        Calc& mult(int value) { m_value *= value; return *this; }
    
        int getValue() const { return m_value; }
    };
    
    int main()
    {
        Calc calc{};
        calc.add(5).sub(3).mult(4); // method chaining
    
        std::cout << calc.getValue() << '\n';
    
        return 0;
    }
```
* An object can be reset to its default state by overwriting the object with a new one. This can be placed in a _reset_ member function. For example,
```
    void reset()
    {
        *this = {}; // value initialize a new object and overwrite the implicit object
    }
```
* Below is a program showing it in use:
```
    #include <iostream>
    
    class Calc
    {
    private:
        int m_value{};
    
    public:
        Calc& add(int value) { m_value += value; return *this; }
        Calc& sub(int value) { m_value -= value; return *this; }
        Calc& mult(int value) { m_value *= value; return *this; }
    
        int getValue() const { return m_value; }
    
        void reset() { *this = {}; }
    };
    
    
    int main()
    {
        Calc calc{};
        calc.add(5).sub(3).mult(4);
    
        std::cout << calc.getValue() << '\n'; // prints 8
    
        calc.reset();
    
        std::cout << calc.getValue() << '\n'; // prints 0
    
        return 0;
    }
```

### 15.2 — Classes and header files
* Member function definitions can be moved outside the class. Instead, a function declaration inside the class is used, and the function definition can be placed outside the class, with the definition using the namespace of the class. See example below.
```
    #include <iostream>
    
    class Date
    {
    private:
        int m_year{};
        int m_month{};
        int m_day{};
    
    public:
        Date(int year, int month, int day); // constructor declaration
    
        void print() const; // print function declaration
    
        int getYear() const { return m_year; }
        int getMonth() const { return m_month; }
        int getDay() const  { return m_day; }
    };
    
    Date::Date(int year, int month, int day) // constructor definition
        : m_year{ year }
        , m_month{ month }
        , m_day{ day }
    {
    }
    
    void Date::print() const // print function definition
    {
        std::cout << "Date(" << m_year << ", " << m_month << ", " << m_day << ")\n";
    };
    
    int main()
    {
        const Date d{ 2015, 10, 14 };
        d.print();
    
        return 0;
    }
```
* Prefer to leave getter, setter, and one-line functions inside the class definition since moving them outside would require more lines and clutter.
* To use a class in multiple cpp files, place the full definition of the class in a header file and include in each cpp file that needs it.
* Member function definitions not in the class can be in another source file. This source file must include the header file. Now, any other source file that needs the class can just include the header as before. The linker will connect the function calls to the definitions in the source file containing the function defintions.
* If a member function is defined in a header file but outside the class, ensure the function is an `inline` function. If the function is inside the class definition, it is implicitly `inline` and thus does not need this keyword. This can be used to create "header-only" classes which are convenient for distribution.
* Place default arguments for member functions inside the class definition.

### 15.3 — Nested types (member types)
* In the two programs below, compare how the enums are used:
```
    #include <iostream>
    
    enum class FruitType
    {
    	apple,
    	banana,
    	cherry
    };
    
    class Fruit
    {
    private:
    	FruitType m_type { };
    	int m_percentageEaten { 0 };
    
    public:
    	Fruit(FruitType type) :
    		m_type { type }
    	{
    	}
    
    	FruitType getType() { return m_type; }
    	int getPercentageEaten() { return m_percentageEaten; }
    
    	bool isCherry() { return m_type == FruitType::cherry; }
    
    };
    
    int main()
    {
    	Fruit apple { FruitType::apple };
    
    	if (apple.getType() == FruitType::apple)
    		std::cout << "I am an apple";
    	else
    		std::cout << "I am not an apple";
    
    	return 0;
    }
```
* ...
```
    #include <iostream>
    
    class Fruit
    {
    public:
    	// FruitType is now inside the class, under the *public access specifier*
       // We've also renamed it Type and made it an enum rather than an enum class
    	enum Type
    	{
    		apple,
    		banana,
    		cherry
    	};
    
    private:
    	Type m_type {};
    	int m_percentageEaten { 0 };
    
    public:
    	Fruit(Type type) :
    		m_type { type }
    	{
    	}
    
    	Type getType() { return m_type;  }
    	int getPercentageEaten() { return m_percentageEaten;  }
    
    	bool isCherry() { return m_type == cherry; } // Since the enum has "public access" inside the class, prefix enumerators are no longer needed (while inside the class)
    };
    
    int main()
    {
    	// Note: Outside the class, the enumerators are accessed via the Fruit:: prefix now
    	Fruit apple { Fruit::apple };
    
    	if (apple.getType() == Fruit::apple)
    		std::cout << "I am an apple";
    	else
    		std::cout << "I am not an apple";
    
    	return 0;
    }
```
* Define nested types (e.g. the enum in the example program above) at the top of the class.
* Classes can also contain nested typedefs or type aliases:
```
#include <iostream>
#include <string>
#include <string_view>

class Employee
{
public:
    using IDType = int;

private:
    std::string m_name{};
    IDType m_id{};
    double m_wage{};

public:
    Employee(std::string_view name, IDType id, double wage)
        : m_name { name }
        , m_id { id }
        , m_wage { wage }
    {
    }

    const std::string& getName() { return m_name; }
    IDType getId() { return m_id; } // can use unqualified name within class
};

int main()
{
    Employee john { "John", 1, 45000 };
    Employee::IDType id { john.getId() }; // must use fully qualified name outside class

    std::cout << john.getName() << " has id: " << id << '\n';

    return 0;
}
```
* The above program prints `John has id: 1`
* A nested class does not have direct access to the outer class's members, nor does it have access to the outer class's `this` pointer, so it can't use that to access the outer class's members either. Instead, an outer object reference can be passed to a function of the nested class. Once here, this function has access to the outer class's members, even private members; it does not need to use the outer class's get/set functions. For example ...
```
    #include <iostream>
    #include <string>
    #include <string_view>
    
    class Employee
    {
    public:
        using IDType = int;
    
        class Printer
        {
        public:
            void print(const Employee& e) const
            {
                // Printer can't access Employee's `this` pointer
                // so we can't print m_name and m_id directly
                // Instead, we have to pass in an Employee object to use
                // Because Printer is a member of Employee,
                // we can access private members e.m_name and e.m_id directly
                std::cout << e.m_name << " has id: " << e.m_id << '\n';
            }
        };
    
    private:
        std::string m_name{};
        IDType m_id{};
        double m_wage{};
    
    public:
        Employee(std::string_view name, IDType id, double wage)
            : m_name{ name }
            , m_id{ id }
            , m_wage{ wage }
        {
        }
    
        // removed the access functions in this example (since they aren't used)
    };
    
    int main()
    {
        const Employee john{ "John", 1, 45000 };
        const Employee::Printer p{}; // instantiate an object of the inner class
        p.print(john);
    
        return 0;
    }
```
* ... prints `John has id: 1`.
* A nested type can be forward declared within the class that encloses it. The nested type can then be defined later, either within the enclosing class, or outside of it. However, a nested type cannot be forward declared prior to the definition of the enclosing class. For example:
```
    #include <iostream>
    
    class outer;         // okay: can forward declare non-nested type
    class outer::inner1; // error: can't forward declare nested type prior to outer class definition
    
    class outer
    {
    public:
        class inner1{}; // note: nested type declared here
    };
    
    class outer::inner1; // okay (but redundant) since nested type has already been declared as part of outer class definition
    
    int main()
    {
        return 0;
    }
```

### 15.4 — Introduction to destructors
* _Destructor_ - member function called automatically when an object of the class will be destroyed. Typically used for clean up before the object is destroyed.
* Naming rules:
    - Must have same name as class and preceding with a tilde (~)
    - Takes no arguments
    - No return type
* A class can only have on destructor.
* Generally should not call a destructor explicitly.
* Destructors can call other member functions since they're available before the destructor finishes.
* Simple destructor example:
```
    #include <iostream>
    
    class Simple
    {
    private:
        int m_id {};
    
    public:
        Simple(int id)
            : m_id { id }
        {
            std::cout << "Constructing Simple " << m_id << '\n';
        }
    
        ~Simple() // here's our destructor
        {
            std::cout << "Destructing Simple " << m_id << '\n';
        }
    
        int getID() const { return m_id; }
    };
    
    int main()
    {
        // Allocate a Simple
        Simple simple1{ 1 };
        {
            Simple simple2{ 2 };
        } // simple2 dies here
    
        return 0;
    } // simple1 dies here
```
* Implicit destructor - if a class does not have an explicitly defined one, the compiler will provide one, where the body of the destructor function is empty. It's okay to let the compiler provide one if you don't need a destructor to do anything special.
* With functions that exit the program early, such as `std::exit()`, be aware that destructors will not be called.

### 15.5 — Class templates with member functions
* Below is a previous example of using a template type with a struct:
```
    #include <iostream>
    
    template <typename T>
    struct Pair
    {
        T first{};
        T second{};
    };
    
    // Here's a deduction guide for our Pair (required in C++17 or older)
    // Pair objects initialized with arguments of type T and T should deduce to Pair<T>
    template <typename T>
    Pair(T, T) -> Pair<T>;
    
    int main()
    {
        Pair<int> p1{ 5, 6 };        // instantiates Pair<int> and creates object p1
        std::cout << p1.first << ' ' << p1.second << '\n';
    
        Pair<double> p2{ 1.2, 3.4 }; // instantiates Pair<double> and creates object p2
        std::cout << p2.first << ' ' << p2.second << '\n';
    
        Pair<double> p3{ 7.8, 9.0 }; // creates object p3 using prior definition for Pair<double>
        std::cout << p3.first << ' ' << p3.second << '\n';
    
        return 0;
    }
```
* Here is a similar example to above but using a class:
```
    #include <ios>       // for std::boolalpha
    #include <iostream>
    
    template <typename T>
    class Pair
    {
    private:
        T m_first{};
        T m_second{};
    
    public:
        // When we define a member function inside the class definition,
        // the template parameter declaration belonging to the class applies
        Pair(const T& first, const T& second)
            : m_first{ first }
            , m_second{ second }
        {
        }
    
        bool isEqual(const Pair<T>& pair);
    };
    
    // When we define a member function outside the class definition,
    // we need to resupply a template parameter declaration
    template <typename T>
    bool Pair<T>::isEqual(const Pair<T>& pair)
    {
        return m_first == pair.m_first && m_second == pair.m_second;
    }
    
    int main()
    {
        Pair p1{ 5, 6 }; // uses CTAD to infer type Pair<int>
        std::cout << std::boolalpha << "isEqual(5, 6): " << p1.isEqual( Pair{5, 6} ) << '\n';
        std::cout << std::boolalpha << "isEqual(5, 7): " << p1.isEqual( Pair{5, 7} ) << '\n';
    
        return 0;
    }
```
* _Injected class names_ - within a class template's scope, it isn't necessary to restate the template parameter, as the compiler will fill this in for us. For example, in the class template example above, the constructor Pair needs to be Pair<T>, which the compiler automatically fills in. Similarly, in the function isEqual
```
bool Pair<T>::isEqual(const Pair& pair)` 
```
can be used instead of
```
bool Pair<T>::isEqual(const Pair<T>& pair)
```
* Define any member function templates outside the class definition just below the class definition (in the same file).

### 15.6 — Static member variables
* A _static member variable_ is a global variable that lives inside the scope of the class. Each object has access to this global variable, so an object that changes this static member variable changes it for all objects, e.g. it appears "shared" amongst all objects. For example ...
```
    #include <iostream>
    
    struct Something
    {
        static int s_value; // declare s_value as static (initializer moved below)
    };
    
    int Something::s_value{ 1 }; // define and initialize s_value to 1 (we'll discuss this section below)
    
    int main()
    {
        Something first{};
        Something second{};
    
        first.s_value = 2;
    
        std::cout << first.s_value << '\n';
        std::cout << second.s_value << '\n';
        return 0;
    }
```
* ... prints
```
2
2
```
* A class static member variable ultimately is a global variable (within the scope of the class) and is technically independent of objects. Thus, the class static member variable can be accessed even if no objects are instantiated and can be accessed without going through an object. For example ...
```
class Something
{
public:
    static int s_value; // declare s_value as static
};

int Something::s_value{ 1 }; // define and initialize s_value to 1 (we'll discuss this section below)

int main()
{
    // note: we're not instantiating any objects of type Something

    Something::s_value = 2;
    std::cout << Something::s_value << '\n';
    return 0;
}
```
* Prefer to access static members using the class name and the scope resolution operator `::`.
* Static member variables can be explicitly defined (and optionally initialized) outside the class in the global scope. This is done in the example above.
* If a static member variable is not initialized, it is initialized to zero by default.
* Static member variables can be defined and initialized regardless whether it's access level is `public`, `private`, or `protected`.
* `static const`, `static inline`, and `static constexpr` can be defined and init inside the class definition. This is the preferred way to define and init static member variables. See example below:
```
class Whatever
{
public:
    static const int s_value{ 4 }; // a static const int can be defined and initialized directly
    static inline int t_value{ 5 }; // a static inline variable can be defined and initialized directly
    static constexpr double s_value{ 2.2 }; // ok
};
```
* A good example of using a static member variable, where every object gets its own unique ID:
```
    #include <iostream>
    
    class Something
    {
    private:
        static inline int s_idGenerator { 1 };
        int m_id {};
    
    public:
        // grab the next value from the id generator
        Something() : m_id { s_idGenerator++ }
        {
        }
    
        int getID() const { return m_id; }
    };
    
    int main()
    {
        Something first{};
        Something second{};
        Something third{};
    
        std::cout << first.getID() << '\n';
        std::cout << second.getID() << '\n';
        std::cout << third.getID() << '\n';
        return 0;
    }
```
* Another good use of a static member variable is the case of a lookup table. Rather than all objects having copies, they all have access to a shared one. This saves memory.
* Only static members may use type deduction (auto and CTAD). Non-static members may not use auto or CTAD.

### 15.7 — Static member functions
* Static member variables can also be directly accessed through the class instead of through an object:
```
    #include <iostream>
    
    class Something
    {
    public:
        static inline int s_value { 1 };
    };
    
    int main()
    {
        std::cout << Something::s_value; // s_value is public, we can access it directly
    }
```
* However, if the static variable is `private`, the compiler will error.
* Static member functions, like static member variables, can be directly called through the class without having to make any objects. Also like static member variables, they can be called through objects, though this isn't recommended. Example:
```
    #include <iostream>
    
    class Something
    {
    private:
        static inline int s_value { 1 };
    
    public:
        static int getValue() { return s_value; } // static member function
    };
    
    int main()
    {
        std::cout << Something::getValue() << '\n';
    }
```
* Because static member functions are not associated with any object
    - they can only access static member variables.
    - they do not have a `this` pointer.
* Static member functions can be defined outside the class definition. Example:
```
    #include <iostream>
    
    class IDGenerator
    {
    private:
        static inline int s_nextID { 1 };
    
    public:
         static int getNextID(); // Here's the declaration for a static function
    };
    
    // Here's the definition of the static function outside of the class.  Note we don't use the static keyword here.
    int IDGenerator::getNextID() { return s_nextID++; }
    
    int main()
    {
        for (int count{ 0 }; count < 5; ++count)
            std::cout << "The next ID is: " << IDGenerator::getNextID() << '\n';
    
        return 0;
    }
```
* Make static member function inline if it is defined in a header file and outside the class definition.
* Be careful using static member variables and functions since they essentially act as global variables. If possible, prefer "normal" (non-static) member variables and functions and create a global object. Then, if necessary, other non-global objects can be created without interfering with the global object.
* A pure static class is almost the same as a namespace, except a static class has access controls.

### 15.8 — Friend non-member functions
* The `friend` keyword gives a particular non-member function or class special access to a class's member variables. For example:
```
    #include <iostream>
    
    class Accumulator
    {
    private:
        int m_value { 0 };
    
    public:
        void add(int value) { m_value += value; }
    
        // Here is the friend declaration that makes non-member function void print(const Accumulator& accumulator) a friend of Accumulator
        friend void print(const Accumulator& accumulator);
    };
    
    void print(const Accumulator& accumulator)
    {
        // Because print() is a friend of Accumulator
        // it can access the private members of Accumulator
        std::cout << accumulator.m_value;
    }
    
    int main()
    {
        Accumulator acc{};
        acc.add(5); // add 5 to the accumulator
    
        print(acc); // call the print() non-member function
    
        return 0;
    }
```
* A `friend` non-member function can be defined inside the class. This function is still a non-member function, as the `friend` keyword forces this. For example:
```
    #include <iostream>
    
    class Accumulator
    {
    private:
        int m_value { 0 };
    
    public:
        void add(int value) { m_value += value; }
    
        // Friend functions defined inside a class are non-member functions
        friend void print(const Accumulator& accumulator)
        {
            // Because print() is a friend of Accumulator
            // it can access the private members of Accumulator
            std::cout << accumulator.m_value;
        }
    };
    
    int main()
    {
        Accumulator acc{};
        acc.add(5); // add 5 to the accumulator
    
        print(acc); // call the print() non-member function
    
        return 0;
    }
```
* An example of preferring a friend non-member function. Below, one would probably prefer the `isEqualToNonmember` function:
```
    #include <iostream>
    
    class Value
    {
    private:
        int m_value{};
    
    public:
        explicit Value(int v): m_value { v }  { }
    
        bool isEqualToMember(const Value& v) const;
        friend bool isEqualToNonmember(const Value& v1, const Value& v2);
    };
    
    bool Value::isEqualToMember(const Value& v) const
    {
        return m_value == v.m_value;
    }
    
    bool isEqualToNonmember(const Value& v1, const Value& v2)
    {
        return v1.m_value == v2.m_value;
    }
    
    int main()
    {
        Value v1 { 5 };
        Value v2 { 6 };
    
        std::cout << v1.isEqualToMember(v2) << '\n';
        std::cout << isEqualToNonmember(v1, v2) << '\n';
    
        return 0;
    }
```
* Below is an example of a non-member function being friends in multiple classes:
```
    #include <iostream>
    
    class Humidity; // forward declaration of Humidity
    
    class Temperature
    {
    private:
        int m_temp { 0 };
    public:
        explicit Temperature(int temp) : m_temp { temp } { }
    
        friend void printWeather(const Temperature& temperature, const Humidity& humidity); // forward declaration needed for this line
    };
    
    class Humidity
    {
    private:
        int m_humidity { 0 };
    public:
        explicit Humidity(int humidity) : m_humidity { humidity } {  }
    
        friend void printWeather(const Temperature& temperature, const Humidity& humidity);
    };
    
    void printWeather(const Temperature& temperature, const Humidity& humidity)
    {
        std::cout << "The temperature is " << temperature.m_temp <<
           " and the humidity is " << humidity.m_humidity << '\n';
    }
    
    int main()
    {
        Humidity hum { 10 };
        Temperature temp { 12 };
    
        printWeather(temp, hum);
    
        return 0;
    }
```
* A friend function should prefer to use the class interface over direct access whenever possible.
* Prefer to implement a function as a non-friend when possible and reasonable. Below are two examples, one with `friend` and without. With `friend` ...
```
    #include <iostream>
    
    class Accumulator
    {
    private:
        int m_value { 0 }; // if we rename this
    
    public:
        void add(int value) { m_value += value; } // we need to modify this
    
        friend void print(const Accumulator& accumulator);
    };
    
    void print(const Accumulator& accumulator)
    {
        std::cout << accumulator.m_value; // and we need to modify this
    }
    
    int main()
    {
        Accumulator acc{};
        acc.add(5); // add 5 to the accumulator
    
        print(acc); // call the print() non-member function
    
        return 0;
    }
``` 
... and without `friend` ...
```
    #include <iostream>
    
    class Accumulator
    {
    private:
        int m_value { 0 };
    
    public:
        void add(int value) { m_value += value; }
        int value() const { return m_value; } // added this reasonable access function
    };
    
    void print(const Accumulator& accumulator) // no longer a friend of Accumulator
    {
        std::cout << accumulator.value(); // use access function instead of direct access
    }
    
    int main()
    {
        Accumulator acc{};
        acc.add(5); // add 5 to the accumulator
    
        print(acc); // call the print() non-member function
    
        return 0;
    }
```

### 15.9 — Friend classes and friend member functions
* A _friend class_ is a class that can access the private and protected members of another class. For example:
```
    #include <iostream>
    
    class Storage
    {
    private:
        int m_nValue {};
        double m_dValue {};
    public:
        Storage(int nValue, double dValue)
           : m_nValue { nValue }, m_dValue { dValue }
        { }
    
        // Make the Display class a friend of Storage
        friend class Display;
    };
    
    class Display
    {
    private:
        bool m_displayIntFirst {};
    
    public:
        Display(bool displayIntFirst)
             : m_displayIntFirst { displayIntFirst }
        {
        }
    
        // Because Display is a friend of Storage, Display members can access the private members of Storage
        void displayStorage(const Storage& storage)
        {
            if (m_displayIntFirst)
                std::cout << storage.m_nValue << ' ' << storage.m_dValue << '\n';
            else // display double first
                std::cout << storage.m_dValue << ' ' << storage.m_nValue << '\n';
        }
    
        void setDisplayIntFirst(bool b)
        {
             m_displayIntFirst = b;
        }
    };
    
    int main()
    {
        Storage storage { 5, 6.7 };
        Display display { false };
    
        display.displayStorage(storage);
    
        display.setDisplayIntFirst(true);
        display.displayStorage(storage);
    
        return 0;
    }
```
* Some notes from the program above:
    - Display has no access to `Storage`'s `*this` pointer.
    - Friendship is not reciprocal. Just because `Display` is a friend of `Storage`, this does not mean `Storage` is a friend of `Display`.
* Friendship is not transitive.
* Friendship is not inherited.
* It is possible to make just a class's member function a frienc, instead of the entire class. For example:
```
    #include <iostream>
    
    class Storage; // forward declaration for class Storage
    
    class Display
    {
    private:
    	bool m_displayIntFirst {};
    
    public:
    	Display(bool displayIntFirst)
    		: m_displayIntFirst { displayIntFirst }
    	{
    	}
    
    	void displayStorage(const Storage& storage); // forward declaration for Storage needed for reference here
    };
    
    class Storage // full definition of Storage class
    {
    private:
    	int m_nValue {};
    	double m_dValue {};
    public:
    	Storage(int nValue, double dValue)
    		: m_nValue { nValue }, m_dValue { dValue }
    	{
    	}
    
    	// Make the Display::displayStorage member function a friend of the Storage class
    	// Requires seeing the full definition of class Display (as displayStorage is a member)
    	friend void Display::displayStorage(const Storage& storage);
    };
    
    // Now we can define Display::displayStorage
    // Requires seeing the full definition of class Storage (as we access Storage members)
    void Display::displayStorage(const Storage& storage)
    {
    	if (m_displayIntFirst)
    		std::cout << storage.m_nValue << ' ' << storage.m_dValue << '\n';
    	else // display double first
    		std::cout << storage.m_dValue << ' ' << storage.m_nValue << '\n';
    }
    
    int main()
    {
        Storage storage { 5, 6.7 };
        Display display { false };
        display.displayStorage(storage);
    
        return 0;
    }
```

### 15.10 — Ref qualifiers
* Though using ref qualifiers is not recommended, an example is being placed here. The ref-qualifiers here are the two `getName` functions in the Employee class:
```
    #include <iostream>
    #include <string>
    #include <string_view>
    
    class Employee
    {
    private:
    	std::string m_name{};
    
    public:
    	Employee(std::string_view name): m_name { name } {}
    
    	const std::string& getName() const &  { return m_name; } //  & qualifier overloads function to match only lvalue implicit objects
    	std::string        getName() const && { return m_name; } // && qualifier overloads function to match only rvalue implicit objects
    };
    
    // createEmployee() returns an Employee by value (which means the returned value is an rvalue)
    Employee createEmployee(std::string_view name)
    {
    	Employee e { name };
    	return e;
    }
    
    int main()
    {
    	Employee joe { "Joe" };
    	std::cout << joe.getName() << '\n'; // Joe is an lvalue, so this calls std::string& getName() & (returns a reference)
    
    	std::cout << createEmployee("Frank").getName() << '\n'; // Frank is an rvalue, so this calls std::string getName() && (makes a copy)
    
    	return 0;
    }
```
DEC 8TH, 2026
SKIPPING CHAPTERS 16-23

## Chapter 24 — Inheritance
### 24.2 — Basic inheritance in C++
* Use inheritance if it is an "is-a" relationship (not a does it have this) relationship? For example, a baseball player _is a_ person; a baseball player does not have a person. Since this is an _is a_ relationship, inheritance is appropriate, where baseball player inherits from person.
* In C++ inheritance, the child class gets the member variables and functions of the parent class (at least how it's being used with `public` in this section).
* Basic example using inheritance where baseball player inherits from person:
```
#include <iostream>
#include <string>
#include <string_view>

class Person
{
public:
    std::string m_name{};
    int m_age{};

    Person(std::string_view name = "", int age = 0)
        : m_name{name}, m_age{age}
    {
    }

    const std::string& getName() const { return m_name; }
    int getAge() const { return m_age; }

};

// BaseballPlayer publicly inheriting Person
class BaseballPlayer : public Person
{
public:
    double m_battingAverage{};
    int m_homeRuns{};

    BaseballPlayer(double battingAverage = 0.0, int homeRuns = 0)
       : m_battingAverage{battingAverage}, m_homeRuns{homeRuns}
    {
    }
};

int main()
{
    // Create a new BaseballPlayer object
    BaseballPlayer joe{};
    // Assign it a name (we can do this directly because m_name is public)
    joe.m_name = "Joe";
    // Print out the name
    std::cout << joe.getName() << '\n'; // use the getName() function we've acquired from the Person base class

    return 0;
}
```
* Inheritance can chain. Using the example above, if a `Catcher` class was added as a child to the `BaseballPlayer` class, then `Catcher` would inherit everything from both the `BaseballPlayer` and `Person` classes.

### 24.3 — Order of construction of derived classes
* When a child class object is instantiated, the parent is instantiated first and then the child, since the child uses variables and functions from the parent. If there is a chain (e.g. grandparent -> parent -> child), when a child class is instantiated, its ancestors are instantiated in order from "oldest" (or most base) to "youngest" (or derived).
* This _chain_ is also known as an _inheritance tree_.
* Below is an example illustrating instantiating objects at different levels of the inheritance tree:
```
    #include <iostream>

    class A
    {
    public:
        A()
        {
            std::cout << "A\n";
        }
    };

    class B: public A
    {
    public:
        B()
        {
            std::cout << "B\n";
        }
    };

    class C: public B
    {
    public:
        C()
        {
            std::cout << "C\n";
        }
    };

    class D: public C
    {
    public:
        D()
        {
            std::cout << "D\n";
        }
    };
```
* The above code prints out:
```
    Constructing A:
    A
    Constructing B:
    A
    B
    Constructing C:
    A
    B
    C
    Constructing D:
    A
    B
    C
    D
```

### 24.4 — Constructors and initialization of derived classes
* To initialize a parent class, call the desired parent class's constructor in the initializer list of the child class, e.g.
```
    class Base
    {
    public:
        int m_id {};

        Base(int id=0)
            : m_id{ id }
        {
        }

        int getId() const { return m_id; }
    };

    class Derived: public Base
    {
    public:
        double m_cost {};

        Derived(double cost=0.0, int id=0)
            : Base{ id } // Call Base(int) constructor with value id!
            , m_cost{ cost }
        {
        }

        double getCost() const { return m_cost; }
    };
```
* In the above example, it doens't matter where in the `Derived` constructor initializer list the `Base` constructor is called. In general, it will always execute first.
* With this in mind, we can now make the member variables private, which they should be and use the public access functions to access them:
```
    #include <iostream>

    class Base
    {
    private: // our member is now private
        int m_id {};

    public:
        Base(int id=0)
            : m_id{ id }
        {
        }

        int getId() const { return m_id; }
    };

    class Derived: public Base
    {
    private: // our member is now private
        double m_cost;

    public:
        Derived(double cost=0.0, int id=0)
            : Base{ id } // Call Base(int) constructor with value id!
            , m_cost{ cost }
        {
        }

        double getCost() const { return m_cost; }
    };

    int main()
    {
        Derived derived{ 1.3, 5 }; // use Derived(double, int) constructor
        std::cout << "Id: " << derived.getId() << '\n';
        std::cout << "Cost: " << derived.getCost() << '\n';

        return 0;
    }
```

* Constructors can only call constructor from the immediate parent/base class.
* If A is the base class, and B is the child class of A, and C is the child class of B, e.g. A->B->C, then when calling the constructor for C, the constructor for B is called, which calls the constructor for A. A constructs its object, which returns control to B to construct its object, which returns control to C to construct it object.
* Using the example above, destructors work in the opposite order. So the C destructor would be called first, and then the B destructor, and finally the A destructor.
