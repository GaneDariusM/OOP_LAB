#include <iostream>

#define USE_HEADER1 1   //1 to include header1.h 
                        //0 to include header2.h

//using #ifdef here makes sense only if we comment out
//or delete the #define line in order to use header2.h
//so we'll use #if, #else, #endif instead

#if USE_HEADER1         
    #include "header1.h"
#else
    #include "header2.h"
#endif


int main(){
    f();
    return 0;
}
