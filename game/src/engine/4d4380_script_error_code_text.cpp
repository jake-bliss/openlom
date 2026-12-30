#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#ifdef __LP64__
#define E4R long
#else
#define E4R int
#endif
E4R __cdecl script_error_code_text(int code)
{
    struct E { int c; const char *m; } t[24];
    int i;
    t[16].m = "Unknown Error";
    t[23].m = "Unknown Error";
    i = 0;
    t[0].c = i;
    t[0].m = (const char *)i;
    t[1].c = 1;
    t[1].m = "File Open Error";
    t[2].c = 2;
    t[2].m = "Insufficient Memory";
    t[3].c = 3;
    t[3].m = "Operand Stack Overflow";
    t[4].c = 4;
    t[4].m = "Dictionary Stack Overflow";
    t[5].c = 5;
    t[5].m = "Execution Stack Overflow";
    t[6].c = 6;
    t[6].m = "Operand Stack Underflow";
    t[7].c = 7;
    t[7].m = "Dictionary Stack Underflow";
    t[8].c = 8;
    t[8].m = "Execution Stack Underflow";
    t[9].c = 9;
    t[9].m = "Syntax Error";
    t[10].c = 10;
    t[10].m = "Key Failure";
    t[11].c = 11;
    t[11].m = "Mark Not Found";
    t[12].c = 12;
    t[12].m = "Odd # of Operands";
    t[13].c = 13;
    t[13].m = "Dictionary Full";
    t[14].c = 14;
    t[14].m = "Invalid Operand Type";
    t[15].c = 15;
    t[15].m = "Subscript Out of Range";
    t[16].c = 16;
    t[17].c = 17;
    t[17].m = "Name Not Found";
    t[18].c = 18;
    t[18].m = "Invalid Operand";
    t[19].c = 19;
    t[19].m = "Unknown Operand Type";
    t[20].c = 20;
    t[20].m = "File Error";
    t[21].c = 21;
    t[21].m = "Maximum Files Exceeded";
    t[22].c = 22;
    t[22].m = "Quit";
    t[23].c = 0;
    for (i = 0; i < 0x17; i++)
        if (code == t[i].c)
            break;
    return (E4R)t[i].m;
}
